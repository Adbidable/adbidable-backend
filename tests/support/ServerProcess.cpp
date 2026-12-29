#include <cerrno>
#include <chrono>
#include <csignal>
#include <stdexcept>
#include <string_view>
#include <system_error>
#include <thread>
#include <vector>

#include <spawn.h>
#include <sys/wait.h>
#include <unistd.h>

#include "ServerProcess.hpp"

extern char** environ;

namespace adbidable::tests {

namespace {

using namespace std::chrono_literals;

void check(int error) {
  if (error != 0) {
    throw std::system_error(error, std::generic_category());
  }
}

std::vector<char*> environment(std::string& bidder, std::string& management) {
  std::vector<char*> vars;
  for (auto entry = environ; *entry; ++entry) {
    const std::string_view value(*entry);
    if (!value.starts_with("BIDDER_PORT=") &&
        !value.starts_with("MANAGEMENT_PORT=")) {
      vars.push_back(*entry);
    }
  }
  if (!bidder.empty()) {
    bidder.insert(0, "BIDDER_PORT=");
    vars.push_back(bidder.data());
  }
  if (!management.empty()) {
    management.insert(0, "MANAGEMENT_PORT=");
    vars.push_back(management.data());
  }
  vars.push_back(nullptr);
  return vars;
}

} // namespace

ServerProcess::ServerProcess(std::string executable, std::string bidder_port,
                             std::string management_port) {
  if (!log_) {
    throw std::runtime_error("Cannot capture application errors");
  }
  char* args[] = {executable.data(), nullptr};
  auto vars = environment(bidder_port, management_port);
  posix_spawn_file_actions_t actions;
  check(posix_spawn_file_actions_init(&actions));
  const int redirect = posix_spawn_file_actions_adddup2(
    &actions, fileno(log_.get()), STDERR_FILENO);
  const int result = redirect ? redirect
                              : posix_spawn(&pid_, executable.c_str(), &actions,
                                            nullptr, args, vars.data());
  posix_spawn_file_actions_destroy(&actions);
  check(result);
}

bool ServerProcess::running() {
  if (pid_ < 0) {
    return false;
  }
  pid_t result;
  do {
    result = waitpid(pid_, &status_, WNOHANG);
  } while (result == -1 && errno == EINTR);
  if (result == 0) {
    return true;
  }
  pid_ = -1;
  if (result == -1) {
    check(errno);
  }
  return false;
}

bool ServerProcess::wait_for_exit(std::chrono::milliseconds timeout) {
  const auto deadline = std::chrono::steady_clock::now() + timeout;
  while (running()) {
    if (std::chrono::steady_clock::now() >= deadline) {
      return false;
    }
    std::this_thread::sleep_for(10ms);
  }
  return true;
}

int ServerProcess::exit_code() const {
  return pid_ == -1 && WIFEXITED(status_) ? WEXITSTATUS(status_) : -1;
}

std::string ServerProcess::errors() const {
  std::rewind(log_.get());
  std::string result;
  char line[512];
  while (std::fgets(line, sizeof(line), log_.get())) {
    result += line;
  }
  return result;
}

ServerProcess::~ServerProcess() {
  if (pid_ < 0) {
    return;
  }
  kill(pid_, SIGTERM);
  for (int attempt = 0; attempt < 300; ++attempt) {
    const auto result = waitpid(pid_, &status_, WNOHANG);
    if (result == pid_ || (result == -1 && errno == ECHILD)) {
      return;
    }
    std::this_thread::sleep_for(10ms);
  }
  kill(pid_, SIGKILL);
  while (waitpid(pid_, &status_, 0) == -1 && errno == EINTR) {}
}

} // namespace adbidable::tests

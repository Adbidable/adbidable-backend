#pragma once

#include <chrono>
#include <cstdio>
#include <memory>
#include <string>

#include <sys/types.h>

namespace adbidable::tests {

/// Run a single application with isolated port settings and capture stderr.
class ServerProcess {
public:
  explicit ServerProcess(std::string executable, std::string bidder_port = {},
                         std::string management_port = {});
  ~ServerProcess();
  ServerProcess(const ServerProcess&) = delete;
  ServerProcess& operator=(const ServerProcess&) = delete;

  bool running();
  bool wait_for_exit(std::chrono::milliseconds timeout);
  int exit_code() const;
  std::string errors() const;

private:
  std::unique_ptr<std::FILE, decltype(&std::fclose)> log_{std::tmpfile(),
                                                          &std::fclose};
  pid_t pid_ = -1;
  int status_ = 0;
};

} // namespace adbidable::tests

#pragma once

#include <functional>
#include <map>
#include <string>
#include <string_view>
#include <utility>

namespace adbidable::tests::mocks {

class MockResponse {
public:
  void onData(auto callback) {
    data = std::move(callback);
  }
  void onAborted(auto callback) {
    aborted = std::move(callback);
  }
  void cork(auto callback) {
    callback();
  }

  MockResponse* writeStatus(std::string_view value) {
    status = value;
    return this;
  }

  MockResponse* writeHeader(std::string_view key, std::string_view value) {
    headers.emplace(key, value);
    return this;
  }

  void end(std::string_view payload = {}, bool close_connection = false) {
    body = payload;
    close = close_connection;
    ++responses;
  }

  std::function<void(std::string_view, bool)> data;
  std::function<void()> aborted;
  std::string status = "200 OK";
  std::map<std::string, std::string> headers;
  std::string body;
  bool close = false;
  int responses = 0;
};

} // namespace adbidable::tests::mocks

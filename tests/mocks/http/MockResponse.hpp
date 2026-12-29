#pragma once

#include <functional>
#include <map>
#include <string>
#include <string_view>
#include <utility>

#include "core/http/http_handler.hpp"

namespace adbidable::tests::mocks {

class MockResponse : public core::http::Response {
public:
  void onData(DataHandler callback) override {
    data = std::move(callback);
  }
  void onAborted(std::function<void()> callback) override {
    aborted = std::move(callback);
  }
  void cork(std::function<void()> callback) override {
    callback();
  }

  MockResponse* writeStatus(std::string_view value) override {
    status = value;
    return this;
  }

  MockResponse* writeHeader(std::string_view key,
                            std::string_view value) override {
    headers.emplace(key, value);
    return this;
  }

  void end(std::string_view payload = {},
           bool close_connection = false) override {
    body = payload;
    close = close_connection;
    ++responses;
  }

  DataHandler data;
  std::function<void()> aborted;
  std::string status = "200 OK";
  std::map<std::string, std::string> headers;
  std::string body;
  bool close = false;
  int responses = 0;
};

} // namespace adbidable::tests::mocks

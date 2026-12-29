#pragma once

#include <functional>
#include <string_view>

namespace adbidable::core::http {

class Request {
public:
  virtual ~Request();
  virtual std::string_view getParameter(std::string_view name) = 0;
};

class Response {
public:
  using DataHandler = std::function<void(Response*, std::string_view, bool)>;

  virtual ~Response();
  virtual Response* writeStatus(std::string_view status) = 0;
  virtual Response* writeHeader(std::string_view name,
                                std::string_view value) = 0;
  virtual void end(std::string_view body = {}, bool close = false) = 0;
  virtual void onAborted(std::function<void()> callback) = 0;
  // The response passed to each chunk callback is valid for that call only.
  virtual void onData(DataHandler callback) = 0;
  virtual void cork(std::function<void()> callback) = 0;
};

using HttpHandler = void(Response* response, Request* request);
using Callback = std::function<HttpHandler>;

} // namespace adbidable::core::http

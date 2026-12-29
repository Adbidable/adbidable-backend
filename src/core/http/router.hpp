#pragma once

#include <string_view>

#include <App.h>

#include "http_handler.hpp"

namespace adbidable::core::http {

class Router {
public:
  virtual ~Router() = default;
  virtual void get(std::string_view path, Callback handler) = 0;
  virtual void post(std::string_view path, Callback handler) = 0;
};

class UwsRouter final : public Router {
public:
  explicit UwsRouter(uWS::App& app);
  void get(std::string_view path, Callback handler) override;
  void post(std::string_view path, Callback handler) override;

private:
  uWS::App& app_;
};

} // namespace adbidable::core::http

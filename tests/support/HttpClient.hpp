#pragma once

#include <cstdint>
#include <string>
#include <string_view>

#include <boost/beast/http.hpp>

namespace adbidable::tests {

class ServerProcess;

using Response = boost::beast::http::response<boost::beast::http::string_body>;

std::uint16_t available_port(std::uint16_t port = 0);

class HttpClient {
public:
  explicit HttpClient(std::uint16_t port) : port_(port) {}
  void check_health(ServerProcess& server) const;
  Response get(std::string_view path) const;
  Response post(std::string_view path, std::string body = {},
                bool chunked = false) const;

private:
  Response request(boost::beast::http::verb method, std::string_view path,
                   std::string body, bool chunked) const;
  std::uint16_t port_;
};

} // namespace adbidable::tests

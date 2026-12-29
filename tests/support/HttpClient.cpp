#include <chrono>
#include <thread>
#include <utility>

#include <boost/asio/ip/tcp.hpp>
#include <boost/asio/write.hpp>
#include <boost/beast/core.hpp>
#include <gtest/gtest.h>

#include "HttpClient.hpp"
#include "ServerProcess.hpp"
#include "core/helpers/json.hpp"

namespace adbidable::tests {

namespace json = adbidable::core::helpers::json;

namespace asio = boost::asio;
namespace http = boost::beast::http;
using asio::ip::tcp;
using namespace std::chrono_literals;

std::uint16_t available_port(std::uint16_t port) {
  asio::io_context context;
  tcp::acceptor probe(context, {asio::ip::address_v4::loopback(), port});
  return probe.local_endpoint().port();
}

Response HttpClient::request(http::verb method, std::string_view path,
                             std::string body, bool chunked) const {
  asio::io_context context;
  boost::beast::tcp_stream stream(context);
  stream.connect(tcp::endpoint(asio::ip::address_v4::loopback(), port_));
  http::request<http::string_body> message(method, path, 11);
  message.set(http::field::host, "127.0.0.1");
  message.set(http::field::content_type, "application/json");
  message.keep_alive(false);
  message.body() = std::move(body);
  if (chunked) {
    message.chunked(true);
    http::request_serializer<http::string_body> serializer(message);
    http::write_header(stream, serializer);
    const std::string_view data(message.body());
    const auto middle = data.size() / 2;
    asio::write(stream, http::make_chunk(asio::buffer(data.substr(0, middle))));
    asio::write(stream, http::make_chunk(asio::buffer(data.substr(middle))));
    asio::write(stream, http::make_chunk_last());
  } else {
    message.prepare_payload();
    http::write(stream, message);
  }

  boost::beast::flat_buffer buffer;
  Response response;
  boost::system::error_code error;
  stream.expires_after(3s);
  http::async_read(stream, buffer, response,
                   [&](auto ec, std::size_t) { error = ec; });
  context.run();
  if (error) {
    throw boost::system::system_error(error);
  }
  return response;
}

Response HttpClient::get(std::string_view path) const {
  return request(http::verb::get, path, {}, false);
}

Response HttpClient::post(std::string_view path, std::string body,
                          bool chunked) const {
  return request(http::verb::post, path, std::move(body), chunked);
}

void HttpClient::check_health(ServerProcess& server) const {
  const auto deadline = std::chrono::steady_clock::now() + 10s;
  while (std::chrono::steady_clock::now() < deadline) {
    ASSERT_TRUE(server.running()) << server.errors();
    try {
      const auto response = get("/health");
      ASSERT_EQ(response.result(), http::status::ok);
      const auto type = response[http::field::content_type];
      EXPECT_EQ(type.substr(0, type.find(';')), "application/json");
      EXPECT_EQ(json::parse(response.body()).value(),
                json::parse(R"({"status":"ok"})").value());
      EXPECT_TRUE(server.running()) << server.errors();
      return;
    } catch (const boost::system::system_error& error) {
      if (error.code() != asio::error::connection_refused) {
        throw;
      }
      std::this_thread::sleep_for(50ms);
    }
  }
  FAIL() << "Server failed to start on port " << port_ << ": "
         << server.errors();
}

} // namespace adbidable::tests

#include <string>
#include <utility>

#include "router.hpp"

namespace adbidable::core::http {
namespace {

class UwsRequest final : public Request {
public:
  explicit UwsRequest(uWS::HttpRequest* request) : request_(request) {}

  std::string_view getParameter(std::string_view name) override {
    return request_->getParameter(name);
  }

private:
  uWS::HttpRequest* request_;
};

class UwsResponse final : public Response {
public:
  explicit UwsResponse(uWS::HttpResponse<false>* response)
      : response_(response) {}

  Response* writeStatus(std::string_view status) override {
    response_->writeStatus(status);
    return this;
  }

  Response* writeHeader(std::string_view name,
                        std::string_view value) override {
    response_->writeHeader(name, value);
    return this;
  }

  void end(std::string_view body, bool close) override {
    response_->end(body, close);
  }

  void onAborted(std::function<void()> callback) override {
    response_->onAborted(std::move(callback));
  }

  void onData(DataHandler callback) override {
    // Only the native response survives the initial route callback.
    response_->onData([native = response_, callback = std::move(callback)](
                        std::string_view chunk, bool last) {
      UwsResponse response(native);
      callback(&response, chunk, last);
    });
  }

  void cork(std::function<void()> callback) override {
    response_->cork(std::move(callback));
  }

private:
  uWS::HttpResponse<false>* response_;
};

auto adapt(Callback handler) {
  return [handler = std::move(handler)](uWS::HttpResponse<false>* response,
                                        uWS::HttpRequest* request) {
    UwsResponse http_response(response);
    UwsRequest http_request(request);
    handler(&http_response, &http_request);
  };
}

} // namespace

UwsRouter::UwsRouter(uWS::App& app) : app_(app) {}

void UwsRouter::get(std::string_view path, Callback handler) {
  app_.get(std::string(path), adapt(std::move(handler)));
}

void UwsRouter::post(std::string_view path, Callback handler) {
  app_.post(std::string(path), adapt(std::move(handler)));
}

} // namespace adbidable::core::http

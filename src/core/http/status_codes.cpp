#include "status_codes.hpp"

namespace adbidable::core::http::status {

// 1xx Informational
constinit const std::string_view Continue = "100 Continue";
constinit const std::string_view SwitchingProtocols = "101 Switching Protocols";
constinit const std::string_view Processing = "102 Processing";
constinit const std::string_view EarlyHints = "103 Early Hints";

// 2xx Success
constinit const std::string_view OK = "200 OK";
constinit const std::string_view Created = "201 Created";
constinit const std::string_view Accepted = "202 Accepted";
constinit const std::string_view NonAuthoritativeInformation =
  "203 Non-Authoritative Information";
constinit const std::string_view NoContent = "204 No Content";
constinit const std::string_view ResetContent = "205 Reset Content";
constinit const std::string_view PartialContent = "206 Partial Content";
constinit const std::string_view MultiStatus = "207 Multi-Status";
constinit const std::string_view AlreadyReported = "208 Already Reported";
constinit const std::string_view IMUsed = "226 IM Used";

// 3xx Redirection
constinit const std::string_view MultipleChoices = "300 Multiple Choices";
constinit const std::string_view MovedPermanently = "301 Moved Permanently";
constinit const std::string_view Found = "302 Found";
constinit const std::string_view SeeOther = "303 See Other";
constinit const std::string_view NotModified = "304 Not Modified";
constinit const std::string_view UseProxy = "305 Use Proxy";
constinit const std::string_view TemporaryRedirect = "307 Temporary Redirect";
constinit const std::string_view PermanentRedirect = "308 Permanent Redirect";

// 4xx Client errors
constinit const std::string_view BadRequest = "400 Bad Request";
constinit const std::string_view Unauthorized = "401 Unauthorized";
constinit const std::string_view PaymentRequired = "402 Payment Required";
constinit const std::string_view Forbidden = "403 Forbidden";
constinit const std::string_view NotFound = "404 Not Found";
constinit const std::string_view MethodNotAllowed = "405 Method Not Allowed";
constinit const std::string_view NotAcceptable = "406 Not Acceptable";
constinit const std::string_view ProxyAuthenticationRequired =
  "407 Proxy Authentication Required";
constinit const std::string_view RequestTimeout = "408 Request Timeout";
constinit const std::string_view Conflict = "409 Conflict";
constinit const std::string_view Gone = "410 Gone";
constinit const std::string_view LengthRequired = "411 Length Required";
constinit const std::string_view PreconditionFailed = "412 Precondition Failed";
// Preserve the reason phrase already sent by the bidder.
constinit const std::string_view PayloadTooLarge = "413 Payload Too Large";
constinit const std::string_view URITooLong = "414 URI Too Long";
constinit const std::string_view UnsupportedMediaType =
  "415 Unsupported Media Type";
constinit const std::string_view RangeNotSatisfiable =
  "416 Range Not Satisfiable";
constinit const std::string_view ExpectationFailed = "417 Expectation Failed";
constinit const std::string_view MisdirectedRequest = "421 Misdirected Request";
constinit const std::string_view UnprocessableContent =
  "422 Unprocessable Content";
constinit const std::string_view Locked = "423 Locked";
constinit const std::string_view FailedDependency = "424 Failed Dependency";
constinit const std::string_view TooEarly = "425 Too Early";
constinit const std::string_view UpgradeRequired = "426 Upgrade Required";
constinit const std::string_view PreconditionRequired =
  "428 Precondition Required";
constinit const std::string_view TooManyRequests = "429 Too Many Requests";
constinit const std::string_view RequestHeaderFieldsTooLarge =
  "431 Request Header Fields Too Large";
constinit const std::string_view UnavailableForLegalReasons =
  "451 Unavailable For Legal Reasons";

// 5xx Server errors
constinit const std::string_view InternalServerError =
  "500 Internal Server Error";
constinit const std::string_view NotImplemented = "501 Not Implemented";
constinit const std::string_view BadGateway = "502 Bad Gateway";
constinit const std::string_view ServiceUnavailable = "503 Service Unavailable";
constinit const std::string_view GatewayTimeout = "504 Gateway Timeout";
constinit const std::string_view HTTPVersionNotSupported =
  "505 HTTP Version Not Supported";
constinit const std::string_view VariantAlsoNegotiates =
  "506 Variant Also Negotiates";
constinit const std::string_view InsufficientStorage =
  "507 Insufficient Storage";
constinit const std::string_view LoopDetected = "508 Loop Detected";
constinit const std::string_view NetworkAuthenticationRequired =
  "511 Network Authentication Required";

} // namespace adbidable::core::http::status

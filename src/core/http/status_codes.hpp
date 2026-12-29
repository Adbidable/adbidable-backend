#pragma once

#include <string_view>

namespace adbidable::core::http::status {

// 1xx Informational
extern const std::string_view Continue;
extern const std::string_view SwitchingProtocols;
extern const std::string_view Processing;
extern const std::string_view EarlyHints;

// 2xx Success
extern const std::string_view OK;
extern const std::string_view Created;
extern const std::string_view Accepted;
extern const std::string_view NonAuthoritativeInformation;
extern const std::string_view NoContent;
extern const std::string_view ResetContent;
extern const std::string_view PartialContent;
extern const std::string_view MultiStatus;
extern const std::string_view AlreadyReported;
extern const std::string_view IMUsed;

// 3xx Redirection
extern const std::string_view MultipleChoices;
extern const std::string_view MovedPermanently;
extern const std::string_view Found;
extern const std::string_view SeeOther;
extern const std::string_view NotModified;
extern const std::string_view UseProxy;
extern const std::string_view TemporaryRedirect;
extern const std::string_view PermanentRedirect;

// 4xx Client errors
extern const std::string_view BadRequest;
extern const std::string_view Unauthorized;
extern const std::string_view PaymentRequired;
extern const std::string_view Forbidden;
extern const std::string_view NotFound;
extern const std::string_view MethodNotAllowed;
extern const std::string_view NotAcceptable;
extern const std::string_view ProxyAuthenticationRequired;
extern const std::string_view RequestTimeout;
extern const std::string_view Conflict;
extern const std::string_view Gone;
extern const std::string_view LengthRequired;
extern const std::string_view PreconditionFailed;
extern const std::string_view PayloadTooLarge;
extern const std::string_view URITooLong;
extern const std::string_view UnsupportedMediaType;
extern const std::string_view RangeNotSatisfiable;
extern const std::string_view ExpectationFailed;
extern const std::string_view MisdirectedRequest;
extern const std::string_view UnprocessableContent;
extern const std::string_view Locked;
extern const std::string_view FailedDependency;
extern const std::string_view TooEarly;
extern const std::string_view UpgradeRequired;
extern const std::string_view PreconditionRequired;
extern const std::string_view TooManyRequests;
extern const std::string_view RequestHeaderFieldsTooLarge;
extern const std::string_view UnavailableForLegalReasons;

// 5xx Server errors
extern const std::string_view InternalServerError;
extern const std::string_view NotImplemented;
extern const std::string_view BadGateway;
extern const std::string_view ServiceUnavailable;
extern const std::string_view GatewayTimeout;
extern const std::string_view HTTPVersionNotSupported;
extern const std::string_view VariantAlsoNegotiates;
extern const std::string_view InsufficientStorage;
extern const std::string_view LoopDetected;
extern const std::string_view NetworkAuthenticationRequired;

} // namespace adbidable::core::http::status

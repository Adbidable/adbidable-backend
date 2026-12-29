#include "common.hpp"

namespace adbidable::ortb::json::detail {

Result<void> validate_object(const structs::BidRequest& request,
                             const std::string& path) {
  const auto contexts = static_cast<int>(request.site.has_value()) +
                        static_cast<int>(request.app.has_value()) +
                        static_cast<int>(request.dooh.has_value());
  if (contexts > 1) {
    return error_at(path, "site, app and dooh are mutually exclusive");
  }
  return {};
}

Result<void> validate_object(const structs::Qty& quantity,
                             const std::string& path) {
  if (quantity.sourcetype == 1 &&
      (!quantity.vendor || quantity.vendor->empty())) {
    return error_at(field_path(path, "vendor"),
                    "required when sourcetype is 1");
  }
  return {};
}

} // namespace adbidable::ortb::json::detail

# Bidder application
add_library(adbidable_bidder_routes STATIC
    src/apps/bidder/dependencies.cpp
    src/apps/bidder/routing.cpp
    src/apps/bidder/handlers/BidHandler.cpp
    src/apps/bidder/handlers/BidRequestHandler.cpp
    src/apps/bidder/handlers/HealthHandler.cpp
)
target_link_libraries(adbidable_bidder_routes
    PUBLIC adbidable::core::http adbidable::core::bid_requests
    PRIVATE adbidable::core::di adbidable::core::json
)

add_executable(adbidable_bidder src/apps/bidder/main.cpp)
target_link_libraries(adbidable_bidder PRIVATE adbidable::core::helpers adbidable_bidder_routes)

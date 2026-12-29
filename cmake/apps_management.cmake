# Management application
add_library(adbidable_management_routes STATIC
    src/apps/management/dependencies.cpp
    src/apps/management/routing.cpp
    src/apps/management/handlers/HealthHandler.cpp
    src/apps/management/handlers/UsersHandler.cpp
)
target_link_libraries(adbidable_management_routes
    PUBLIC adbidable::core::http adbidable::core::users
    PRIVATE adbidable::core::di adbidable::core::json
)

add_executable(adbidable_management src/apps/management/main.cpp)
target_link_libraries(adbidable_management PRIVATE adbidable::core::helpers adbidable_management_routes)

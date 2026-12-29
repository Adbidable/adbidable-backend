option(BUILD_TESTING "Build test targets" ON)

# C++26 configuration and validation
set(CMAKE_CXX_STANDARD 26)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin")

try_compile(
    CPP_STANDARD_SUPPORTED
    SOURCES "${CMAKE_CURRENT_SOURCE_DIR}/tests/build/cpp_standard_test.cpp"
    CXX_STANDARD 26
    CXX_STANDARD_REQUIRED ON
    CXX_EXTENSIONS OFF
    NO_CACHE
    OUTPUT_VARIABLE CPP_STANDARD_CHECK_OUTPUT
)
if(NOT CPP_STANDARD_SUPPORTED)
    message(FATAL_ERROR
        "The C++26 standard check failed:\n${CPP_STANDARD_CHECK_OUTPUT}"
    )
endif()

add_executable(cpp_standard_test tests/build/cpp_standard_test.cpp)
target_compile_features(cpp_standard_test PRIVATE cxx_std_26)

# Dependencies
include(FetchContent)
find_package(Boost 1.90 CONFIG REQUIRED COMPONENTS json)
include("${CMAKE_CURRENT_LIST_DIR}/boost_di.cmake")
include("${CMAKE_CURRENT_LIST_DIR}/uwebsockets.cmake")

# Shared core libraries
add_library(adbidable_core_helpers
    src/core/helpers/env.cpp
    src/core/helpers/role.cpp
)
add_library(adbidable::core::helpers ALIAS adbidable_core_helpers)
target_include_directories(adbidable_core_helpers PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/src")

add_library(adbidable_core_json src/core/helpers/json.cpp)
add_library(adbidable::core::json ALIAS adbidable_core_json)
target_include_directories(adbidable_core_json PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/src")
target_link_libraries(adbidable_core_json PUBLIC Boost::json)

add_library(adbidable_core_di INTERFACE)
add_library(adbidable::core::di ALIAS adbidable_core_di)
target_include_directories(adbidable_core_di INTERFACE "${CMAKE_CURRENT_SOURCE_DIR}/src")
target_link_libraries(adbidable_core_di INTERFACE Boost.DI)

add_library(adbidable_core_structs src/core/structs/User.cpp)
add_library(adbidable::core::structs ALIAS adbidable_core_structs)
target_include_directories(adbidable_core_structs PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/src")
target_link_libraries(adbidable_core_structs PRIVATE adbidable::core::helpers)

add_library(adbidable_core_users
    src/core/repositories/DummyUsersRepository.cpp
    src/core/services/UsersService.cpp
)
add_library(adbidable::core::users ALIAS adbidable_core_users)
target_link_libraries(adbidable_core_users PUBLIC adbidable::core::structs)

add_library(adbidable_core_bid_requests src/core/services/BidRequestService.cpp)
add_library(adbidable::core::bid_requests ALIAS adbidable_core_bid_requests)
target_include_directories(adbidable_core_bid_requests PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/src")
target_link_libraries(adbidable_core_bid_requests PRIVATE adbidable::ortb adbidable::core::json)

add_library(adbidable_core_http
    src/core/http/http_handler.cpp
    src/core/http/router.cpp
    src/core/http/status_codes.cpp
)
add_library(adbidable::core::http ALIAS adbidable_core_http)
target_include_directories(adbidable_core_http PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/src")
target_link_libraries(adbidable_core_http PUBLIC adbidable::uwebsockets)

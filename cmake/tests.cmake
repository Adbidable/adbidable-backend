# Unit and integration tests
enable_testing()

FetchContent_Declare(
    googletest
    URL https://github.com/google/googletest/archive/refs/tags/v1.17.0.zip
)
set(BUILD_GMOCK ON)
FetchContent_MakeAvailable(googletest)
include(GoogleTest)

# One test file per relative source stem, including header-only models.
file(GLOB_RECURSE sources CONFIGURE_DEPENDS RELATIVE "${PROJECT_SOURCE_DIR}/src"
    "src/*.cpp" "src/*.hpp" "src/*.inc")
file(GLOB_RECURSE tests CONFIGURE_DEPENDS RELATIVE "${PROJECT_SOURCE_DIR}"
    "tests/apps/*.cpp" "tests/core/*.cpp" "tests/ortb/*.cpp")
set(expected_tests)
foreach(source IN LISTS sources)
    string(REGEX REPLACE "[.](cpp|hpp|inc)$" "_test.cpp" test_file "${source}")
    list(APPEND expected_tests "tests/${test_file}")
endforeach()
list(REMOVE_DUPLICATES expected_tests)
foreach(path IN LISTS expected_tests)
    if(NOT path IN_LIST tests)
        message(FATAL_ERROR "Missing mirrored test: ${path}")
    endif()
endforeach()
foreach(path IN LISTS tests)
    if(NOT path IN_LIST expected_tests)
        message(FATAL_ERROR "Test has no matching source: ${path}")
    endif()
endforeach()

function(add_mirrored_tests target directory)
    set(files ${tests})
    list(FILTER files INCLUDE REGEX "^tests/${directory}/")
    add_executable(${target} ${files})
    target_include_directories(${target} PRIVATE "${PROJECT_SOURCE_DIR}/tests")
    target_link_libraries(${target} PRIVATE ${ARGN})
endfunction()

foreach(component IN ITEMS structs http helpers)
    set(target adbidable_core_${component}_tests)
    add_mirrored_tests(${target} core/${component} GTest::gtest_main adbidable::core::${component})
    gtest_discover_tests(${target} PROPERTIES LABELS ${component})
endforeach()
target_link_libraries(adbidable_core_structs_tests PRIVATE adbidable::core::helpers)
target_link_libraries(adbidable_core_helpers_tests PRIVATE adbidable::core::json adbidable::core::di)

add_mirrored_tests(adbidable_ortb_tests ortb GTest::gtest_main adbidable::ortb)
gtest_discover_tests(adbidable_ortb_tests PROPERTIES LABELS ortb)
set_target_properties(adbidable_ortb_tests PROPERTIES UNITY_BUILD ON)

add_library(adbidable_test_support STATIC
    tests/support/HttpClient.cpp
    tests/support/ServerProcess.cpp
)
target_link_libraries(adbidable_test_support PUBLIC GTest::gtest adbidable::core::json Threads::Threads)

foreach(app IN ITEMS management bidder)
    set(target adbidable_${app}_tests)
    add_mirrored_tests(${target} apps/${app}
        GTest::gmock_main adbidable_${app}_routes adbidable_test_support adbidable::core::di)
    target_compile_definitions(${target} PRIVATE APP_EXECUTABLE="$<TARGET_FILE:adbidable_${app}>")
    add_dependencies(${target} adbidable_${app})
    gtest_discover_tests(${target} PROPERTIES LABELS ${app}
        RESOURCE_LOCK adbidable_port_8080 TIMEOUT 25)
endforeach()

# Run the core service and repository tests with their respective app checks.
target_sources(adbidable_management_tests PRIVATE
    tests/core/services/UsersService_test.cpp
    tests/core/repositories/UsersRepository_test.cpp
    tests/core/repositories/DummyUsersRepository_test.cpp
)
target_sources(adbidable_bidder_tests PRIVATE tests/core/services/BidRequestService_test.cpp)

add_test(NAME cpp_standard_test COMMAND cpp_standard_test)

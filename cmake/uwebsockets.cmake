find_package(Threads REQUIRED)

FetchContent_Declare(uwebsockets
    GIT_REPOSITORY https://github.com/uNetworking/uWebSockets.git
    GIT_TAG v20.74.0
    GIT_SHALLOW TRUE
    GIT_SUBMODULES uSockets
    GIT_SUBMODULES_RECURSE FALSE
)
FetchContent_MakeAvailable(uwebsockets)

set(usockets_dir "${uwebsockets_SOURCE_DIR}/uSockets/src")
add_library(adbidable_usockets STATIC
    "${usockets_dir}/bsd.c"
    "${usockets_dir}/context.c"
    "${usockets_dir}/loop.c"
    "${usockets_dir}/socket.c"
    "${usockets_dir}/udp.c"
    "${usockets_dir}/eventing/epoll_kqueue.c"
)
target_compile_definitions(adbidable_usockets PUBLIC LIBUS_NO_SSL)
target_include_directories(adbidable_usockets SYSTEM PUBLIC "${usockets_dir}")
target_link_libraries(adbidable_usockets PUBLIC Threads::Threads)

add_library(adbidable_uwebsockets INTERFACE)
add_library(adbidable::uwebsockets ALIAS adbidable_uwebsockets)
target_include_directories(adbidable_uwebsockets SYSTEM INTERFACE "${uwebsockets_SOURCE_DIR}/src")
target_compile_definitions(adbidable_uwebsockets INTERFACE UWS_NO_ZLIB)
target_link_libraries(adbidable_uwebsockets INTERFACE adbidable_usockets)

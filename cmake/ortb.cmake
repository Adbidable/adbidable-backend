add_library(adbidable_ortb
    src/ortb/json/decode.cpp
    src/ortb/json/encode.cpp
    src/ortb/json/validation.cpp
)
add_library(adbidable::ortb ALIAS adbidable_ortb)
target_include_directories(adbidable_ortb PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/src")
target_link_libraries(adbidable_ortb PUBLIC adbidable::core::json)

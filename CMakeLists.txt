cmake_minimum_required(VERSION 4.2)
project(adbidable VERSION 0.1.24 LANGUAGES C CXX)

include(cmake/core.cmake)
include(cmake/ortb.cmake)
include(cmake/apps.cmake)

if(BUILD_TESTING)
  include(cmake/tests.cmake)
endif()

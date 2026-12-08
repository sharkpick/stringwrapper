cmake_minimum_required(VERSION 3.10.0)
project(stringwrapper VERSION 0.1.0 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include(FetchContent)
FetchContent_Declare(
    googletest
    GIT_REPOSITORY https://github.com/google/googletest.git
    GIT_TAG v1.18.0
)

set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)

FetchContent_MakeAvailable(googletest)

add_library(stringwrapper src/stringwrapper.cpp)
include_directories(stringwrapper PUBLIC include/)

add_executable(stringwrapper_tests tests/src/stringwrapper_tests.cpp)
target_link_libraries(stringwrapper_tests stringwrapper GTest::gtest_main)
include_directories(stringwrapper_tests PUBLIC stringwrapper)

include(CTest)
enable_testing()
include(GoogleTest)
gtest_discover_tests(stringwrapper_tests)

set(CPACK_PROJECT_NAME ${PROJECT_NAME})
set(CPACK_PROJECT_VERSION ${PROJECT_VERSION})
include(CPack)

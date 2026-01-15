cmake_minimum_required(VERSION 3.10)

project(SmartHub VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_STANDARD_REQUIRED ON)

# Third-Party Dependencies
option(HTTPLIB_COMPILE "Enable httplib compile" OFF)
option(HTTPLIB_REQUIRE_OPENSSL "Enable OpenSSL" OFF)
set(HTTPLIB_USE_ZSTD_IF_AVAILABLE OFF)

# add external libraries

# add_subdirectory(external/cpp-httplib)

if(MSVC)
    add_compile_options(/W4 /WX)
else()
    add_compile_options(-Wall -Wextra -Wpedantic -Werror)
endif()

add_subdirectory(src/core)
add_subdirectory(src/platform)
add_subdirectory(app)
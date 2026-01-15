find_package(Boost REQUIRED)

add_library(core_lib STATIC
    EventLoop.cpp
    NetworkManager.cpp
)

target_include_directories(core_lib PUBLIC
    ${CMAKE_SOURCE_DIR}/include
)

find_package(Threads REQUIRED)
target_link_libraries(core_lib PUBLIC Threads::Threads Boost::boost)
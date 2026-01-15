add_executable(SmartHub main.cpp)

target_link_libraries(SmartHub PRIVATE
    platform_lib
    core_lib
)
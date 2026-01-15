add_library(platform_lib STATIC
    SimulatedTempSensor.cpp
)

target_include_directories(platform_lib PUBLIC
    ${CMAKE_SOURCE_DIR}/include
)

target_link_libraries(platform_lib PUBLIC core_lib)
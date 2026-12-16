cmake_minimum_required(VERSION 3.20.0)

find_package(Zephyr REQUIRED HINTS $ENV{ZEPHYR_BASE})
project(test_drivers)

target_include_directories(app PRIVATE
    ../../include
)

target_sources(app PRIVATE
    src/main.cpp
    src/test_zephyr_pwm.cpp
    ../../src/drivers/zephyr_pwm.cpp
)
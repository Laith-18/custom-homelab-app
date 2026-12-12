cmake_minimum_required(VERSION 3.20)
project(hub_learning LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_compile_options(-Wall -Wextra -pedantic)

if(CMAKE_BUILD_TYPE STREQUAL "Debug")
  add_compile_options(-fsanitize=address,undefined)
  add_link_options(-fsanitize=address,undefined)
endif()

find_package(nlohmann_json 3 REQUIRED)

add_library(stats STATIC src/Version.cpp src/Parse.cpp src/Cpu.cpp src/Sensors.cpp src/Disk.cpp src/SystemStats.cpp)
target_include_directories(stats PUBLIC src)
target_link_libraries(stats PUBLIC nlohmann_json::nlohmann_json)

enable_testing()

add_executable(test_version tests/test_version.cpp)
target_link_libraries(test_version PRIVATE stats)
add_test(NAME test_version COMMAND test_version)

add_executable(test_scopetimer tests/test_scopetimer.cpp)
target_link_libraries(test_scopetimer PRIVATE stats)
add_test(NAME test_scopetimer COMMAND test_scopetimer)

add_executable(test_parse tests/test_parse.cpp)
target_link_libraries(test_parse PRIVATE stats)
add_test(NAME test_parse COMMAND test_parse)

add_executable(test_cpu tests/test_cpu.cpp)
target_link_libraries(test_cpu PRIVATE stats)
add_test(NAME test_cpu COMMAND test_cpu)

add_executable(test_sensors tests/test_sensors.cpp)
target_link_libraries(test_sensors PRIVATE stats)
add_test(NAME test_sensors COMMAND test_sensors)

add_executable(test_disk tests/test_disk.cpp)
target_link_libraries(test_disk PRIVATE stats)
add_test(NAME test_disk COMMAND test_disk)

add_executable(test_systemstats tests/test_systemstats.cpp)
target_link_libraries(test_systemstats PRIVATE stats)
add_test(NAME test_systemstats COMMAND test_systemstats)

add_executable(stats_demo src/main.cpp)
target_link_libraries(stats_demo PRIVATE stats)

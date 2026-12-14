cmake_minimum_required(VERSION 3.20)
project(hub LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_compile_options(-Wall -Wextra -pedantic)

if(CMAKE_BUILD_TYPE STREQUAL "Debug")
  add_compile_options(-fsanitize=address,undefined)
  add_link_options(-fsanitize=address,undefined)
endif()

find_package(Drogon CONFIG REQUIRED)
find_package(nlohmann_json 3 REQUIRED)
find_package(CURL REQUIRED)

add_library(hub_core STATIC
  src/Config.cpp src/Secrets.cpp src/Http.cpp src/Routes.cpp
  src/Version.cpp src/Parse.cpp src/Cpu.cpp src/Sensors.cpp src/Disk.cpp src/SystemStats.cpp)
target_include_directories(hub_core PUBLIC src)
target_link_libraries(hub_core PUBLIC nlohmann_json::nlohmann_json Drogon::Drogon)

add_executable(hub src/main.cpp)
target_link_libraries(hub PRIVATE hub_core)

enable_testing()
# One executable per test file, linked to hub_core and registered with add_test.
foreach(t test_config test_secrets test_version test_scopetimer test_parse test_cpu test_sensors test_disk test_systemstats)
  add_executable(${t} tests/${t}.cpp)
  target_link_libraries(${t} PRIVATE hub_core)
  add_test(NAME ${t} COMMAND ${t})
endforeach()

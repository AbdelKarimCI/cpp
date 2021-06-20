cmake_minimum_required(VERSION 3.19)
project(cpp_invoice LANGUAGES CXX VERSION 0.1.0)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(BUILD_CONSOLE_APP "Build the console UI" ON)
option(BUILD_API_APP "Build the REST API" ON)
option(BUILD_WEB_APP "Build the HTML web server" ON)
option(BUILD_DESKTOP_APP "Build the Qt desktop client" OFF)
option(BUILD_TESTS "Build the unit test suite" ON)

list(APPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/cmake")

add_subdirectory(libs/invoice)

if (BUILD_CONSOLE_APP)
    add_subdirectory(apps/console)
endif()

if (BUILD_API_APP)
    add_subdirectory(apps/api)
endif()

if (BUILD_WEB_APP)
    add_subdirectory(apps/web)
endif()

if (BUILD_DESKTOP_APP)
    add_subdirectory(apps/desktop)
endif()

if (BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()


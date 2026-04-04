cmake_minimum_required(VERSION 3.24)

project(ColossusEngine VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set_property(GLOBAL PROPERTY USE_FOLDERS ON)

option(COLOSSUS_BUILD_EDITOR "Build the Colossus Editor" ON)
option(COLOSSUS_BUILD_SANDBOX "Build the sandbox prototype app" ON)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)

include(${CMAKE_SOURCE_DIR}/CMake/Dependencies.cmake)

enable_testing()

add_subdirectory(Engine)

if (COLOSSUS_BUILD_EDITOR)
    add_subdirectory(Editor)
endif ()

if (COLOSSUS_BUILD_SANDBOX)
    add_subdirectory(Sandbox)
endif ()

add_subdirectory(Tests)

cmake_minimum_required(VERSION 3.24)

project(ColossusEngine
    VERSION 0.1.0
    DESCRIPTION "A solo-developer-friendly experimental game engine for fast 3D prototyping."
    LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set_property(GLOBAL PROPERTY USE_FOLDERS ON)

option(COLOSSUS_BUILD_EDITOR "Build the Colossus Editor application." ON)
option(COLOSSUS_BUILD_SANDBOX "Build the Sandbox runtime application." ON)
option(COLOSSUS_WARNINGS_AS_ERRORS "Treat compiler warnings as errors." OFF)

set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

include(${CMAKE_CURRENT_SOURCE_DIR}/CMake/CompilerWarnings.cmake)
include(${CMAKE_CURRENT_SOURCE_DIR}/CMake/Dependencies.cmake)

colossus_configure_dependencies()

add_subdirectory(Engine)

if (COLOSSUS_BUILD_EDITOR)
    add_subdirectory(Editor)
endif()

if (COLOSSUS_BUILD_SANDBOX)
    add_subdirectory(Sandbox)
endif()

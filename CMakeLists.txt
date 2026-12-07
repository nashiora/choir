cmake_minimum_required(VERSION 3.20)

# In-tree builds can clutter the workspace and be a headache to support properly; disallow.
if (CMAKE_CURRENT_SOURCE_DIR STREQUAL CMAKE_CURRENT_BINARY_DIR)
    message(FATAL_ERROR "In-tree build detected; please build in a separate directory")
endif ()


project (choir LANGUAGES C)
set(CMAKE_C_STANDARD 23)


set(CHOIR_ENABLE_CLANGD_LSP          ON    CACHE BOOL   "Enable/Disable output of compile commands during generation")
set(CHOIR_SYMLINK_COMPILE_COMMANDS   OFF   CACHE BOOL   "Symlink the generated compile commands to the source root")
set(CHOIR_ENABLE_SANITIZERS          OFF   CACHE BOOL   "Build with as many sanitizers as able")


set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")


# Clangd LSP support
if (CHOIR_ENABLE_CLANGD_LSP)
    set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
    if (CHOIR_SYMLINK_COMPILE_COMMANDS)
        execute_process(
                COMMAND ${CMAKE_COMMAND} -E create_symlink
                ${CMAKE_BINARY_DIR}/compile_commands.json
                ${CMAKE_SOURCE_DIR}/compile_commands.json
        )
    endif (CHOIR_SYMLINK_COMPILE_COMMANDS)
endif (CHOIR_ENABLE_CLANGD_LSP)


# == Project compiler options


add_library(options INTERFACE)
target_compile_options(options INTERFACE -fdefer-ts)

if (CHOIR_ENABLE_SANITIZERS)
    if (MSVC)
        target_compile_options(options INTERFACE /fsanitize=address)
        target_link_options(options INTERFACE /fsanitize=address)
    else ()
        target_compile_options(options INTERFACE -fsanitize=address,undefined,integer)
        target_link_options(options INTERFACE -fsanitize=address,undefined,integer)
    endif ()
endif (CHOIR_ENABLE_SANITIZERS)

if (EXPERIMENTAL_CLANG_DIAGNOSTICS)
    target_compile_options(options INTERFACE -fdiagnostics-format=fancy)
endif()


if (MSVC)
    message(STATUS "MSVC version ${MSVC_VERSION}")
    target_compile_options(options INTERFACE /utf-8)
endif ()

if (WIN32)
    target_compile_definitions(options INTERFACE _CRT_SECURE_NO_WARNINGS)
endif ()


file(READ "${CMAKE_CURRENT_SOURCE_DIR}/lib/Version.h" ver)
if (NOT ${ver} MATCHES "CHOIR_VERSION  \"([0-9]+.[0-9]+.[0-9]+)(_[0-9]+)?\"")
    message(FATAL_ERROR "Choir version could not be parsed from lib/Version.h")
endif ()

set(CHOIR_VERSION ${CMAKE_MATCH_1})


file(GLOB CHOIR_LIBARY_SOURCES lib/*.c)
file(GLOB CHOIR_CLI_SOURCES src/*.c)

add_library(libchoir STATIC ${CHOIR_LIBARY_SOURCES})
target_include_directories(libchoir PUBLIC include)
target_link_libraries(libchoir PRIVATE options)
set_target_properties(libchoir PROPERTIES
    VERSION      ${CHOIR_VERSION}
    OUTPUT_NAME  choir
)

add_executable(choir ${CHOIR_LIBARY_SOURCES} ${CHOIR_CLI_SOURCES})
target_include_directories(choir PRIVATE include)
target_link_libraries(choir PRIVATE options)
set_target_properties(choir PROPERTIES
    VERSION      ${CHOIR_VERSION}
    OUTPUT_NAME  choir
)

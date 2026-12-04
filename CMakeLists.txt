cmake_minimum_required(VERSION 3.20)

# In-tree builds can clutter the workspace and be a headache to support properly; disallow.
if (CMAKE_CURRENT_SOURCE_DIR STREQUAL CMAKE_CURRENT_BINARY_DIR)
    message(FATAL_ERROR "In-tree build detected; please build in a separate directory")
endif ()


project (choir LANGUAGES C)


set(CHOIR_ENABLE_CLANGD_LSP          ON    CACHE BOOL   "Enable/Disable output of compile commands during generation")
set(CHOIR_SYMLINK_COMPILE_COMMANDS   OFF   CACHE BOOL   "Symlink the generated compile commands to the source root")
set(CHOIR_ENABLE_SANITIZERS          OFF   CACHE BOOL   "Build with as many sanitizers as able")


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


if (EXPERIMENTAL_CLANG_DIAGNOSTICS)
    add_compile_options(-fdiagnostics-format=fancy)
endif()

# Use C23 by default in case that matters anywhere, but we're going to override the standard to C2y.
# set(CMAKE_C_STANDARD 23)


# == Shared project compiler options


add_library(options INTERFACE)
target_compile_options(options INTERFACE -std=gnu2y -fdefer-ts)

if (CHOIR_ENABLE_SANITIZERS)
    target_compile_options(options INTERFACE -fsanitize=address,undefined,integer)
    target_link_options(options INTERFACE -fsanitize=address,undefined,integer)
endif (CHOIR_ENABLE_SANITIZERS)


if (MSVC)
    message(STATUS "MSVC version ${MSVC_VERSION}")
    target_compile_options(options INTERFACE /utf-8)
endif ()

if (WIN32)
    target_compile_definitions(options INTERFACE _CRT_SECURE_NO_WARNINGS)
endif ()


# == Choir subproject


# file(READ "${CMAKE_CURRENT_SOURCE_DIR}/choir/lib/Version.h" ver)
# if (NOT ${ver} MATCHES "CHOIR_VERSION  \"([0-9]+.[0-9]+.[0-9]+)(_[0-9]+)?\"")
#     message(FATAL_ERROR "Choir library version could not be parsed from choir/lib/Version.h")
# endif ()

# set(CHOIR_VERSION ${CMAKE_MATCH_1})


file(GLOB CHOIR_LIBRARY_SOURCES choir/lib/*.c)


# add_executable(choir choir/src/choir.c ${CHOIR_LIBRARY_SOURCES})

# set_target_properties(choir PROPERTIES
#     VERSION      ${CHOIR_VERSION}
#     OUTPUT_NAME  choir
# )

# target_include_directories(choir PRIVATE "choir/include")
# target_link_libraries(choir PRIVATE options)


# == Cinder subproject


file(READ "${CMAKE_CURRENT_SOURCE_DIR}/cinder/Version.h" ver)
if (NOT ${ver} MATCHES "CINDER_VERSION  \"([0-9]+.[0-9]+.[0-9]+)(_[0-9]+)?\"")
    message(FATAL_ERROR "Cinder library version could not be parsed from cinder/Version.h")
endif ()

set(CINDER_VERSION ${CMAKE_MATCH_1})


file(GLOB CINDER_SOURCES cinder/*.c)


add_executable(cinder ${CHOIR_LIBRARY_SOURCES} ${CINDER_SOURCES})

set_target_properties(cinder PROPERTIES
    VERSION      ${CINDER_VERSION}
    OUTPUT_NAME  cinder
)

target_include_directories(cinder PRIVATE "choir/include")
target_link_libraries(cinder PRIVATE options)


# == Done : )


message(STATUS "Output to: \"${CMAKE_BINARY_DIR}\"")

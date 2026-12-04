cmake_minimum_required(VERSION 3.20)

# In-tree builds can clutter the workspace and be a headache to support properly; disallow.
if (CMAKE_CURRENT_SOURCE_DIR STREQUAL CMAKE_CURRENT_BINARY_DIR)
    message(FATAL_ERROR "In-tree build detected; please build in a separate directory")
endif ()


project (cinder LANGUAGES C CXX)
set(CMAKE_C_STANDARD 23)
set(CMAKE_CXX_STANDARD 23)


set(CINDER_ENABLE_CLANGD_LSP          ON    CACHE BOOL   "Enable/Disable output of compile commands during generation")
set(CINDER_SYMLINK_COMPILE_COMMANDS   OFF   CACHE BOOL   "Symlink the generated compile commands to the source root")
set(CINDER_ENABLE_SANITIZERS          OFF   CACHE BOOL   "Build with as many sanitizers as able")
set(CINDER_LLVM_ROOT                  ""    CACHE STRING "Root directory containing LLVM binaries and CMake files")


set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")


# Clangd LSP support
if (CINDER_ENABLE_CLANGD_LSP)
    set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
    if (CINDER_SYMLINK_COMPILE_COMMANDS)
        execute_process(
                COMMAND ${CMAKE_COMMAND} -E create_symlink
                ${CMAKE_BINARY_DIR}/compile_commands.json
                ${CMAKE_SOURCE_DIR}/compile_commands.json
        )
    endif (CINDER_SYMLINK_COMPILE_COMMANDS)
endif (CINDER_ENABLE_CLANGD_LSP)


# == Get LLVM stuffs


#set(LLVM_CMAKE_DIR "${CINDER_LLVM_ROOT}/lib/cmake")
set(LLVM_BIN_DIR "${CINDER_LLVM_ROOT}/bin")
set(LLVM_DIR "${LLVM_CMAKE_DIR}/llvm")


# find_package(LLVM 23.1.6 REQUIRED CONFIG)

execute_process(COMMAND "${LLVM_BIN_DIR}/llvm-config" "--cflags"    OUTPUT_VARIABLE CINDER_LLVM_CONFIG_CFLAGS OUTPUT_STRIP_TRAILING_WHITESPACE)
execute_process(COMMAND "${LLVM_BIN_DIR}/llvm-config" "--cxxflags"  OUTPUT_VARIABLE CINDER_LLVM_CONFIG_CXXFLAGS OUTPUT_STRIP_TRAILING_WHITESPACE)
execute_process(COMMAND "${LLVM_BIN_DIR}/llvm-config" "--libnames"  OUTPUT_VARIABLE CINDER_LLVM_CONFIG_STATIC_LIBS OUTPUT_STRIP_TRAILING_WHITESPACE)

separate_arguments(CINDER_LLVM_CONFIG_CFLAGS)
list(REMOVE_ITEM CINDER_LLVM_CONFIG_CFLAGS "" "\n")

separate_arguments(CINDER_LLVM_CONFIG_CXXFLAGS)
list(REMOVE_ITEM CINDER_LLVM_CONFIG_CXXFLAGS "" "\n")

string(REPLACE ".lib" "" CINDER_LLVM_CONFIG_STATIC_LIBS "${CINDER_LLVM_CONFIG_STATIC_LIBS}")
separate_arguments(CINDER_LLVM_CONFIG_STATIC_LIBS)
list(REMOVE_ITEM CINDER_LLVM_CONFIG_STATIC_LIBS "" "\n")

if (WIN32)
    list(APPEND CINDER_LLVM_CONFIG_STATIC_LIBS psapi shell32 ole32 uuid advapi32 ws2_32 ntdll)
endif ()

# message("CINDER_LLVM_CONFIG_CFLAGS=${CINDER_LLVM_CONFIG_CFLAGS}")
# message("CINDER_LLVM_CONFIG_CXXFLAGS=${CINDER_LLVM_CONFIG_CXXFLAGS}")
# message("CINDER_LLVM_CONFIG_STATIC_LIBS=${CINDER_LLVM_CONFIG_STATIC_LIBS}")


# == Project compiler options


add_library(options INTERFACE)
target_compile_options(options INTERFACE -fdefer-ts ${CINDER_LLVM_CONFIG_CFLAGS})
# target_compile_options(options INTERFACE ${CINDER_LLVM_CONFIG_CXXFLAGS})
target_link_options(options INTERFACE "-L${CINDER_LLVM_ROOT}/lib")
target_link_libraries(options INTERFACE ${CINDER_LLVM_CONFIG_STATIC_LIBS})

if (CINDER_ENABLE_SANITIZERS)
    if (MSVC)
        target_compile_options(options INTERFACE /fsanitize=address)
        target_link_options(options INTERFACE /fsanitize=address)
    else ()
        target_compile_options(options INTERFACE -fsanitize=address,undefined,integer)
        target_link_options(options INTERFACE -fsanitize=address,undefined,integer)
    endif ()
endif (CINDER_ENABLE_SANITIZERS)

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


# == Cinder subproject


file(READ "${CMAKE_CURRENT_SOURCE_DIR}/src/Version.h" ver)
if (NOT ${ver} MATCHES "CINDER_VERSION  \"([0-9]+.[0-9]+.[0-9]+)(_[0-9]+)?\"")
    message(FATAL_ERROR "Cinder library version could not be parsed from src/Version.h")
endif ()

set(CINDER_VERSION ${CMAKE_MATCH_1})


file(GLOB CINDER_SOURCES src/*.c src/*.cc)
add_executable(cinder ${CINDER_SOURCES})

set_source_files_properties(
    src/LLVM-CExt.cc
    PROPERTIES
    COMPILE_OPTIONS ${CINDER_LLVM_CONFIG_CXXFLAGS}
)

set_target_properties(cinder PROPERTIES
    VERSION      ${CINDER_VERSION}
    OUTPUT_NAME  cinder
)

target_link_libraries(cinder PRIVATE options)

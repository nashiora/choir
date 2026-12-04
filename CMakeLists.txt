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


file(READ "${CMAKE_CURRENT_SOURCE_DIR}/choir/src/version.h" ver)
if (NOT ${ver} MATCHES "CHOIR_LIBRARY_VERSION  \"([0-9]+.[0-9]+.[0-9]+)(_[0-9]+)?\"")
    message(FATAL_ERROR "Choir library version could not be parsed from choir/src/version.h")
endif ()

set(CHOIR_LIBRARY_VERSION ${CMAKE_MATCH_1})

file(READ "${CMAKE_CURRENT_SOURCE_DIR}/choir/src/version.h" ver)
if (NOT ${ver} MATCHES "CHOIR_DRIVER_VERSION  \"([0-9]+.[0-9]+.[0-9]+)(_[0-9]+)?\"")
    message(FATAL_ERROR "Choir driver version could not be parsed from choir/src/version.h")
endif ()

set(CHOIR_DRIVER_VERSION ${CMAKE_MATCH_1})


set(CHOIR_MODULE_NAMES  COFF Core Driver ELF Source Support Target)


set(CHOIR_SHARED_LIBRARY_SOURCES)
set(CHOIR_SHARED_LIBRARY_PRIVATE_INCLUDE_DIRS)
set(CHOIR_STATIC_LIBRARIES)

macro (add_choir_static_library module_name)
    string(TOLOWER ${module_name} module_name_lower)
    file(GLOB  "CHOIR_MODULE_SOURCES_${module_name}"  choir/lib/${module_name}/*.c)

    list(APPEND CHOIR_SHARED_LIBRARY_SOURCES  ${CHOIR_MODULE_SOURCES_${module_name}})
    list(APPEND CHOIR_SHARED_LIBRARY_PRIVATE_INCLUDE_DIRS  choir/lib/${module_name})

    add_library(libchoir_${module_name_lower} STATIC ${CHOIR_MODULE_SOURCES_${module_name}})
    target_link_libraries(libchoir_${module_name_lower} PRIVATE options)
    list(APPEND CHOIR_STATIC_LIBRARIES libchoir_${module_name_lower})

    set_target_properties(libchoir_${module_name_lower} PROPERTIES
        VERSION        ${CHOIR_LIBRARY_VERSION}
        PUBLIC_HEADER  choir/include
        OUTPUT_NAME    "choir-${module_name_lower}"
    )

    target_include_directories(libchoir_${module_name_lower} PUBLIC   choir/include)
    target_include_directories(libchoir_${module_name_lower} PRIVATE  choir/lib/${module_name})
endmacro ()


foreach (module_name ${CHOIR_MODULE_NAMES})
    add_choir_static_library(${module_name})
endforeach ()


add_library(libchoir SHARED ${CHOIR_SHARED_LIBRARY_SOURCES})
target_link_libraries(libchoir PRIVATE options)

set_target_properties(libchoir PROPERTIES
    VERSION        ${CHOIR_LIBRARY_VERSION}
    PUBLIC_HEADER  choir/include
    OUTPUT_NAME    choir
)

target_include_directories(libchoir PUBLIC  choir/include)
target_include_directories(libchoir PRIVATE ${CHOIR_SHARED_LIBRARY_PRIVATE_INCLUDE_DIRS})

target_compile_definitions(libchoir PRIVATE CHOIR_DYNAMIC CHOIR_EXPORTS)


add_executable(choir choir/src/choir.c ${CHOIR_SHARED_LIBRARY_SOURCES})
target_link_libraries(choir PRIVATE options)

set_target_properties(choir PROPERTIES
    VERSION      ${CHOIR_DRIVER_VERSION}
    OUTPUT_NAME  choir
)

target_include_directories(choir PRIVATE
    "choir/include"
    "choir/src"
)


# == Cinder subproject


file(READ "${CMAKE_CURRENT_SOURCE_DIR}/cinder/src/version.h" ver)
if (NOT ${ver} MATCHES "CINDER_LIBRARY_VERSION  \"([0-9]+.[0-9]+.[0-9]+)(_[0-9]+)?\"")
    message(FATAL_ERROR "Cinder library version could not be parsed from cinder/src/version.h")
endif ()

set(CINDER_LIBRARY_VERSION ${CMAKE_MATCH_1})

file(READ "${CMAKE_CURRENT_SOURCE_DIR}/cinder/src/version.h" ver)
if (NOT ${ver} MATCHES "CINDER_DRIVER_VERSION  \"([0-9]+.[0-9]+.[0-9]+)(_[0-9]+)?\"")
    message(FATAL_ERROR "Cinder driver version could not be parsed from cinder/src/version.h")
endif ()

set(CINDER_DRIVER_VERSION ${CMAKE_MATCH_1})


set(CINDER_MODULE_NAMES  CodeGen Core Driver FrontEnd)


set(CINDER_SHARED_LIBRARY_SOURCES)
set(CINDER_SHARED_LIBRARY_PRIVATE_INCLUDE_DIRS)

macro (add_cinder_static_library module_name)
    string(TOLOWER ${module_name} module_name_lower)
    file(GLOB  CINDER_MODULE_SOURCES_${module_name}  cinder/lib/${module_name}/*.c)

    list(APPEND CINDER_SHARED_LIBRARY_SOURCES  ${CINDER_MODULE_SOURCES_${module_name}})
    list(APPEND CINDER_SHARED_LIBRARY_PRIVATE_INCLUDE_DIRS  cinder/lib/${module_name})

    add_library(libcinder_${module_name_lower} STATIC ${CINDER_MODULE_SOURCES_${module_name}})
    target_link_libraries(libcinder_${module_name_lower} PRIVATE options)

    set_target_properties(libcinder_${module_name_lower} PROPERTIES
        VERSION        ${CINDER_LIBRARY_VERSION}
        PUBLIC_HEADER  cinder/include
        OUTPUT_NAME    "cinder-${module_name_lower}"
    )

    target_include_directories(libcinder_${module_name_lower} PUBLIC   cinder/include)
    target_include_directories(libcinder_${module_name_lower} PRIVATE  choir/include cinder/lib/${module_name})
    target_link_libraries(libcinder_${module_name_lower} PRIVATE ${CHOIR_STATIC_LIBRARIES})
endmacro ()


foreach (module_name ${CINDER_MODULE_NAMES})
    add_cinder_static_library(${module_name})
endforeach ()


add_library(libcinder SHARED ${CINDER_SHARED_LIBRARY_SOURCES})
target_link_libraries(libcinder PRIVATE options)

set_target_properties(libcinder PROPERTIES
    VERSION        ${CINDER_LIBRARY_VERSION}
    PUBLIC_HEADER  cinder/include
    OUTPUT_NAME    cinder
)

target_include_directories(libcinder PUBLIC  cinder/include)
target_include_directories(libcinder PRIVATE choir/include ${CINDER_SHARED_LIBRARY_PRIVATE_INCLUDE_DIRS})

target_compile_definitions(libcinder PRIVATE CINDER_DYNAMIC CINDER_EXPORTS)

target_link_libraries(libcinder PRIVATE libchoir)


# message ("Configuring libCinder ${CINDER_LIBRARY_VERSION} for ${CMAKE_SYSTEM_NAME}")


add_executable(cinder cinder/src/cinder.c ${CINDER_SHARED_LIBRARY_SOURCES})
target_link_libraries(cinder PRIVATE options)

set_target_properties(cinder PROPERTIES
    VERSION      ${CINDER_DRIVER_VERSION}
    OUTPUT_NAME  cinder
)

target_include_directories(cinder PRIVATE
    "choir/include"
    "cinder/include"
    "cinder/src"
)

target_link_libraries(cinder PRIVATE ${CHOIR_STATIC_LIBRARIES})


# == Done : )


message(STATUS "Output to: \"${CMAKE_BINARY_DIR}\"")

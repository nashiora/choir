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

# Shared compiler options
add_compile_options(-std=gnu2y -fdefer-ts)

if (CHOIR_ENABLE_SANITIZERS)
    add_compile_options(-fsanitize=address,undefined,integer)
    add_link_options(-fsanitize=address,undefined,integer)
endif (CHOIR_ENABLE_SANITIZERS)


if (MSVC)
    message(STATUS "MSVC version ${MSVC_VERSION}")
    add_compile_options(/utf-8)
endif ()

if (WIN32)
    add_compile_definitions(_CRT_SECURE_NO_WARNINGS)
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
    file(GLOB  "CHOIR_MODULE_SOURCES_${module_name}"  choir/lib/${module_name}/*.c)

    list(APPEND CHOIR_SHARED_LIBRARY_SOURCES  ${CHOIR_MODULE_SOURCES_${module_name}})
    list(APPEND CHOIR_SHARED_LIBRARY_PRIVATE_INCLUDE_DIRS  choir/lib/${module_name})

    add_library(Choir${module_name} STATIC
        ${CHOIR_MODULE_SOURCES_${module_name}}
    )
    list(APPEND CHOIR_STATIC_LIBRARIES Choir${module_name})

    set_target_properties(Choir${module_name} PROPERTIES
        VERSION        ${CHOIR_LIBRARY_VERSION}
        PUBLIC_HEADER  choir/include
        OUTPUT_NAME    Choir${module_name}
    )

    target_include_directories(Choir${module_name} PUBLIC   choir/include)
    target_include_directories(Choir${module_name} PRIVATE  choir/lib/${module_name})
endmacro ()


foreach (module_name ${CHOIR_MODULE_NAMES})
    add_choir_static_library(${module_name})
endforeach ()


add_library(Choir SHARED ${CHOIR_SHARED_LIBRARY_SOURCES})

set_target_properties(Choir PROPERTIES
    VERSION        ${CHOIR_LIBRARY_VERSION}
    PUBLIC_HEADER  choir/include
    OUTPUT_NAME    Choir
)

target_include_directories(Choir PUBLIC  choir/include)
target_include_directories(Choir PRIVATE ${CHOIR_SHARED_LIBRARY_PRIVATE_INCLUDE_DIRS})

target_compile_definitions(Choir PRIVATE CHOIR_DYNAMIC CHOIR_EXPORTS)


add_executable(choir-driver
    choir/src/choir.c
    ${CHOIR_SHARED_LIBRARY_SOURCES}
)

set_target_properties(choir-driver PROPERTIES
    VERSION      ${CHOIR_DRIVER_VERSION}
    OUTPUT_NAME  choir
)

target_include_directories(choir-driver PRIVATE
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


set(CINDER_MODULE_NAMES  AST CodeGen Core Driver FrontEnd)


set(CINDER_SHARED_LIBRARY_SOURCES)
set(CINDER_SHARED_LIBRARY_PRIVATE_INCLUDE_DIRS)

macro (add_cinder_static_library module_name)
    file(GLOB  CINDER_MODULE_SOURCES_${module_name}  cinder/lib/${module_name}/*.c)


    list(APPEND CINDER_SHARED_LIBRARY_SOURCES  ${CINDER_MODULE_SOURCES_${module_name}})
    list(APPEND CINDER_SHARED_LIBRARY_PRIVATE_INCLUDE_DIRS  cinder/lib/${module_name})

    add_library(Cinder${module_name} STATIC
        ${CINDER_MODULE_SOURCES_${module_name}}
    )

    set_target_properties(Cinder${module_name} PROPERTIES
        VERSION        ${CINDER_LIBRARY_VERSION}
        PUBLIC_HEADER  cinder/include
        OUTPUT_NAME    Cinder${module_name}
    )

    target_include_directories(Cinder${module_name} PUBLIC   cinder/include)
    target_include_directories(Cinder${module_name} PRIVATE  choir/include cinder/lib/${module_name})
    target_link_libraries(Cinder${module_name} PRIVATE ${CHOIR_STATIC_LIBRARIES})
endmacro ()


foreach (module_name ${CINDER_MODULE_NAMES})
    add_cinder_static_library(${module_name})
endforeach ()


add_library(Cinder SHARED ${CINDER_SHARED_LIBRARY_SOURCES})

set_target_properties(Cinder PROPERTIES
    VERSION        ${CINDER_LIBRARY_VERSION}
    PUBLIC_HEADER  cinder/include
    OUTPUT_NAME    Cinder
)

target_include_directories(Cinder PUBLIC  cinder/include)
target_include_directories(Cinder PRIVATE choir/include ${CINDER_SHARED_LIBRARY_PRIVATE_INCLUDE_DIRS})

target_compile_definitions(Cinder PRIVATE CINDER_DYNAMIC CINDER_EXPORTS)

target_link_libraries(Cinder PRIVATE Choir)


# message ("Configuring libCinder ${CINDER_LIBRARY_VERSION} for ${CMAKE_SYSTEM_NAME}")

add_executable(cinder-cc
    cinder/src/cinder-cc.c
    ${CINDER_SHARED_LIBRARY_SOURCES}
)

set_target_properties(cinder-cc PROPERTIES
    VERSION      ${CINDER_DRIVER_VERSION}
    OUTPUT_NAME  cinder-cc
)

target_include_directories(cinder-cc PRIVATE
    "choir/include"
    "cinder/include"
    "cinder/src"
)

target_link_libraries(cinder-cc PRIVATE ${CHOIR_STATIC_LIBRARIES})


add_executable(cinder-cndc
    cinder/src/cinder-cndc.c
    ${CINDER_SHARED_LIBRARY_SOURCES}
)

set_target_properties(cinder-cndc PROPERTIES
    VERSION      ${CINDER_DRIVER_VERSION}
    OUTPUT_NAME  cinder-cndc
)

target_include_directories(cinder-cndc PRIVATE
    "choir/include"
    "cinder/include"
    "cinder/src"
)

target_link_libraries(cinder-cndc PRIVATE ${CHOIR_STATIC_LIBRARIES})


add_executable(cinder-driver
    cinder/src/cinder.c
    ${CINDER_SHARED_LIBRARY_SOURCES}
)

set_target_properties(cinder-driver PROPERTIES
    VERSION      ${CINDER_DRIVER_VERSION}
    OUTPUT_NAME  cinder
)

target_include_directories(cinder-driver PRIVATE
    "choir/include"
    "cinder/include"
    "cinder/src"
)

target_link_libraries(cinder-driver PRIVATE ${CHOIR_STATIC_LIBRARIES})


# == Done : )


message(STATUS "Output to: \"${CMAKE_BINARY_DIR}\"")

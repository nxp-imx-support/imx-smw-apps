cmake_minimum_required(VERSION 3.16)

# Project definition with consistent naming
project(imx-smw-app 
    VERSION 1.0.0
    DESCRIPTION "NXP i.MX Security Middleware Reference Application"
    LANGUAGES C
)

# Set C standard
set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

# Build type default
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release)
endif()

if(CMAKE_INSTALL_PREFIX_INITIALIZED_TO_DEFAULT)
    set(CMAKE_INSTALL_PREFIX "/usr" CACHE PATH "Install prefix" FORCE)
endif()

# Cross-compilation support
if(CROSS_COMPILE)
    message(STATUS "Cross-compiling with toolchain prefix: ${CROSS_COMPILE}")
    set(CMAKE_C_COMPILER "${CROSS_COMPILE}gcc")
    set(CMAKE_AR "${CROSS_COMPILE}ar")
    set(CMAKE_STRIP "${CROSS_COMPILE}strip")
    set(CMAKE_RANLIB "${CROSS_COMPILE}ranlib")
endif()

# Compiler flags for different build types
set(CMAKE_C_FLAGS_DEBUG "-g -O0 -Wall -Wextra -Wpedantic -DDEBUG")
set(CMAKE_C_FLAGS_RELEASE "-O2 -Wall -Wextra -DNDEBUG")
set(CMAKE_C_FLAGS_RELWITHDEBINFO "-O2 -g -Wall -Wextra -DNDEBUG")
set(CMAKE_C_FLAGS_MINSIZEREL "-Os -Wall -DNDEBUG")

# Global include directories
include_directories(
    ${CMAKE_SOURCE_DIR}/inc
)

# Add sysroot include if cross-compiling
if(CMAKE_SYSROOT)
    include_directories(${CMAKE_SYSROOT}/usr/include)
    message(STATUS "Using sysroot: ${CMAKE_SYSROOT}")
elseif(DEFINED ENV{SDKTARGETSYSROOT})
    include_directories($ENV{SDKTARGETSYSROOT}/usr/include)
    message(STATUS "Using SDK sysroot: $ENV{SDKTARGETSYSROOT}")
endif()

find_package(NXP_SMW CONFIG REQUIRED)
if(NXP_SMW_FOUND)
    set(SMW_FOUND TRUE)
    message(STATUS "Found SMW via CONFIG mode")
endif()

# Error if SMW not found
if(NOT SMW_FOUND)
    message(FATAL_ERROR 
        "SMW library not found!\n"
        "Please ensure SMW is installed:\n"
        "  - NXP_SMW_DIR to SMW installation directory\n"
    )
endif()

# Add subdirectories
add_subdirectory(src)

# Print configuration summary
message(STATUS "")
message(STATUS "=== ${PROJECT_NAME} Configuration ===")
message(STATUS "Version: ${PROJECT_VERSION}")
message(STATUS "Build type: ${CMAKE_BUILD_TYPE}")
message(STATUS "C Compiler: ${CMAKE_C_COMPILER}")
message(STATUS "C Standard: C${CMAKE_C_STANDARD}")
message(STATUS "Install prefix: ${CMAKE_INSTALL_PREFIX}")
if(CROSS_COMPILE)
    message(STATUS "Cross compile prefix: ${CROSS_COMPILE}")
endif()
if(CMAKE_SYSROOT)
    message(STATUS "Sysroot: ${CMAKE_SYSROOT}")
endif()
if(SMW_FOUND)
    message(STATUS "Package SMW found: ${NXP_SMW_DIR}")
endif()
if(SMW_INCLUDE_DIRS)
    message(STATUS "SMW includes: ${SMW_INCLUDE_DIRS}")
endif()
if(SMW_LIBRARIES)
    message(STATUS "SMW libraries: ${SMW_LIBRARIES}")
endif()
message(STATUS "=====================================")
message(STATUS "")

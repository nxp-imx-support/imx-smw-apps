cmake_minimum_required(VERSION 3.13)
project(smw_test VERSION 0.1 LANGUAGES C CXX)

set(CMAKE_INSTALL_PREFIX /usr)

include_directories(${CMAKE_SOURCE_DIR}/inc
                    ${CMAKE_SYSROOT}/usr/include)

add_subdirectory(src)

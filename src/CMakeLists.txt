# Source files for the application
set(APP_SOURCES
    main.c
    dev_mgmt.c
    key_mgmt.c
    cli_opts.c
    file_ops.c
)

# Header files (for IDE support and dependency tracking)
set(APP_HEADERS
    ${CMAKE_SOURCE_DIR}/inc/dev_mgmt.h
    ${CMAKE_SOURCE_DIR}/inc/key_mgmt.h
    ${CMAKE_SOURCE_DIR}/inc/cli_opts.h
    ${CMAKE_SOURCE_DIR}/inc/file_ops.h
    ${CMAKE_SOURCE_DIR}/inc/common.h
)

# Verify all source files exist
foreach(src_file ${APP_SOURCES})
    if(NOT EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/${src_file}")
        message(FATAL_ERROR "Required source file not found: ${src_file}")
    endif()
endforeach()

# Create the executable
add_executable(${PROJECT_NAME} ${APP_SOURCES} ${APP_HEADERS})

set(INCLUDE_DIR ${CMAKE_SOURCE_DIR}/inc)

target_sources(${PROJECT_NAME} PRIVATE
               main.c
               dev_mgmt.c
               key_mgmt.c
               cli_opts.c
               file_ops.c)

# Include directories (modern target-based approach)
target_include_directories(${PROJECT_NAME} PRIVATE
    ${CMAKE_SOURCE_DIR}/inc
    ${SMW_INCLUDE_DIRS}
)

# Compiler options
target_compile_options(${PROJECT_NAME} PRIVATE
    -Wall
    -Wextra
    -Werror=implicit-function-declaration
    -Werror=incompatible-pointer-types
    -Wno-unused-parameter
    -Wformat=2
    -Wformat-security
    $<$<CONFIG:Debug>:-fsanitize=address>
    $<$<CONFIG:Debug>:-fno-omit-frame-pointer>
)

# Link libraries
target_link_libraries(${PROJECT_NAME} PRIVATE
                      NXP_SMW::smw)

# Install rules with proper component separation
install(TARGETS ${PROJECT_NAME}
    RUNTIME DESTINATION bin
    COMPONENT Runtime
)

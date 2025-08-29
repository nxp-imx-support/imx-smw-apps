find_package(NXP_SMW CONFIG REQUIRED)

add_executable(${PROJECT_NAME} "")

set(INCLUDE_DIR ${CMAKE_SOURCE_DIR}/inc)

target_sources(${PROJECT_NAME} PRIVATE
               main.c
               dev_mgmt.c
               key_mgr.c)

target_include_directories(${PROJECT_NAME} PRIVATE
                           ${INCLUDE_DIR})

target_link_libraries(${PROJECT_NAME} PRIVATE
                      NXP_SMW::smw)

install(TARGETS ${PROJECT_NAME} RUNTIME)

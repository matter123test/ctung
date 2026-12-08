project(mtb_test)

file(GLOB "C_SOURCES" *.c)

add_executable(${PROJECT_NAME})
target_sources(${PROJECT_NAME} PRIVATE ${C_SOURCES})
target_link_libraries(${PROJECT_NAME} PRIVATE mtb)

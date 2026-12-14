project("tung_sandbox")

file(GLOB_RECURSE "C_SOURCES" src/*.c src/*.h)

add_executable(${PROJECT_NAME})
target_sources(${PROJECT_NAME} PRIVATE ${C_SOURCES})
target_link_libraries(${PROJECT_NAME} PRIVATE tung)

add_subdirectory(examples)

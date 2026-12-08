project(mtb)

file(GLOB_RECURSE "C_SOURCES" src/*.c src/*.h include/*.h)

add_library(${PROJECT_NAME})
target_sources(${PROJECT_NAME} PRIVATE ${C_SOURCES})
target_include_directories(${PROJECT_NAME}
  PUBLIC include
)

add_subdirectory(test)

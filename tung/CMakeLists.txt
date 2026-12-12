project(tung)

file(GLOB_RECURSE "C_SOURCES" src/*.c src/*.h include/*.h)

set(GLFW_DIR "${CMAKE_CURRENT_SOURCE_DIR}/external/glfw")
set(GLFW_LIB "${GLFW_DIR}/lib/glfw3.lib")

if (CMAKE_BUILD_TYPE STREQUAL "Debug")
  set(GLAD_DIR "${CMAKE_CURRENT_SOURCE_DIR}/external/glad/debug")
else()
  set(GLAD_DIR "${CMAKE_CURRENT_SOURCE_DIR}/external/glad/release")
endif()

message("GLFW_DIR: ${GLFW_DIR}")
message("GLFW_LIB: ${GLFW_LIB}")
message("GLAD_DIR: ${GLAD_DIR}")

add_library(${PROJECT_NAME})

target_sources(${PROJECT_NAME} PRIVATE
  ${C_SOURCES}
  "${GLAD_DIR}/src/glad.c"
)

target_include_directories(${PROJECT_NAME}
  PUBLIC include "${GLAD_DIR}/include"
  PRIVATE src "${GLFW_DIR}/include"
)

target_link_directories(
  ${PROJECT_NAME} PRIVATE GLFW_LIB
)

target_link_libraries(${PROJECT_NAME} PRIVATE ${GLFW_LIB} PUBLIC mtb)

target_compile_definitions(${PROJECT_NAME} PRIVATE GLFW_INCLUDE_NONE)

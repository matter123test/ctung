set(TUNG_SANDBOX_EXAMPLES
  "window"
)

foreach(name IN LISTS TUNG_SANDBOX_EXAMPLES)
  add_executable(${name} ${name}.c)
  target_link_libraries(${name} PRIVATE tung)
endforeach()

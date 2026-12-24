# Each cases/NAME.cj is compiled to CHIR and translated, and the output is
# compared with cases/NAME.expected.
find_program(CJC cjc REQUIRED)

file(GLOB cases CONFIGURE_DEPENDS cases/*.cj)
foreach(source IN LISTS cases)
  cmake_path(GET source STEM name)
  add_test(NAME ${name}
    COMMAND ${CMAKE_CURRENT_SOURCE_DIR}/run-case
      ${CJC} $<TARGET_FILE:cjr-translator> ${source}
      ${CMAKE_CURRENT_BINARY_DIR}/${name})
endforeach()

# Build, then run all tests.
add_custom_target(check
  COMMAND ${CMAKE_CTEST_COMMAND} --test-dir ${CMAKE_BINARY_DIR} --output-on-failure
  DEPENDS cjr-translator
  USES_TERMINAL)

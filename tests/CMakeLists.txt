# Unit tests: every unit/*.cpp file is built into one doctest executable.
# Hidden files are skipped: Emacs lock files (.#NAME) are dangling symlinks that match the glob.
file(GLOB unit_sources CONFIGURE_DEPENDS unit/*.cpp)
list(FILTER unit_sources EXCLUDE REGEX "/\\.[^/]*$")
add_executable(unit-tests ${unit_sources})
target_include_directories(unit-tests SYSTEM PRIVATE
  ${PROJECT_SOURCE_DIR}/third_party/doctest)
add_test(NAME unit COMMAND unit-tests)

# Expected-output tests: each cases/NAME.cj is compiled to CHIR and translated, and the output is
# compared with cases/NAME.expected.
find_program(CJC cjc REQUIRED)

file(GLOB cases CONFIGURE_DEPENDS cases/*.cj)
list(FILTER cases EXCLUDE REGEX "/\\.[^/]*$")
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
  DEPENDS cjr-translator unit-tests
  USES_TERMINAL)

cmake_minimum_required(VERSION 3.20)
project(cjr-translator CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(CANGJIE /workspace/cangjie_compiler CACHE PATH "Built cangjie_compiler tree")

add_library(cangjie SHARED IMPORTED)
set_target_properties(cangjie PROPERTIES
  IMPORTED_LOCATION ${CANGJIE}/output/tools/lib/libcangjie-lsp.so
  INTERFACE_INCLUDE_DIRECTORIES
    "${CANGJIE}/include;${CANGJIE}/build/build/include;${CANGJIE}/build/build/schema"
  INTERFACE_COMPILE_DEFINITIONS
    "CANGJIE_CODEGEN_CJNATIVE_BACKEND;CANGJIE_CHIR_WFC_OFF;NDEBUG;RELEASE")

add_executable(cjr-translator src/main.cpp)
target_link_libraries(cjr-translator PRIVATE cangjie)

include(CTest)
if(BUILD_TESTING)
  add_subdirectory(tests)
endif()

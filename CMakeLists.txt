cmake_minimum_required(VERSION 3.20)

project(wasm_sanitizer_build LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(wasm_app
  src/main.cpp
  src/failures.cpp
)

target_include_directories(wasm_app PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})

target_compile_options(wasm_app PRIVATE
  $<$<CXX_COMPILER_ID:Clang,AppleClang>:-Wall -Wextra -Wpedantic>
  $<$<CXX_COMPILER_ID:Clang,AppleClang>:-Wthread-safety>
  $<$<CXX_COMPILER_ID:GNU>:-Wall -Wextra -Wpedantic>
)

if(EMSCRIPTEN)
  target_link_options(wasm_app PRIVATE
    "-sALLOW_MEMORY_GROWTH=1"
    "-sMODULARIZE=1"
    "-sEXPORT_NAME=WasmAppModule"
  )
endif()

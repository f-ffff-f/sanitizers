cmake_minimum_required(VERSION 3.20)

project(wasm_sanitizer_build LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(EMSCRIPTEN)
  add_executable(wasm_app
    src/export_functions.cpp
    src/sanitizer_failures.cpp
  )

  target_link_options(wasm_app PRIVATE
    "-sALLOW_MEMORY_GROWTH=1"
    "-sMODULARIZE=1"
    "-sEXPORT_NAME=WasmBrowserErrorsModule"
    "-sPTHREAD_POOL_SIZE=2"
    "-sEXPORTED_RUNTIME_METHODS=[\"ccall\"]"
    "-sEXPORTED_FUNCTIONS=[\"_trigger_address_error\",\"_trigger_use_after_free_error\",\"_trigger_undefined_error\",\"_trigger_split_thread_error\",\"_trigger_runtime_crash\"]"
  )
else()
  add_executable(native_sanitizer_runner
    src/main.cpp
    src/sanitizer_failures.cpp
  )
endif()

foreach(target_name IN ITEMS wasm_app native_sanitizer_runner)
  if(TARGET ${target_name})
    target_include_directories(${target_name} PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src)

    target_compile_options(${target_name} PRIVATE
      $<$<CXX_COMPILER_ID:Clang,AppleClang>:-Wall -Wextra -Wpedantic>
      $<$<CXX_COMPILER_ID:Clang,AppleClang>:-Wthread-safety>
      $<$<CXX_COMPILER_ID:GNU>:-Wall -Wextra -Wpedantic>
    )
  endif()
endforeach()

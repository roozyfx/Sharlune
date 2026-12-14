# MSVC build fail with linking error, since sharlune_raytracer_lib is compiled with ASan. 
# But benchmark is built without and MSVC build breaks 
# (error LNK2038: mismatch detected for 'annotate_string' / annotate_vector / annotate_optional
# : value '1' doesn't match value '0' in scene_hit_benchmark.cpp.obj)
if(MSVC)
  add_compile_options($<$<CONFIG:Debug>:/fsanitize=address>)
endif()

find_package(benchmark 1.8 CONFIG QUIET)

if(NOT benchmark_FOUND)
  message(STATUS "Google Benchmark not found on the system; fetching v1.9.1")
  include(FetchContent)
  FetchContent_Declare(
    googlebenchmark
    URL https://github.com/google/benchmark/archive/refs/tags/v1.9.1.tar.gz
    DOWNLOAD_EXTRACT_TIMESTAMP TRUE
  )
  # Build only the library
  set(BENCHMARK_ENABLE_GTEST_TESTS OFF CACHE BOOL "" FORCE)
  set(BENCHMARK_ENABLE_TESTING OFF CACHE BOOL "" FORCE)
  set(BENCHMARK_ENABLE_INSTALL OFF CACHE BOOL "" FORCE)
  set(BENCHMARK_ENABLE_WERROR OFF CACHE BOOL "" FORCE)
  FetchContent_MakeAvailable(googlebenchmark)
endif()

if(NOT CMAKE_BUILD_TYPE STREQUAL "Release")
  message(WARNING "Debug builds use -O0 and sanitizers, use a Release preset for meaningful comparisons.")
endif()

function(add_benchmark name)
  add_executable(${name} ${name}.cpp)
  target_link_libraries(${name} PRIVATE sharlune_raytracer_lib benchmark::benchmark_main)

  if(CMAKE_SYSTEM_NAME MATCHES Linux OR CMAKE_SYSTEM_NAME MATCHES Darwin)
    target_compile_options(${name} PRIVATE
      $<$<CONFIG:Debug>:-g;-O0;-fno-omit-frame-pointer>
      $<$<CONFIG:Release>:-O3;-march=native>
    )
  elseif(CMAKE_SYSTEM_NAME MATCHES Windows)
    target_compile_options(${name} PRIVATE $<$<CONFIG:Release>:/O2>)
  endif()
endfunction()

add_benchmark(scene_hit_benchmark)

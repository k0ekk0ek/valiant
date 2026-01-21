cmake_minimum_required(VERSION 3.10)
project(valiant LANGUAGES C VERSION 0.1.0)

set(CMAKE_C_STANDARD 99)
set(CMAKE_MODULE_PATH ${CMAKE_SOURCE_DIR}/cmake/Modules)

if(CMAKE_VERSION VERSION_LESS 3.24)
  # COMPILE_WARNING_AS_ERROR property was added in version 3.24. Mimic the
  # option in prior versions.
  option(CMAKE_COMPILE_WARNING_AS_ERROR "Treat compiler warnings as errors." OFF)
  if(CMAKE_COMPILE_WARNING_AS_ERROR)
    if(CMAKE_C_COMPILER_ID MATCHES "GNU" OR CMAKE_C_COMPILER_ID MATCHES "Clang")
      add_compile_options(-Werror)
    elseif(CMAKE_C_COMPILER_ID STREQUAL "MSVC")
      add_compile_options(/WX)
    endif()
  endif()
endif()

if(CMAKE_C_COMPILER_ID MATCHES "GNU")
  add_compile_options(
    -Wall -Wextra -Wconversion -Wunused -Winfinite-recursion
    -Wmissing-prototypes -Wstrict-prototypes -Wshadow -Wformat=2
    -Wcast-align=strict -Wmissing-declarations -Wstrict-overflow=5)
  if(CMAKE_GENERATOR STREQUAL "Ninja")
    add_compile_options(-fdiagnostics-color=always)
  endif()
elseif(CMAKE_C_COMPILER_ID MATCHES "Clang")
  add_compile_options(
    -Wall -Wextra -Wconversion -Wunused -Winfinite-recursion -Wassign-enum
    -Wcomma -Wdocumentation -Wmissing-prototypes -Wstrict-prototypes
    -Wconditional-uninitialized -Wshadow -Wformat=2 -Wcast-align=strict
    -Wmissing-declarations -Wstrict-overflow=5)
  if(CMAKE_GENERATOR STREQUAL "Ninja")
    add_compile_options(-Xclang -fcolor-diagnostics)
  endif()
elseif(CMAKE_C_COMPILER_ID STREQUAL "MSVC")
  add_compile_options(/W3)
endif()

option(BUILD_TESTING "Build the testing tree." OFF)

option(WESTMERE "Build Westmere (SSE4.2) kernel for x86_64" ON)
option(HASWELL "Build Haswell (AVX2) kernel for x86_64" ON)

if(CMAKE_VERSION VERSION_LESS 3.20)
  include(TestBigEndian)
  test_big_endian(BIG_ENDIAN)
  if(BIG_ENDIAN)
    set(CMAKE_C_BYTE_ORDER "BIG_ENDIAN")
  else()
    set(CMAKE_C_BYTE_ORDER "LITTLE_ENDIAN")
  endif()
endif()

include(CTest)
include(CheckIncludeFile)
include(CheckCCompilerFlag)
include(CheckCSourceCompiles)
include(CheckSymbolExists)

add_library(valiant-objects OBJECT src/generic/kernel.c src/generic/attributes.c)

target_include_directories(
  valiant-objects PUBLIC $<BUILD_INTERFACE:${CMAKE_SOURCE_DIR}/include>
                         $<BUILD_INTERFACE:${CMAKE_SOURCE_DIR}/src>
                         $<BUILD_INTERFACE:${CMAKE_BINARY_DIR}>)


check_include_file(endian.h HAVE_ENDIAN_H)

# Multiple instruction sets may be supported by a specific architecture.
# e.g. x86_64 may (or may not) support any of SSE42, AVX2 and AVX-512. The
# best instruction set is automatically selected at runtime, but the compiler
# may or may not support generating code for an instruction set

string(TOLOWER "${CMAKE_SYSTEM_PROCESSOR}" architecture)

if(architecture STREQUAL "x86_64" OR architecture STREQUAL "amd64")
  check_include_file("immintrin.h" HAVE_IMMINTRIN_H)
  check_c_compiler_flag("-march=westmere" HAVE_MARCH_WESTMERE)
  check_c_compiler_flag("-march=haswell" HAVE_MARCH_HASWELL)

  if(HAVE_IMMINTRIN_H AND HAVE_MARCH_WESTMERE)
    set(CMAKE_REQUIRED_FLAGS "-march=westmere")
    file(READ cmake/westmere.test.c westmere_test)
    check_c_source_compiles("${westmere_test}" HAVE_WESTMERE)
    unset(CMAKE_REQUIRED_FLAGS)
    if (HAVE_WESTMERE)
      set_source_files_properties(
        src/haswell/request.c PROPERTIES COMPILE_FLAGS "-march=westmere")
      target_sources(valiant-objects PRIVATE src/haswell/request.c)
    endif()
  endif()

  if(HAVE_IMMINTRIN_H AND HAVE_MARCH_HASWELL)
    set(CMAKE_REQUIRED_FLAGS "-march=haswell")
    file(READ cmake/haswell.test.c haswell_test)
    check_c_source_compiles("${haswell_test}" HAVE_HASWELL)
    unset(CMAKE_REQUIRED_FLAGS)
    if (HAVE_HASWELL)
      set_source_files_properties(
        src/haswell/request.c PROPERTIES COMPILE_FLAGS "-march=haswell")
      target_sources(valiant-objects PRIVATE src/haswell/request.c)
    endif()
  endif()
endif()

configure_file(include/valiant/config.h.in config.h)

add_subdirectory(tools)
if(BUILD_TESTING)
  add_subdirectory(tests)
endif()

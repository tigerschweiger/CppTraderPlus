cmake_minimum_required(VERSION 3.20)

# Global properties
set_property(GLOBAL PROPERTY USE_FOLDERS ON)

# Project name
project(cpptraderjunior)

# CMake module path, searching for .cmake files
set(CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/cmake")

# Compiler features
#include(SetCompilerFeatures)
#include(SetCompilerWarnings)
#include(SetPlatformFeatures)
#include(SystemInformation)

add_subdirectory("github_libraries")

# Link libraries
list(APPEND LINKLIBS cppcommon)

#System directories, searching for .h files
include_directories(SYSTEM "${CMAKE_CURRENT_SOURCE_DIR}/github_libraries")

# Library
file(GLOB_RECURSE LIB_HEADER_FILES "include/*.h" "src/*.h")
file(GLOB_RECURSE LIB_INLINE_FILES "include/*.inl" "src/*.inl")
file(GLOB_RECURSE LIB_SOURCE_FILES "include/*.cpp" "src/*.cpp")
add_library(cpptraderjunior ${LIB_HEADER_FILES} ${LIB_INLINE_FILES} ${LIB_SOURCE_FILES})
set_target_properties(cpptraderjunior PROPERTIES COMPILE_FLAGS "${PEDANTIC_COMPILE_FLAGS}" FOLDER "libraries")
target_include_directories(cpptraderjunior PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/include")
target_link_libraries(cpptraderjunior ${LINKLIBS})
list(APPEND INSTALL_TARGETS cpptraderjunior)
list(APPEND LINKLIBS cpptraderjunior)

# Benchmarks
file(GLOB BENCHMARK_HEADER_FILES "tests/*.h")
file(GLOB BENCHMARK_INLINE_FILES "tests/*.inl")
file(GLOB BENCHMARK_SOURCE_FILES RELATIVE "${CMAKE_CURRENT_SOURCE_DIR}/tests" "tests/*.cpp")
foreach(BENCHMARK_SOURCE_FILE ${BENCHMARK_SOURCE_FILES})
  string(REGEX REPLACE "(.*)\\.cpp" "\\1" BENCHMARK_NAME ${BENCHMARK_SOURCE_FILE})
  set(BENCHMARK_TARGET "cpptrader-tests-${BENCHMARK_NAME}")
  add_executable(${BENCHMARK_TARGET} ${BENCHMARK_HEADER_FILES} ${BENCHMARK_INLINE_FILES} "tests/${BENCHMARK_SOURCE_FILE}")
  set_target_properties(${BENCHMARK_TARGET} PROPERTIES COMPILE_FLAGS "${PEDANTIC_COMPILE_FLAGS}" FOLDER "tests")
  target_link_libraries(${BENCHMARK_TARGET} ${LINKLIBS} cppbenchmark)
  list(APPEND INSTALL_TARGETS ${BENCHMARK_TARGET})
  list(APPEND INSTALL_TARGETS_PDB ${BENCHMARK_TARGET})
endforeach()

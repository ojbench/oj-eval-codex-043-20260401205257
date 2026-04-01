cmake_minimum_required(VERSION 3.10)
project(problem_043 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Optimize for OJ
if (NOT CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE Release)
endif()

add_executable(code main.cpp)

target_compile_options(code PRIVATE -O2 -pipe -static -s)
# Some environments may not support static fully; fallback handled by linker.
# If static fails on OJ, the build may still succeed with partial static.

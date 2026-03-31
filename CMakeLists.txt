cmake_minimum_required(VERSION 3.10)
project(problem_033 LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(code main.cpp)

option(BUILD_PUBLIC_TESTS "Build public tests" ON)
if(BUILD_PUBLIC_TESTS)
  add_executable(pub1 /workspace/data/033/2100-public/1.cpp)
  # Ensure our header overrides the placeholder in public folder
  target_include_directories(pub1 PRIVATE ${CMAKE_SOURCE_DIR} /workspace/data/033/2100-public)
  add_executable(pub2 /workspace/data/033/2100-public/2.cpp)
  target_include_directories(pub2 PRIVATE ${CMAKE_SOURCE_DIR} /workspace/data/033/2100-public)
  add_executable(pub3 /workspace/data/033/2100-public/3.cpp)
  target_include_directories(pub3 PRIVATE ${CMAKE_SOURCE_DIR} /workspace/data/033/2100-public)
endif()

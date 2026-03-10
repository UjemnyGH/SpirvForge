cmake_minimum_required(VERSION 3.30)
project(SpirvForge VERSION 1.0)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED True)
set(CMAKE_EXPORT_COMPILE_COMMANDS True)

# Use MSYS2
set(CMAKE_MAKE_PROGRAM Ninja)
set(CMAKE_CXX_COMPILER CACHE FORCE g++)
set(CMAKE_C_COMPILER CACHE FORCE gcc)

set(CMAKE_BUILD_TYPE Release)

file(GLOB_RECURSE SPIRV_FORGE_SOURCE
  ${PROJECT_SOURCE_DIR}/src/*.cpp
)

add_library(${PROJECT_NAME} STATIC ${SPIRV_FORGE_SOURCE})
target_include_directories(${PROJECT_NAME} PUBLIC ${PROJECT_SOURCE_DIR}/include/)

if(DEFINED SPIRVF_TEST_EN)
  add_executable(${PROJECT_NAME}_test ${PROJECT_SOURCE_DIR}/test/test.cpp)
  target_link_libraries(${PROJECT_NAME}_test ${PROJECT_NAME})
endif()
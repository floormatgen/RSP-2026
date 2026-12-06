cmake_minimum_required(VERSION 3.15)

project(RSPNovice LANGUAGES CXX)
set(CMAKE_CXX_STANDARD "23")
set(CMAKE_EXPORT_COMPILE_COMMANDS YES)

add_library(RSPNovice)

set(rsp_novice_include_dir "./include/rsp/novice")

target_sources(
  RSPNovice
  PRIVATE
    "RSPNovice.cpp"

  PUBLIC
    FILE_SET HEADERS
    BASE_DIRS
      "include"
    FILES
      "${rsp_novice_include_dir}/novice.hpp"
      "${rsp_novice_include_dir}/BST.hpp"
      "${rsp_novice_include_dir}/Graph.hpp"
      "${rsp_novice_include_dir}/concepts.hpp"
)

# MARK: - Testing
enable_testing()
add_subdirectory(tests)

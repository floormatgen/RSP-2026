cmake_minimum_required(VERSION 3.15)

project(RSPNovice LANGUAGES CXX)

add_library(RSPNovice)

set(rsp_novice_include_dir "./include/rsp/novice")

target_sources(
  RSPNovice
  PRIVATE
    "RSPNovice.cpp"
    "List.cpp"

  PUBLIC
    FILE_SET HEADERS
    BASE_DIRS
      "include"
    FILES
      "${rsp_novice_include_dir}/novice.hpp"
      "${rsp_novice_include_dir}/BST.hpp"
      "${rsp_novice_include_dir}/Graph.hpp"
      "${rsp_novice_include_dir}/concepts.hpp"
      "${rsp_novice_include_dir}/List.hpp"
)

# MARK: - Testing
enable_testing()
add_subdirectory(tests)

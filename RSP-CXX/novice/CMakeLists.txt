add_library(rsp.novice)
add_library(RSP::Novice ALIAS rsp.novice)

set(rsp_novice_include_dir "./include/rsp/novice")

target_sources(
  rsp.novice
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
      "${rsp_novice_include_dir}/metafns.hpp"
)

add_subdirectory(tests)

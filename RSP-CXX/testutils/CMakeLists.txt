add_library(rsp.testutils)
add_library(RSP::TestUtils ALIAS rsp.testutils)

set(rsp_testutils_include_dir "./include/rsp/testutils")

target_sources(
  rsp.testutils
  PRIVATE
    "Ro5Counter.cpp"

  PUBLIC
    FILE_SET HEADERS
    BASE_DIRS
      "include"
    FILES
      "${rsp_testutils_include_dir}/testutils.hpp"
      "${rsp_testutils_include_dir}/Ro5Counter.hpp"
)

add_subdirectory(tests)

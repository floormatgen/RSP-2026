add_executable(RSPNoviceTests)

target_link_libraries(
  RSPNoviceTests
  RSPNovice
  GTest::gtest_main
)

target_sources(
  RSPNoviceTests
  PRIVATE
    "BSTTests.cpp"
    "GraphTests.cpp"
    "conceptsTests.cpp"
    "ListTests.cpp"
)

include(GoogleTest)

if (${CMAKE_GENERATOR} STREQUAL "Xcode")
  gtest_discover_tests(RSPNoviceTests DISCOVERY_MODE PRE_TEST)
else()
  gtest_discover_tests(RSPNoviceTests)
endif()

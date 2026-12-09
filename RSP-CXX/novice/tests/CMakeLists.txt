add_executable(rsp.novice.tests)

target_link_libraries(
  rsp.novice.tests
  rsp.novice
  GTest::gtest_main
)

target_sources(
  rsp.novice.tests
  PRIVATE
    "BSTTests.cpp"
    "GraphTests.cpp"
    "conceptsTests.cpp"
    "ListTests.cpp"
)

include(GoogleTest)

if (${CMAKE_GENERATOR} STREQUAL "Xcode")
  gtest_discover_tests(rsp.novice.tests DISCOVERY_MODE PRE_TEST)
else()
  gtest_discover_tests(rsp.novice.tests)
endif()

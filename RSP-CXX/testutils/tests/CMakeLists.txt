add_executable(rsp.testutils.tests)

target_link_libraries(
  rsp.testutils.tests
  rsp.testutils
  GTest::gtest_main
)

target_sources(
  rsp.testutils.tests
  PRIVATE
    "Ro5CounterTests.cpp"
)

include(GoogleTest)

if (${CMAKE_GENERATOR} STREQUAL "Xcode")
  gtest_discover_tests(rsp.testutils.tests DISCOVERY_MODE PRE_TEST)
else()
  gtest_discover_tests(rsp.testutils.tests)
endif()

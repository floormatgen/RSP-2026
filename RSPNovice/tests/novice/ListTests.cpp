#include <gtest/gtest.h>

#include <string>
#include <utility>

#include "rsp/novice/List.hpp"

using namespace rsp::novice;

TEST(ListTests, CanCreateList) {
  List<int> list;
  ASSERT_EQ(list.count(), 0);
  ASSERT_TRUE(list.isEmpty());
}

TEST(ListTests, CanAddToBack) {
  List<int> list;
  list.append(10);
  ASSERT_EQ(list.count(), 1);
  list.append(20);
  ASSERT_EQ(list.count(), 2);
  ASSERT_EQ(list.front(), 10);
  ASSERT_EQ(list.back(), 20);
}

TEST(ListTests, CanAddToFront) {
  List<int> list;
  list.prepend(42);
  ASSERT_EQ(list.count(), 1);
  list.prepend(67);
  ASSERT_EQ(list.count(), 2);
  ASSERT_EQ(list.front(), 67);
  ASSERT_EQ(list.back(), 42);
}

TEST(ListTests, ThrowsOnBadFrontAccess) {
  const List<std::string> list;
  ASSERT_THROW(std::ignore = list.front(), ListOutOfBoundsException);
}

TEST(ListTests, ThrowsOnBadBackAccess) {
  const List<std::string> list;
  ASSERT_THROW(std::ignore = list.back(), ListOutOfBoundsException);
}

#include <gtest/gtest.h>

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
}

TEST(ListTests, CanAddToFront) {
  List<int> list;
  list.prepend(42);
  ASSERT_EQ(list.count(), 1);
  list.prepend(67);
  ASSERT_EQ(list.count(), 2);
}

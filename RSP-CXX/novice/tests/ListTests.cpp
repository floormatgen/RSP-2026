#include <gtest/gtest.h>

#include <string>
#include <utility>
#include <ranges>

#include "rsp/novice/concepts.hpp"
#include "rsp/novice/List.hpp"

using namespace rsp::novice;

namespace {

List<std::string> makeSimpleList();
List<std::string> makeListByConsumingRange(Sequence<std::string> auto&& range);

} /* <anonymous> */

TEST(ListTests, CanCreateList) {
  List<int> list;
  EXPECT_EQ(list.count(), 0);
  EXPECT_TRUE(list.isEmpty());
}

TEST(ListTests, CanAddToBack) {
  List<int> list;
  list.append(10);
  EXPECT_EQ(list.count(), 1);
  list.append(20);
  EXPECT_EQ(list.count(), 2);
  EXPECT_EQ(list.front(), 10);
  EXPECT_EQ(list.back(), 20);
}

TEST(ListTests, CanAddToFront) {
  List<int> list;
  list.prepend(42);
  EXPECT_EQ(list.count(), 1);
  list.prepend(67);
  EXPECT_EQ(list.count(), 2);
  EXPECT_EQ(list.front(), 67);
  EXPECT_EQ(list.back(), 42);
}

TEST(ListTests, CanAddMultipleToFront) {
  List<int> list;
  list.prepend(1);
  list.prepend(2);
  list.prepend(3);
  list.prepend(4);
  list.prepend(5);
  
  EXPECT_EQ(list.count(), 5);
  
  std::ranges::for_each(std::views::iota(0uz, 5uz), [&](std::size_t i) {
    EXPECT_EQ(list[i], 5 - i);
  });
}

TEST(ListTests, ThrowsOnBadFrontAccess) {
  const List<std::string> list;
  EXPECT_THROW(std::ignore = list.front(), ListOutOfBoundsException);
}

TEST(ListTests, ThrowsOnBadBackAccess) {
  const List<std::string> list;
  EXPECT_THROW(std::ignore = list.back(), ListOutOfBoundsException);
}

TEST(ListTests, ThrowsOnEmptySubscript) {
  const List<std::string> list;
  EXPECT_THROW(std::ignore = list[0], ListOutOfBoundsException);
}

TEST(ListTests, CanSubscriptNear) {
  const List<std::string> list = makeSimpleList();
  EXPECT_EQ(list[0], "hello");
  EXPECT_EQ(list[1], "world");
}

TEST(ListTests, CanSubscriptFar) {
  const List<std::string> list = makeSimpleList();
  EXPECT_EQ(list[8], "This string is very very really very long");
  EXPECT_EQ(list[7], "eggs");
}

TEST(ListTests, ThrowsOnInvalidSubscript) {
  const List<std::string> list = makeSimpleList();
  EXPECT_THROW(std::ignore = list[9], ListOutOfBoundsException);
}

TEST(ListTests, CanModifyThroughSubscript) {
  List<std::string> list = makeSimpleList();
  auto& location = list[8];
  EXPECT_EQ(location, "This string is very very really very long");
  location = "No it's not";
  EXPECT_EQ(location, list[8]);
}

// MARK: - Utility

namespace {

List<std::string> makeSimpleList() {
  std::string strings[] = {
    /* [0] */ "hello",
    /* [1] */ "world",
    /* [2] */ "hello, world",
    /* [3] */ "foo",
    /* [4] */ "bar",
    /* [5] */ "baz",
    /* [6] */ "spam",
    /* [7] */ "eggs",
    /* [8] */ "This string is very very really very long",
  };
  return makeListByConsumingRange(strings);
}

List<std::string> makeListByConsumingRange(Sequence<std::string> auto&& range) {
  List<std::string> list;
  std::ranges::for_each(range, [&](auto&& e) {
    list.append(std::move(e));
  });
  return list;
}

} /* <anonymous> */

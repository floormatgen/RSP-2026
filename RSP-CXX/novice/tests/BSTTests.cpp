#include <gtest/gtest.h>

#include <string>
#include <ranges>

#include "rsp/novice/BST.hpp"

using namespace rsp::novice;
using namespace std::literals::string_literals;

// MARK: Utility

namespace {

BST<int> createSimple();

} /* <anonymous> */

TEST(BSTTests, CanCreateBST) {
  BST<int> bst;
}

TEST(BSTTests, CanAddNumber) {
  BST<int> bst;
  EXPECT_TRUE(bst.insert(67));
  EXPECT_TRUE(bst.contains(67));
}

TEST(BSTTests, CanDeleteNumber) {
  BST<int> bst;
  EXPECT_TRUE(bst.insert(42));
  EXPECT_TRUE(bst.contains(42));
  EXPECT_TRUE(bst.remove(42));
  EXPECT_FALSE(bst.contains(42));
}

TEST(BSTTests, CanDeleteString) {
  BST<std::string> bst;
  std::string value = "hello, world";
  EXPECT_TRUE(bst.insert(value));
  EXPECT_TRUE(bst.contains(value));
  EXPECT_TRUE(bst.remove("hello, world"));
  EXPECT_FALSE(bst.contains(value));
}

TEST(BSTTests, CanRemoveRoot) {
  auto bst = createSimple();
  constexpr int root = 16;
  EXPECT_TRUE(bst.remove(root));
  
  std::ranges::for_each(std::views::iota(1, 32), [&](int n) {
    if (n == root) { return; }
    EXPECT_TRUE(bst.contains(n));
  });
}

TEST(BSTTests, CanRemoveLeft) {
  auto bst = createSimple();
  constexpr int left = 8;
  EXPECT_TRUE(bst.remove(left));
  
  std::ranges::for_each(std::views::iota(1, 32), [&](int n) {
    if (n == left) { return; }
    EXPECT_TRUE(bst.contains(n));
  });
}

TEST(BSTTests, CanRemoveRight) {
  auto bst = createSimple();
  constexpr int right = 8;
  EXPECT_TRUE(bst.remove(right));
  
  std::ranges::for_each(std::views::iota(1, 32), [&](int n) {
    if (n == right) { return; }
    EXPECT_TRUE(bst.contains(n));
  });
}

TEST(BSTTests, CanRemoveSmallLeft) {
  BST<std::string> bst;
  bst.insert("-----------------------4-----------------------"s);
  bst.insert("-----------------------2-----------------------"s);
  bst.insert("-----------------------1-----------------------"s);
  bst.insert("-----------------------3-----------------------"s);
  
  EXPECT_TRUE(bst.remove("-----------------------2-----------------------"s));
  
  EXPECT_TRUE(bst.contains("-----------------------1-----------------------"s));
  EXPECT_TRUE(bst.contains("-----------------------3-----------------------"s));
  EXPECT_TRUE(bst.contains("-----------------------4-----------------------"s));
}

TEST(BSTTests, CanRemoveSmallRight) {
  BST<std::string> bst;
  bst.insert("-----------------------1-----------------------"s);
  bst.insert("-----------------------3-----------------------"s);
  bst.insert("-----------------------2-----------------------"s);
  bst.insert("-----------------------4-----------------------"s);

  EXPECT_TRUE(bst.remove("-----------------------3-----------------------"s));
  
  EXPECT_TRUE(bst.contains("-----------------------1-----------------------"s));
  EXPECT_TRUE(bst.contains("-----------------------2-----------------------"s));
  EXPECT_TRUE(bst.contains("-----------------------4-----------------------"s));
}

// MARK: - Utility

namespace {

BST<int> createSimple() {
  BST<int> bst;
  
  bst.insert(16);
  
  bst.insert(8);
  bst.insert(24);
  
  bst.insert(4);
  bst.insert(12);
  bst.insert(20);
  bst.insert(28);
  
  bst.insert(2);
  bst.insert(6);
  bst.insert(10);
  bst.insert(14);
  bst.insert(18);
  bst.insert(22);
  bst.insert(26);
  bst.insert(30);
  
  bst.insert(1);
  bst.insert(3);
  bst.insert(5);
  bst.insert(7);
  bst.insert(9);
  bst.insert(11);
  bst.insert(13);
  bst.insert(15);
  bst.insert(17);
  bst.insert(19);
  bst.insert(21);
  bst.insert(23);
  bst.insert(25);
  bst.insert(27);
  bst.insert(29);
  bst.insert(31);
  
  return bst;
}

} /* <anonymous> */

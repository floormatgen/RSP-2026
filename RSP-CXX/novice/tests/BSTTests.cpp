#include <gtest/gtest.h>

#include <string>

#include "rsp/novice/BST.hpp"

using namespace rsp::novice;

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

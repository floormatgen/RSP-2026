#include <gtest/gtest.h>

#include <string>

#include "rsp/novice/BST.hpp"

using namespace rsp::novice;

TEST(BSTTests, CanCreateBST) {
  BST<int> bst;
}

TEST(BSTTests, CanAddNumber) {
  BST<int> bst;
  bst.insert(67);
  ASSERT_TRUE(bst.contains(67));
}

TEST(BSTTests, CanDeleteNumber) {
  BST<int> bst;
  bst.insert(42);
  ASSERT_TRUE(bst.contains(42));
  bst.remove(42);
  ASSERT_FALSE(bst.contains(42));
}

TEST(BSTTests, CanDeleteString) {
  BST<std::string> bst;
  std::string value = "hello, world";
  bst.insert(value);
  ASSERT_TRUE(bst.contains(value));
  bst.remove("hello, world");
  ASSERT_FALSE(bst.contains(value));
}

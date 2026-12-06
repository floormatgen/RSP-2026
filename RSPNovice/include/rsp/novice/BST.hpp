#ifndef RSP_NOVICE_BST_HPP
#define RSP_NOVICE_BST_HPP

#include <memory>
#include <utility>
#include <concepts>
#include <cassert>

// MARK: - BST Node

namespace rsp::novice::detail {
  
template<typename T>
requires (std::totally_ordered<T>)
struct BSTNode {
  T value;
  std::unique_ptr<BSTNode> left;
  std::unique_ptr<BSTNode> right;
  
  template<typename V>
  requires (std::same_as<std::remove_cvref_t<V>, T>)
  void insert(V&& newValue) {
    assert(newValue != value && "Cannot add existing value");
    if (newValue < value) {
      if (left == nullptr) {
        left = std::make_unique<BSTNode>(std::forward<V>(newValue));
      } else {
        left->insert(std::forward<V>(newValue));
      }
    } else {
      if (right == nullptr) {
        right = std::make_unique<BSTNode>(std::forward<V>(newValue));
      } else {
        right->insert(std::forward<V>(newValue));
      }
    }
  }
  
  [[nodiscard]]
  bool contains(const T& testValue) const noexcept {
    if (value == testValue) {
      return true;
    } else if (testValue < value) {
      if (left == nullptr) { return false; }
      return left->contains(testValue);
    } else {
      if (right == nullptr) { return false; }
      return right->contains(testValue);
    }
  }

  static void _removeImpl(std::unique_ptr<BSTNode>& node, const T& valueToRemove) {

    /// First find the node to remove
    if (valueToRemove < node->value) {
      return _removeImpl(node->left, valueToRemove);
    } else if (valueToRemove > node->value) {
      return _removeImpl(node->right, valueToRemove);
    }

    // Easy case: When the node has no children
    if (node->left == nullptr && node->right == nullptr) {
      node = nullptr;
      return;
    }

    // Easy case: When the node has one child
    if (node->left == nullptr) {
      node = std::move(node->right);
      return;
    } else if (node->right == nullptr) {
      node = std::move(node->left);
      return;
    }

    /// Otherwise, we need to find a valid node to replace
    /// - We do this by finding the largest value in the left subtree
    node->value = std::move(_consumeLargest(node->left));
  }

  [[nodiscard]]
  static T _consumeLargest(std::unique_ptr<BSTNode>& src) {
    if (src->right == nullptr) {
      T tmp = std::move(src->value);
      src = nullptr;
      return tmp;
    }
    return _consumeLargest(src->right);
  }
  
};

} /* rsp::novice */

// MARK: - BST

namespace rsp::novice {

template<typename T>
requires (std::totally_ordered<T>)
class BST {
  std::unique_ptr<detail::BSTNode<T>> root;
  
public:

  template<typename V>
  requires(std::same_as<std::remove_cvref_t<V>, T>)
  void insert(V&& newValue) {
    if (root == nullptr) {
      root = std::make_unique<detail::BSTNode<T>>(std::forward<V>(newValue));
      return;
    }
    root->insert(std::forward<V>(newValue));
  }
  
  [[nodiscard]]
  bool contains(const T& testValue) const noexcept {
    if (root == nullptr) { return false; }
    return root->contains(testValue);
  }
  
  void remove(const T& valueToRemove) {
    if (root == nullptr) { return; }
    detail::BSTNode<T>::_removeImpl(root, valueToRemove);
  }

};

} /* rsp::novice */

#endif /* RSP_NOVICE_BST_HPP */

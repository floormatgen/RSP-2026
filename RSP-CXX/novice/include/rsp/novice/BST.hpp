#ifndef RSP_NOVICE_BST_HPP
#define RSP_NOVICE_BST_HPP

#include <memory>
#include <utility>
#include <concepts>
#include <cassert>

#include "rsp/novice/metafns.hpp"

// MARK: - BST Node

namespace rsp::novice::detail {
  
template<typename T>
requires (std::totally_ordered<T> && std::same_as<std::remove_cv_t<T>, T>)
struct BSTNode {
  T value;
  std::unique_ptr<BSTNode> left;
  std::unique_ptr<BSTNode> right;
  BSTNode *parent = nullptr;
  
  template<typename V>
  requires (std::same_as<std::remove_cvref_t<V>, T>)
  BSTNode(V&& value): value (std::forward<V>(value)) {}
  
  template<typename V>
  requires (std::same_as<std::remove_cvref_t<V>, T>)
  bool insert(V&& newValue) {
    if (newValue == value) {
      /// Ignore duplicate values
      return false;
    } else if (newValue < value) {
      if (left == nullptr) {
        left = std::make_unique<BSTNode>(std::forward<V>(newValue));
        left->parent = this;
        return true;
      } else {
        return left->insert(std::forward<V>(newValue));
      }
    } else {
      if (right == nullptr) {
        right = std::make_unique<BSTNode>(std::forward<V>(newValue));
        right->parent = this;
        return true;
      } else {
        return right->insert(std::forward<V>(newValue));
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

  static void _removeImpl(std::unique_ptr<BSTNode>& node,
                          const T& valueToRemove,
                          bool& didRemove) {
    
    /// Check if the node we want to remove exists
    if (node == nullptr) {
      didRemove = false;
      return;
    }

    /// First find the node to remove
    if (valueToRemove < node->value) {
      return _removeImpl(node->left, valueToRemove, didRemove);
    } else if (valueToRemove > node->value) {
      return _removeImpl(node->right, valueToRemove, didRemove);
    }
    
    /// We are going to remove a node
    didRemove = true;

    /// Easy case: When the node has no children
    if (node->left == nullptr && node->right == nullptr) {
      node = nullptr;
      return;
    }

    /// Easy case: When the node has one child
    BSTNode *newParent;
    if (node->left == nullptr) {
      newParent = node->parent;
      node = std::move(node->right);
      node->parent = newParent;
      return;
    } else if (node->right == nullptr) {
      newParent = node->parent;
      node = std::move(node->left);
      node->parent = newParent;
      return;
    }

    /// Otherwise, we need to find a valid node to replace
    /// - We do this by finding the largest value in the left subtree
    node->value = _consumeLargest(node->left);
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

} /* rsp::novice::detail */

// MARK: - BST Iterator

namespace rsp::novice::detail {

template<typename T>
class BSTIterator {
  using Node = BSTNode<std::remove_const_t<T>>;
  
  Node *_node = nullptr;
  bool _isTerminal = false;

public:
  [[nodiscard]] T& operator *() const {
    assert(_node != nullptr && !_isTerminal);
    return *_node;
  }
  
  BSTIterator& operator ++() {
    
  }

};

} /* rsp::novice::detail */

// MARK: - BST

namespace rsp::novice {

template<typename T>
requires (std::totally_ordered<T> && std::same_as<std::remove_cv_t<T>, T>)
class BST {
  std::unique_ptr<detail::BSTNode<T>> root;
  
public:

  template<typename V>
  requires (std::same_as<std::remove_cvref_t<V>, T>)
  bool insert(V&& newValue) {
    if (root == nullptr) {
      root = std::make_unique<detail::BSTNode<T>>(std::forward<V>(newValue));
      return true;
    }
    return root->insert(std::forward<V>(newValue));
  }
  
  [[nodiscard]]
  bool contains(const T& testValue) const noexcept {
    if (root == nullptr) { return false; }
    return root->contains(testValue);
  }
  
  bool remove(const T& valueToRemove) {
    bool didRemove = false;
    detail::BSTNode<T>::_removeImpl(root, valueToRemove, didRemove);
    return didRemove;
  }
  
  // Ranges support
  using value_type = T;
  using iterator = detail::BSTIterator<T>;
  using const_iterator = detail::BSTIterator<const T>;
  
  

};

} /* rsp::novice */

#endif /* RSP_NOVICE_BST_HPP */

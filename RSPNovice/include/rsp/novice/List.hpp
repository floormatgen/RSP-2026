#ifndef RSP_NOVICE_LIST_HPP
#define RSP_NOVICE_LIST_HPP

#include <cassert>
#include <cstddef>
#include <utility>
#include <memory>
#include <type_traits>
#include <concepts>
#include <stdexcept>

// MARK: - ListNode

namespace rsp::novice::detail {

template<typename T>
struct ListNode {
  T value;
  std::unique_ptr<ListNode> next;
  ListNode *prev = nullptr;
  
  template<typename V>
  requires (std::same_as<std::remove_cvref_t<V>, T>)
  ListNode(V&& value): value (std::forward<V>(value)) {}
};

} /* rsp::novice::detail */

// MARK: - ListOutOfBoundsException

namespace rsp::novice {

/// Thrown when attempting to access a list outside of its bounds
class ListOutOfBoundsException: public std::out_of_range {
  std::size_t _size;
  std::size_t _requestedIndex;
  
public:
  
  /// The `size` of the list when the access occurred
  [[nodiscard]]
  std::size_t size() const noexcept;
  
  /// The `index` that was used (or equivalent)
  [[nodiscard]]
  std::size_t requestedIndex() const noexcept;
  
  ListOutOfBoundsException(std::size_t size, std::size_t requestedIndex);
};

} /* rsp::novice */

// MARK: - List

namespace rsp::novice {

template<typename T>
class List {
  std::unique_ptr<detail::ListNode<T>> _front;
  detail::ListNode<T> *_back = nullptr;
  std::size_t _count = 0;

public:
  [[nodiscard]]
  std::size_t count() const noexcept {
    return _count;
  }
  
  [[nodiscard]]
  bool isEmpty() const noexcept {
    assert((_count > 0) || (_front == nullptr && _back == nullptr));
    return _count == 0;
  }
  
  template<typename V>
  requires (std::same_as<std::remove_cvref_t<V>, T>)
  void append(V&& value) {
    auto newNode = std::make_unique<detail::ListNode<T>>(std::forward<V>(value));
    
    /// Special case: list is empty
    if (_front == nullptr) {
      _front = std::move(newNode);
      _back = _front.get();
      _count = 1;
      return;
    }
    
    /// Otherwise add to the end
    assert(_back != nullptr && _count > 0 && "List is inconsistent");
    newNode->prev = _back;
    _back->next = std::move(newNode);
    _back = _back->next.get();
    _count += 1;
  }
  
  template<typename V>
  requires (std::same_as<std::remove_cvref_t<V>, T>)
  void prepend(V&& value) {
    auto newNode = std::make_unique<detail::ListNode<T>>(std::forward<V>(value));
    
    /// Special case: list is empty
    if (_front == nullptr) {
      _front = std::move(newNode);
      _back = _front.get();
      _count = 1;
      return;
    }
    
    /// Otherwise add to the beginning
    assert(_back != nullptr && _count > 0 && "List is inconsistent");
    newNode->prev = _front.get();
    newNode->next = std::move(_front);
    _front = std::move(newNode);
    _count += 1;
  }
  
  template<typename Self>
  requires (std::is_lvalue_reference_v<Self>)
  [[nodiscard]] decltype(auto) front(this Self&& self) {
    if (self._count == 0) {
      throw ListOutOfBoundsException(0, 0);
    }
    return std::forward_like<Self>(self._front->value);
  };
  
  template<typename Self>
  requires (std::is_lvalue_reference_v<Self>)
  [[nodiscard]] decltype(auto) back(this Self&& self) {
    if (self._count == 0) {
      throw ListOutOfBoundsException(0, 0);
    }
    return std::forward_like<Self>(self._back->value);
  }
  
  template<typename Self>
  requires (std::is_lvalue_reference_v<Self>)
  [[nodiscard]] decltype(auto) operator [](this Self&& self, std::size_t n) {
    
    /// Bounds check
    if (n >= self._count) {
      throw ListOutOfBoundsException(self._count, n);
    }
    
    /// Choose the closer end to move from
    bool fromFront = true;
    std::size_t distance = n;
    if (n > (self._count - n)) {
      fromFront = false;
      distance = self._count - n - 1;
    }
      
    /// Traverse list until node is found
    detail::ListNode<T> *curr;
    if (fromFront) {
      curr = self._front.get();
      while (distance > 0) {
        curr = curr->next.get();
        distance -= 1;
      }
    } else {
      curr = self._back;
      while (distance > 0) {
        curr = curr->prev;
        distance -= 1;
      }
    }
    
    return std::forward_like<Self>(curr->value);
  }

};

} /* rsp::novice */

#endif /* RSP_NOVICE_LIST_HPP */

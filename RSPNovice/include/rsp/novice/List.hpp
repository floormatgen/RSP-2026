#ifndef RSP_NOVICE_LIST_HPP
#define RSP_NOVICE_LIST_HPP

#include <cassert>
#include <cstddef>
#include <utility>
#include <memory>
#include <concepts>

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

};

} /* rsp::novice */

#endif /* RSP_NOVICE_LIST_HPP */

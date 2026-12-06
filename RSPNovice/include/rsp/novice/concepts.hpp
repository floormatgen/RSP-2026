#ifndef RSP_NOVICE_CONCEPTS_HPP
#define RSP_NOVICE_CONCEPTS_HPP

#include <concepts>
#include <cstddef>

namespace rsp::novice {

/// Checks if a type can be used with `std::hash`
///
/// This protocol is modelled of the `Hashable` protocol in `Swift`.
template<typename T>
concept Hashable = requires(const T& v) {
  { std::hash<T>()(v) } -> std::convertible_to<std::size_t>;
};

} /* rsp::novice */

#endif /* RSP_NOVICE_CONCEPTS_HPP */

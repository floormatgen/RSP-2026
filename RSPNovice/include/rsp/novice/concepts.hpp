#ifndef RSP_NOVICE_CONCEPTS_HPP
#define RSP_NOVICE_CONCEPTS_HPP

#include <concepts>
#include <cstddef>
#include <ranges>

namespace rsp::novice {

/// Checks if a type can be used with `std::hash`
///
/// This `concept` is modelled off the `Hashable` protocol in `Swift`.
template<typename T>
concept Hashable = requires(const T& v) {
  { std::hash<T>()(v) } -> std::convertible_to<std::size_t>;
};

/// Checks if a type can be interated through, and has the expected type
///
/// This `concept` is modelled off the `Sequence` protocol in `Swift`.
template<typename T, typename E>
concept Sequence = std::ranges::input_range<T> &&
                   std::same_as<std::ranges::range_value_t<T>, E>;

} /* rsp::novice */

#endif /* RSP_NOVICE_CONCEPTS_HPP */

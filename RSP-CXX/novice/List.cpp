#include "rsp/novice/List.hpp"

#include <format>

// MARK: - ListOutOfBoundsException

namespace rsp::novice {

ListOutOfBoundsException::ListOutOfBoundsException(std::size_t size, std::size_t requestedIndex):
  std::out_of_range(std::format("Could not access index {} in list with size {}", requestedIndex, size)),
  _size (size),
  _requestedIndex (requestedIndex)
{}

} /* rsp::novice */

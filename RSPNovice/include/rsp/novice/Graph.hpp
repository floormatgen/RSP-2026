#ifndef RSP_NOVICE_GRAPH_HPP
#define RSP_NOVICE_GRAPH_HPP

#include <cassert>
#include <cstddef>
#include <utility>
#include <concepts>
#include <unordered_map>
#include <unordered_set>

#include "rsp/novice/concepts.hpp"

namespace rsp::novice {

template<typename T>
requires(rsp::novice::Hashable<T>)
class Graph {
  std::unordered_map<T, std::unordered_set<T>> _edges;
  std::size_t _edgeCount = 0;

public:
  
  [[nodiscard]]
  std::size_t nodeCount() const noexcept {
    return _edges.size();
  }
  
  [[nodiscard]]
  std::size_t edgeCount() const noexcept {
    return _edgeCount;
  }
  
  [[nodiscard]]
  bool hasNode(const T& node) const noexcept {
    return _edges.contains(node);
  }
  
  [[nodiscard]]
  bool hasEdge(const T& fromNode, const T& toNode) const noexcept {
    if (!hasNode(fromNode) || !hasNode(toNode)) { return false; }
    /// We use `.find(_:)` instead of `operator []` because `operator []` doesn't have
    /// a `const` overload.
    const auto& pair = *(_edges.find(fromNode));
    return pair.second.contains(toNode);
  }
  
  template<typename V>
  requires (std::same_as<std::remove_cvref_t<V>, T>)
  bool insertNode(V&& node) {
    /// Check if we already have the node
    if (hasNode(node)) { return false; }
    /// Otherwise add the node
    _edges[std::forward<V>(node)] = {};
    return true;
  }
  
  bool insertEdge(const T& fromNode, const T& toNode) {
    assert(hasNode(fromNode) && hasNode(toNode) && "Nodes must be part of the graph");
    auto& existingEdges = _edges[fromNode];
    if (existingEdges.contains(toNode)) { return false; }
    existingEdges.insert(toNode);
    _edgeCount += 1;
    return true;
  }
  
};

} /* rsp::novice */

#endif /* RSP_NOVICE_GRAPH_HPP */

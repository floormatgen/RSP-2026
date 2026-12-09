#ifndef RSP_NOVICE_GRAPH_HPP
#define RSP_NOVICE_GRAPH_HPP

#include <cassert>
#include <cstddef>
#include <utility>
#include <concepts>
#include <unordered_map>
#include <unordered_set>
#include <queue>
#include <ranges>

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
    /// We use `.at(_:)` instead of `operator []` because `operator []` doesn't have
    /// a `const` overload.
    return _edges.at(fromNode).contains(toNode);
  }
  
  [[nodiscard]]
  bool isReachable(const T& fromNode, const T& toNode) const {
    if (fromNode == toNode) { return true; }
    
    std::unordered_set<T> seen;
    std::queue<T> nodeQueue;
    nodeQueue.push(fromNode);
    seen.insert(fromNode);
    
    while (!nodeQueue.empty()) {
      T nextNode = nodeQueue.front();
      nodeQueue.pop();
      assert(seen.contains(nextNode));
      const auto& nodeEdges = _edges.at(nextNode);
      for (const T& edge : nodeEdges) {
        if (seen.contains(edge)) { continue; }
        if (edge == toNode) { return true; }
        seen.insert(edge);
        nodeQueue.push(edge);
      }
    }
    
    return false;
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

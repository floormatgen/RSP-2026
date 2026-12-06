#include <gtest/gtest.h>

#include "rsp/novice/Graph.hpp"

using namespace rsp::novice;

TEST(GraphTests, CanCreateGraph) {
  Graph<int> graph;
}

TEST(GraphTests, CanAddNodes) {
  Graph<int> graph;
  ASSERT_EQ(graph.nodeCount(), 0);
  ASSERT_TRUE(graph.insertNode(0));
  ASSERT_TRUE(graph.insertNode(1));
  ASSERT_EQ(graph.nodeCount(), 2);
}

TEST(GraphTests, CanInsertEdges) {
  Graph<int> graph;
  ASSERT_EQ(graph.edgeCount(), 0);
  graph.insertNode(0);
  graph.insertNode(1);
  graph.insertNode(2);
  graph.insertNode(3);
  ASSERT_EQ(graph.edgeCount(), 0);
  
  ASSERT_TRUE(graph.insertEdge(0, 1));
  ASSERT_TRUE(graph.insertEdge(1, 0));
  ASSERT_TRUE(graph.insertEdge(1, 2));
  
  ASSERT_FALSE(graph.insertEdge(0, 1));
  ASSERT_EQ(graph.edgeCount(), 3);
  
  ASSERT_TRUE(graph.hasEdge(0, 1));
  ASSERT_TRUE(graph.hasEdge(1, 0));
  ASSERT_TRUE(graph.hasEdge(1, 2));
  
  ASSERT_FALSE(graph.hasEdge(2, 1));
  ASSERT_FALSE(graph.hasEdge(1, 3));
}

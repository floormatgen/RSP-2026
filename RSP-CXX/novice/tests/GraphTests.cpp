#include <gtest/gtest.h>

#include <string>

#include "rsp/novice/Graph.hpp"

using namespace rsp::novice;
using namespace std::string_literals;

TEST(GraphTests, CanCreateGraph) {
  Graph<int> graph;
}

TEST(GraphTests, CanAddNodes) {
  Graph<int> graph;
  EXPECT_EQ(graph.nodeCount(), 0);
  EXPECT_TRUE(graph.insertNode(0));
  EXPECT_TRUE(graph.insertNode(1));
  EXPECT_EQ(graph.nodeCount(), 2);
}

TEST(GraphTests, CanInsertEdges) {
  Graph<int> graph;
  EXPECT_EQ(graph.edgeCount(), 0);
  graph.insertNode(0);
  graph.insertNode(1);
  graph.insertNode(2);
  graph.insertNode(3);
  EXPECT_EQ(graph.edgeCount(), 0);
  
  EXPECT_TRUE(graph.insertEdge(0, 1));
  EXPECT_TRUE(graph.insertEdge(1, 0));
  EXPECT_TRUE(graph.insertEdge(1, 2));
  
  EXPECT_FALSE(graph.insertEdge(0, 1));
  EXPECT_EQ(graph.edgeCount(), 3);
  
  EXPECT_TRUE(graph.hasEdge(0, 1));
  EXPECT_TRUE(graph.hasEdge(1, 0));
  EXPECT_TRUE(graph.hasEdge(1, 2));
  
  EXPECT_FALSE(graph.hasEdge(2, 1));
  EXPECT_FALSE(graph.hasEdge(1, 3));
}

TEST(GraphTests, CanCheckIfEdgesAreConnected) {
  Graph<std::string> graph;
  EXPECT_TRUE(graph.insertNode("a"s));
  EXPECT_TRUE(graph.insertNode("b"s));
  EXPECT_TRUE(graph.insertNode("c"s));
  EXPECT_EQ(graph.nodeCount(), 3);
  
  EXPECT_TRUE(graph.insertEdge("a", "b"));
  EXPECT_TRUE(graph.insertEdge("b", "c"));
  EXPECT_EQ(graph.edgeCount(), 2);
  
  EXPECT_TRUE(graph.isReachable("a", "a"));
  EXPECT_TRUE(graph.isReachable("b", "b"));
  EXPECT_TRUE(graph.isReachable("c", "c"));
  
  EXPECT_TRUE(graph.isReachable("b", "c"));
  EXPECT_TRUE(graph.isReachable("a", "c"));
  
  EXPECT_FALSE(graph.isReachable("c", "b"));
  EXPECT_FALSE(graph.isReachable("b", "a"));
  EXPECT_FALSE(graph.isReachable("c", "a"));
}

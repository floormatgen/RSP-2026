#include <gtest/gtest.h>

#include "rsp/testutils/Ro5Counter.hpp"

using namespace rsp::testutils;

TEST(Ro5CounterTests, CountsAreAll0OnCreate) {
  Ro5Counter counter;
  
  EXPECT_EQ(counter.copyConstructorCount(), 0);
  EXPECT_EQ(counter.moveConstructorCount(), 0);
  
  EXPECT_EQ(counter.copyAssignmentDestroyCount(), 0);
  EXPECT_EQ(counter.copyAssignmentReplaceCount(), 0);
  EXPECT_EQ(counter.copyAssignmentSelfCount(), 0);
  
  EXPECT_EQ(counter.moveAssignmentDestroyCount(), 0);
  EXPECT_EQ(counter.moveAssignmentReplaceCount(), 0);
  EXPECT_EQ(counter.moveAssignmentSelfCount(), 0);
  
  EXPECT_EQ(counter.destructorCount(), 0);
}

TEST(Ro5CounterTests, ValuesAreAll0OnCreate) {
  Ro5Counter counter;
  EXPECT_EQ(counter.currentValues(), Ro5Counter::Values());
}

TEST(Ro5CounterTests, DestructorCalledOnDestroy) {
  Ro5Counter counter;
  
  {
    [[maybe_unused]] auto p = counter.createProxy();
  }
  
  EXPECT_EQ(counter.currentValues(), Ro5Counter::Values({
    .destructorCount = 1,
  }));
}

TEST(Ro5CounterTests, CopyConstructorCalledOnCopy) {
  Ro5Counter counter;
  
  {
    auto a = counter.createProxy();
    [[maybe_unused]] auto b = a;
  }
  
  EXPECT_EQ(counter.currentValues(), Ro5Counter::Values({
    .copyConstructorCount = 1,
    .destructorCount = 2,
  }));
}

TEST(Ro5CounterTests, MoveConstructorCalledOnMove) {
  Ro5Counter counter;
  
  {
    auto a = counter.createProxy();
    [[maybe_unused]] auto b = std::move(a);
  }
  
  EXPECT_EQ(counter.currentValues(), Ro5Counter::Values({
    .moveConstructorCount = 1,
    .destructorCount = 2,
  }));
}

TEST(Ro5CounterTests, CopyAssignmentCalledOnAssign) {
  Ro5Counter counter;
  
  {
    auto a = counter.createProxy();
    auto b = counter.createProxy();
    a = b;
  }
  
  EXPECT_EQ(counter.currentValues(), Ro5Counter::Values({
    .copyAssignmentDestroyCount = 1,
    .copyAssignmentReplaceCount = 1,
    .destructorCount = 2,
  }));
}

TEST(Ro5CounterTests, MoveAssignmentCalledOnMove) {
  Ro5Counter counter;
  
  {
    auto a = counter.createProxy();
    auto b = counter.createProxy();
    a = std::move(b);
  }
  
  EXPECT_EQ(counter.currentValues(), Ro5Counter::Values({
    .moveAssignmentDestroyCount = 1,
    .moveAssignmentReplaceCount = 1,
    .destructorCount = 2,
  }));
}

TEST(Ro5CounterTests, CopyAssignSelf) {
  Ro5Counter counter;
  
  {
    auto a = counter.createProxy();
    a.operator=(a);
  }
  
  EXPECT_EQ(counter.currentValues(), Ro5Counter::Values({
    .copyAssignmentSelfCount = 1,
    .destructorCount = 1,
  }));
}

TEST(Ro5CounterTests, MoveAssignSelf) {
  Ro5Counter counter;
  
  {
    auto a = counter.createProxy();
    a.operator=(std::move(a));
  }
  
  EXPECT_EQ(counter.currentValues(), Ro5Counter::Values({
    .moveAssignmentSelfCount = 1,
    .destructorCount = 1,
  }));
}

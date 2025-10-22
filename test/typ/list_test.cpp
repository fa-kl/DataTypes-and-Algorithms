/*****************************************************************************************
 * @file: main.cpp
 *
 * @brief: This file tests the list data structure.
 *
 * @details: This file implements unit tests for each functionality of the
 *doubly linked list.
 *
 * @author: fakl
 * @date: October 2025
 *
 ****************************************************************************************/

#include "list.hpp"
#include <gtest/gtest.h>

// Test default constructor
TEST(ListTest, DefaultConstructor) {
  List<int> list;
  EXPECT_EQ(list.length(), 0);
}

// Test push_front
TEST(ListTest, PushFront) {
  List<int> list;
  list.push_front(1);
  EXPECT_EQ(list.length(), 1);
  EXPECT_EQ(list[0], 1);

  list.push_front(2);
  EXPECT_EQ(list.length(), 2);
  EXPECT_EQ(list[0], 2);
  EXPECT_EQ(list[1], 1);
}

// Test push_back
TEST(ListTest, PushBack) {
  List<int> list;
  list.push_back(1);
  EXPECT_EQ(list.length(), 1);
  EXPECT_EQ(list[0], 1);

  list.push_back(2);
  EXPECT_EQ(list.length(), 2);
  EXPECT_EQ(list[0], 1);
  EXPECT_EQ(list[1], 2);
}

// Test pop_front
TEST(ListTest, PopFront) {
  List<int> list({1, 2, 3});
  EXPECT_EQ(list.pop_front(), 1);
  EXPECT_EQ(list.length(), 2);
  EXPECT_EQ(list[0], 2);

  EXPECT_EQ(list.pop_front(), 2);
  EXPECT_EQ(list.length(), 1);
  EXPECT_EQ(list[0], 3);

  EXPECT_EQ(list.pop_front(), 3);
  EXPECT_EQ(list.length(), 0);
}

// Test pop_back
TEST(ListTest, PopBack) {
  List<int> list({1, 2, 3});
  EXPECT_EQ(list.pop_back(), 3);
  EXPECT_EQ(list.length(), 2);
  EXPECT_EQ(list[1], 2);

  EXPECT_EQ(list.pop_back(), 2);
  EXPECT_EQ(list.length(), 1);
  EXPECT_EQ(list[0], 1);

  EXPECT_EQ(list.pop_back(), 1);
  EXPECT_EQ(list.length(), 0);
}

// Test insert
TEST(ListTest, Insert) {
  List<int> list({1, 2, 4});
  list.insert(0, 0);
  EXPECT_EQ(list[0], 0);
  EXPECT_EQ(list.length(), 4);

  list.insert(3, 3);
  EXPECT_EQ(list[3], 3);
  EXPECT_EQ(list.length(), 5);

  list.insert(5, 5);
  EXPECT_EQ(list[5], 5);
  EXPECT_EQ(list.length(), 6);
}

// Test operator[]
TEST(ListTest, AccessOperator) {
  List<int> list({1, 2, 3});
  EXPECT_EQ(list[0], 1);
  EXPECT_EQ(list[1], 2);
  EXPECT_EQ(list[2], 3);

  list[0] = 10;
  EXPECT_EQ(list[0], 10);
}

// Test iterators
TEST(ListTest, Iterator) {
  List<int> list({1, 2, 3});
  auto it = list.begin();
  EXPECT_EQ(*it, 1);
  ++it;
  EXPECT_EQ(*it, 2);
  ++it;
  EXPECT_EQ(*it, 3);
}

// Test const iterators
TEST(ListTest, ConstIterator) {
  const List<int> list({1, 2, 3});
  auto it = list.cbegin();
  EXPECT_EQ(*it, 1);
  ++it;
  EXPECT_EQ(*it, 2);
  ++it;
  EXPECT_EQ(*it, 3);
}
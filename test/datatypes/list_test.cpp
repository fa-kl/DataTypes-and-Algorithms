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
  EXPECT_EQ(list.isEmpty(), true);
}

// Test single element constructor & get operator
TEST(ListTest, SingleElementConstructor) {
  List<int> list(1);
  EXPECT_EQ(list.length(), 1);
  EXPECT_EQ(list[0], 1);
  EXPECT_EQ(list.isEmpty(), false);
}

// Test initializer list constructor & get operator
TEST(ListTest, InitListConstructor) {
  List<int> list({10, 20, 30, 40, 50});
  EXPECT_EQ(list.length(), 5);
  EXPECT_EQ(list.isEmpty(), false);
  for (std::size_t i = 0; i < list.length(); ++i) {
    EXPECT_EQ(list[i], (i + 1) * 10);
  }
}

// Test operator[]
TEST(ListTest, AccessOperator) {
  List<int> list({1, 2, 3});
  EXPECT_EQ(list[0], 1);
  EXPECT_EQ(list[1], 2);
  EXPECT_EQ(list[2], 3);
  EXPECT_EQ(list.isEmpty(), false);

  list[0] = 10;
  EXPECT_EQ(list[0], 10);

  EXPECT_THROW(list[list.length()], std::out_of_range);
  EXPECT_THROW(list[list.length() + 1], std::out_of_range);
  EXPECT_THROW(List<int>()[0], std::runtime_error);
  EXPECT_THROW((list[list.length()] = 10), std::out_of_range);
  EXPECT_THROW((list[list.length() + 1] = 10), std::out_of_range);
  EXPECT_THROW((List<int>()[0] = 10), std::runtime_error);
}

// Test copy constructor
TEST(ListTest, CopyConstructor) {
  List<int> list1({1, 2, 3});
  List<int> list2(list1);
  EXPECT_EQ(list2.length(), 3);
  EXPECT_EQ(list1.isEmpty(), false);
  EXPECT_EQ(list2.isEmpty(), false);
  EXPECT_EQ(list2[0], 1);
  EXPECT_EQ(list2[1], 2);
  EXPECT_EQ(list2[2], 3);

  list1[1] = 0;
  EXPECT_EQ(list2[0], 1);
  EXPECT_EQ(list2[1], 2);
  EXPECT_EQ(list2[2], 3);
}

// Test copy operator
TEST(ListTest, CopyOperator) {
  List<int> list1({1, 2, 3});
  List<int> list2;
  list2 = list1;
  EXPECT_EQ(list2.length(), 3);
  EXPECT_EQ(list1.isEmpty(), false);
  EXPECT_EQ(list2.isEmpty(), false);
  EXPECT_EQ(list2[0], 1);
  EXPECT_EQ(list2[1], 2);
  EXPECT_EQ(list2[2], 3);

  list1[1] = 0;
  EXPECT_EQ(list2[0], 1);
  EXPECT_EQ(list2[1], 2);
  EXPECT_EQ(list2[2], 3);
}

// Test move
TEST(ListTest, Move) {
  List<int> list1({1, 2, 3});
  List<int> list2(std::move(list1));
  EXPECT_EQ(list2.length(), 3);
  EXPECT_EQ(list1.isEmpty(), true);
  EXPECT_EQ(list2.isEmpty(), false);
  EXPECT_EQ(list2[0], 1);
  EXPECT_EQ(list2[1], 2);
  EXPECT_EQ(list2[2], 3);

  List<int> list3;
  list3 = std::move(list2);
  EXPECT_EQ(list3.length(), 3);
  EXPECT_EQ(list2.isEmpty(), true);
  EXPECT_EQ(list3.isEmpty(), false);
  EXPECT_EQ(list3[0], 1);
  EXPECT_EQ(list3[1], 2);
  EXPECT_EQ(list3[2], 3);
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

  EXPECT_THROW(list.pop_front(), std::runtime_error);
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

  EXPECT_THROW(list.pop_front(), std::runtime_error);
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

  EXPECT_THROW(list.insert(list.length() + 1, -1), std::out_of_range);
}

// Test remove by index
TEST(ListTest, RemoveByIndex) {
  List<int> list({1, 2, 3, 4});
  EXPECT_EQ(list.length(), 4);

  EXPECT_THROW(list.remove(list.length()), std::out_of_range);

  list.remove(1);
  EXPECT_EQ(list.length(), 3);
  EXPECT_EQ(list[0], 1);
  EXPECT_EQ(list[1], 3);
  EXPECT_EQ(list[2], 4);

  list.remove(0);
  EXPECT_EQ(list.length(), 2);
  EXPECT_EQ(list[0], 3);
  EXPECT_EQ(list[1], 4);

  list.remove(1);
  EXPECT_EQ(list.length(), 1);
  EXPECT_EQ(list[0], 3);
}

// Test remove by iterator
TEST(ListTest, RemoveByIterator) {
  List<int> list({1, 2, 3, 4});
  EXPECT_EQ(list.length(), 4);

  EXPECT_THROW(list.remove(list.length()), std::out_of_range);

  List<int>::Iterator it = list.begin();
  it = list.remove(it);
  EXPECT_EQ(*it, 2);
  it = list.remove(it);
  EXPECT_EQ(*it, 3);
  it = list.remove(it);
  EXPECT_EQ(*it, 4);
  it = list.remove(it);

  EXPECT_THROW((it = list.remove(it)), std::out_of_range);
}

// Test find
TEST(ListTest, Find) {
  List<int> list({1, 2, 3, 4, 3, 2, 1});

  int *val = list.find(3);
  EXPECT_EQ(*val, 3);
  *val = 0;
  EXPECT_EQ(list[2], 0);

  val = list.find(5);
  EXPECT_EQ(val, nullptr);
}

// Test contains
TEST(ListTest, Contains) {
  List<int> list({1, 2, 3, 4, 3, 2, 1});
  EXPECT_TRUE(list.contains(3));
  EXPECT_FALSE(list.contains(0));
}

// Test reverse
TEST(ListTest, Reverse) {
  List<int> list({1, 2, 3, 4});

  List<int> reversed_list;
  reversed_list = list.reverse();
  EXPECT_EQ(list[0], 1);
  EXPECT_EQ(list[1], 2);
  EXPECT_EQ(list[2], 3);
  EXPECT_EQ(list[3], 4);
  EXPECT_EQ(reversed_list[0], 4);
  EXPECT_EQ(reversed_list[1], 3);
  EXPECT_EQ(reversed_list[2], 2);
  EXPECT_EQ(reversed_list[3], 1);
}

// Test unique
TEST(ListTest, Unique) {
  List<int> list({1, 2, 3, 4, 3, 2, 1});
  List<int> unique_list = list.unique();
  EXPECT_EQ(unique_list[0], 1);
  EXPECT_EQ(unique_list[1], 2);
  EXPECT_EQ(unique_list[2], 3);
  EXPECT_EQ(unique_list[3], 4);
}

/*****************************************************************************************
 * @file: main.cpp
 *
 * @brief: This is the main file
 *
 * @author: fakl
 * @date: October 2025
 *
 ****************************************************************************************/

#include "list.hpp"

using std::size_t;

void test_push_front(uint64_t n) {
  std::cout << "***** Test: push_front *****" << std::endl;
  List<int64_t> list;
  for (uint64_t i = 0; i < n; ++i) {
    list.push_front(i);
    list.print();
  }
  std::cout << std::endl;
}

void test_push_back(uint64_t n) {
  std::cout << "***** Test: push_back *****" << std::endl;
  List<int64_t> list;
  for (uint64_t i = 0; i < n; ++i) {
    list.push_back(i);
    list.print();
  }
  std::cout << std::endl;
}

void test_pop_front() {
  std::cout << "***** Test: pop_front *****" << std::endl;
  List<int64_t> list({0, 1, 2, 3});
  while (list.length() > 0) {
    list.print();
    int64_t element = list.pop_front();
    std::cout << "pop_front() = " << element << std::endl;
  }
  std::cout << std::endl;
}

void test_pop_back() {
  std::cout << "***** Test: pop_back *****" << std::endl;
  List<int64_t> list({0, 1, 2, 3});
  while (list.length() > 0) {
    list.print();
    int64_t element = list.pop_back();
    std::cout << "pop_back() = " << element << std::endl;
  }
  std::cout << std::endl;
}

void test_insert() {
  std::cout << "***** Test: insert *****" << std::endl;
  List<int64_t> list({1, 2, 4});
  list.print();
  list.insert(0, 0);
  list.print();
  list.insert(3, 3);
  list.print();
  list.insert(5, 5);
  list.print();
  std::cout << std::endl;
}

void test_access_operator() {
  std::cout << "***** Test: operator[] *****" << std::endl;
  List<int64_t> list({1, 2, 3});
  list.print();

  std::cout << "Get each element: \n";
  for (std::size_t i = 0; i < list.length(); ++i) {
    std::cout << "list[" << i << "] = " << list[i] << std::endl;
  }
  std::cout << "Modify each element: \n";
  for (std::size_t i = 0; i < list.length(); ++i) {
    list[i] *= 10;
    std::cout << "list[" << i << "] = " << list[i] << std::endl;
  }
  list.print();

  std::cout << std::endl;
}

void test_iterator() {
  std::cout << "***** Test: Iterator (begin/end) *****" << std::endl;
  List<int64_t> list({0, 1, 2, 3, 4});
  list.print();

  std::cout << "Forward iteration: ";
  for (auto it = list.begin(); it != list.end(); ++it) {
    std::cout << *it << " ";
  }
  std::cout << std::endl;

  std::cout << "Modify elements via iterator (*it *= 10): ";
  for (auto it = list.begin(); it != list.end(); ++it) {
    *it *= 10;
  }
  list.print();

  std::cout << std::endl;
}

void test_const_iterator() {
  std::cout << "***** Test: ConstIterator (cbegin/cend) *****" << std::endl;
  const List<int64_t> list({0, 1, 2, 3, 4});
  list.print();

  std::cout << "Forward iteration (const): ";
  for (auto it = list.cbegin(); it != list.cend(); ++it) {
    std::cout << *it << " ";
  }
  std::cout << std::endl << std::endl;
}

/*****************************************************************************************
 *  Main Function
 ****************************************************************************************/
int main(void) {
  std::cout << std::endl;

  test_push_front(3);
  test_push_back(3);
  test_pop_front();
  test_pop_back();
  test_insert();
  test_access_operator();
  test_iterator();
  test_const_iterator();

  std::cout << std::endl;
  return 0;
}

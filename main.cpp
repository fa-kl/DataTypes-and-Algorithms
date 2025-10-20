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

/*****************************************************************************************
 *  Main Function
 ****************************************************************************************/
int main(void) {

  List<int64_t> list;
  list.push(1);
  list.push(2);
  list.push(4);
  list.print();
  list.insert(0, 0);
  list.insert(3, 3);
  list.insert(5, 5);
  list.print();

  for (size_t i = 0; i < list.length(); ++i) {
    std::cout << "list(" << i << ") = " << list.get(i) << std::endl;
  }

  return 0;
}

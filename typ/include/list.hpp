/*****************************************************************************************
 * @file: list.hpp
 *
 * @brief: A linked list
 *
 * @details:  This file contains the implementation of a simple singly linked
 *list template class.
 *
 * @author: fakl
 * @date: October 2025
 *
 ****************************************************************************************/

#pragma once

#include <iostream>
#include <stdexcept>
#include <stdint.h>

/// @brief A linked list
/// @tparam data_t List data type
template <typename data_t> class List {
public:
  using size_t = std::size_t;

  /// @brief Create an empty list
  explicit List() : m_head(nullptr), m_tail(nullptr), m_length(0) {}

  /// @brief Create a list with one element
  /// @param data_first First element
  explicit List(const data_t &data_first)
      : m_head(new Node(data_first)), m_tail(nullptr), m_length(1) {
    m_tail = m_head;
  }

  /// @brief Delete a linked list
  ~List() {
    while (m_head) {
      Node *tmp = m_head;
      m_head = m_head->m_next;
      delete tmp;
    }
  }

  /// @brief Push a new element to the back of the list
  /// @param data Element to push
  void push(const data_t &data) {
    if (m_length == 0) {
      m_head = new Node(data);
      m_tail = m_head;
    } else {
      m_tail->m_next = new Node(data);
      m_tail = m_tail->m_next;
    }
    m_length++;
  }

  /// @brief Get and remove the oldest element in the list
  /// @return The oldest element
  data_t pop(void) {
    if (m_length == 0) {
      throw std::runtime_error("Cannot pop from an empty lsit");
    }
    data_t tmp = m_head->m_data;
    Node *old_head = m_head;
    m_head = m_head->m_next;
    delete old_head;
    m_length--;
    if (m_length == 0) {
      m_tail = nullptr;
    }
    return tmp;
  }

  /// @brief Get the number of elements in the list
  /// @return The list length
  size_t length(void) const { return m_length; }

  /// @brief Get an element based on its index from a list
  /// @param index Zero-based index of the element
  /// @return The respective element
  data_t get(size_t index) const {
    if (index >= m_length) {
      throw std::out_of_range("Invalid index");
    }
    if (m_length == 0) {
      throw std::runtime_error("Cannot get an element from an empty list");
    }
    Node *tmp = m_head;
    while (index) {
      tmp = tmp->m_next;
      index--;
    }
    return tmp->m_data;
  }

  /// @brief Insert an element into the list
  /// @param index Zero-based index to insert the element at
  /// @param data Element to insert into the list
  void insert(size_t index, const data_t &data) {
    if (index > m_length) {
      throw std::out_of_range("Invalid index");
    }
    if (m_length == 0) {
      throw std::runtime_error("Cannot get an element from an empty list");
    }
    Node *new_node = new Node(data);
    if (index == 0) {
      new_node->m_next = m_head;
      m_head = new_node;
      if (m_length == 0) {
        m_tail = m_head;
      }
    } else if (index == m_length) {
      m_tail->m_next = new_node;
      m_tail = new_node;
    } else {
      Node *tmp = m_head;
      while (index > 1) {
        tmp = tmp->m_next;
        index--;
      }
      new_node->m_next = tmp->m_next;
      tmp->m_next = new_node;
    }
    m_length++;
  }

  /// @brief Print the list to the standard output stream
  void print(void) const {
    Node *tmp = m_head;
    while (tmp) {
      std::cout << tmp->m_data << " ";
      tmp = tmp->m_next;
    }
    std::cout << std::endl;
  }

private:
  /// @brief A list node
  class Node {
  public:
    data_t m_data;
    Node *m_next;

    Node(const data_t &data) : m_data(data), m_next(nullptr) {}
    ~Node() = default;
  };

  Node *m_head;
  Node *m_tail;
  size_t m_length;
};
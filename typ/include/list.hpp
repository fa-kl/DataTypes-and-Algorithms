/*****************************************************************************************
 * @file: list.hpp
 *
 * @brief: A linked list
 *
 * @details:  This file contains the implementation of a linked list template
 *class.
 *
 * @author: fakl
 * @date: October 2025
 *
 ****************************************************************************************/

#pragma once

#include <iostream>
#include <iterator>
#include <stdexcept>
#include <stdint.h>

/// @brief A linked list
/// @tparam data_t List data type
template <typename data_t> class List {

private:
  /// @brief A list node
  class Node {
  public:
    /// @brief The node's data
    data_t m_data;
    /// @brief The previous node in the list
    Node *m_prev;
    /// @brief The next node in the list
    Node *m_next;

    /// @brief Create a new node with no next and previous node
    /// @param data Data of the node
    Node(const data_t &data) : m_data(data), m_next(nullptr), m_prev(nullptr) {}

    /// @brief Create a new node
    /// @param data Data of the node
    /// @param prev Pointer to the previous node
    /// @param next Pointer to the next node
    Node(const data_t &data, Node *prev, Node *next)
        : m_data(data), m_prev(prev), m_next(next) {}

    ~Node() = default;
  };

  Node *m_head;
  Node *m_tail;
  std::size_t m_length;

public:
  /// @brief Create an empty list
  explicit List() : m_head(nullptr), m_tail(nullptr), m_length(0) {}

  /// @brief Create a list with one element
  /// @param first First element
  explicit List(const data_t &first)
      : m_head(new Node(first)), m_tail(nullptr), m_length(1) {
    m_tail = m_head;
  }

  /// @brief Create a new list with multiple elements
  /// @param elements List elements
  explicit List(const std::initializer_list<data_t> &elements)
      : m_head(nullptr), m_tail(nullptr), m_length(0) {
    for (const data_t &el : elements) {
      push_back(el);
    }
  }

  /// @brief Copy a list
  /// @param other List to be copied
  explicit List(const List<data_t> &other)
      : m_head(nullptr), m_tail(nullptr), m_length(0) {
    Node *current = other.m_head;
    while (current) {
      push_back(current->m_data);
      current = current->m_next;
    }
  }

  /// @brief Move a list
  /// @param other Source list
  explicit List(List<data_t> &&other) noexcept
      : m_head(other.m_head), m_tail(other.m_tail), m_length(other.m_length) {
    other.m_head = nullptr;
    other.m_tail = nullptr;
    other.m_length = 0;
  }

  /// @brief Delete a linked list
  ~List() {
    while (m_head) {
      Node *tmp = m_head;
      m_head = m_head->m_next;
      delete tmp;
    }
  }

  /// @brief Get an element based on its index from a list
  /// @param index Zero-based index of the element
  /// @return The respective element
  data_t operator[](std::size_t index) const {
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

  /// @brief Get an element based on its index from a list
  /// @param index Zero-based index of the element
  /// @return A reference to the respective element
  data_t &operator[](std::size_t index) {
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

  /// @brief Get the number of elements in the list
  /// @return The list length
  std::size_t length(void) const { return m_length; }

  /// @brief Add a new element to the front of a the list
  /// @param data Element to add
  void push_front(const data_t &data) {
    if (m_length == 0) {
      m_head = new Node(data);
      m_tail = m_head;
    } else {
      m_head->m_prev = new Node(data, nullptr, m_head);
      m_head = m_head->m_prev;
    }
    m_length++;
  }

  /// @brief Push a new element to the back of the list
  /// @param data Element to add
  void push_back(const data_t &data) {
    if (m_length == 0) {
      m_head = new Node(data);
      m_tail = m_head;
    } else {
      m_tail->m_next = new Node(data, m_tail, nullptr);
      m_tail = m_tail->m_next;
    }
    m_length++;
  }

  /// @brief Remove and get the element at the front of the list
  /// @return The element at the front
  data_t pop_front(void) {
    if (m_length == 0) {
      throw std::runtime_error("Cannot pop from an empty list");
    }
    data_t tmp = m_head->m_data;
    Node *old_head = m_head;
    m_head = m_head->m_next;
    delete old_head;
    m_length--;
    if (m_length == 0) {
      m_tail = nullptr;
    } else {
      m_head->m_prev = nullptr;
    }
    return tmp;
  }

  /// @brief Remove and get the element at the back of the list
  /// @return The element at the back
  data_t pop_back(void) {
    if (m_length == 0) {
      throw std::runtime_error("Cannot pop from an empty list");
    }
    data_t tmp = m_tail->m_data;
    Node *old_tail = m_tail;
    m_tail = m_tail->m_prev;
    delete old_tail;
    m_length--;
    if (m_length == 0) {
      m_head = nullptr;
    } else {
      m_tail->m_next = nullptr;
    }
    return tmp;
  }

  /// @brief Insert an element into the list
  /// @param index Zero-based index to insert the element at
  /// @param data Element to insert into the list
  void insert(std::size_t index, const data_t &data) {
    if (index > m_length) {
      throw std::out_of_range("Invalid index");
    }
    Node *new_node = new Node(data);
    if (index == 0) {
      new_node->m_next = m_head;
      if (m_head) {
        m_head->m_prev = new_node;
      }
      m_head = new_node;
      if (m_length == 0) {
        m_tail = m_head;
      }
    } else if (index == m_length) {
      new_node->m_prev = m_tail;
      if (m_tail) {
        m_tail->m_next = new_node;
      }
      m_tail = new_node;
    } else {
      Node *tmp = m_head;
      for (std::size_t i = 0; i < index - 1; ++i) {
        tmp = tmp->m_next;
      }
      new_node->m_next = tmp->m_next;
      new_node->m_prev = tmp;
      tmp->m_next->m_prev = new_node;
      tmp->m_next = new_node;
    }
    m_length++;
  }

  /// @brief Print the list to the standard output stream
  void print(void) const {
    std::cout << "[";
    Node *tmp = m_head;
    while (tmp) {
      std::cout << tmp->m_data;
      tmp = tmp->m_next;
      if (tmp) {
        std::cout << " ";
      }
    }
    std::cout << "] - length = " << length() << std::endl;
  }

  /// @brief Iterator for List
  class Iterator {

  private:
    Node *m_ptr;
    friend class List;

  public:
    using iterator_category = std::bidirectional_iterator_tag;
    using value_type = data_t;
    using difference_type = std::ptrdiff_t;
    using pointer = data_t *;
    using reference = data_t &;

    Iterator(Node *ptr = nullptr) : m_ptr(ptr) {}

    reference operator*() const { return m_ptr->m_data; }
    pointer operator->() const { return &(m_ptr->m_data); }

    Iterator &operator++() {
      if (m_ptr)
        m_ptr = m_ptr->m_next;
      return *this;
    }

    Iterator operator++(int) {
      Iterator tmp = *this;
      ++(*this);
      return tmp;
    }

    Iterator &operator--() {
      if (m_ptr) {
        m_ptr = m_ptr->m_prev;
      } else {
        throw std::out_of_range(
            "Cannot decrement iterator past the beginning of the list");
      }
      return *this;
    }

    Iterator operator--(int) {
      Iterator tmp = *this;
      --(*this);
      return tmp;
    }

    bool operator==(const Iterator &other) const {
      return m_ptr == other.m_ptr;
    }
    bool operator!=(const Iterator &other) const {
      return m_ptr != other.m_ptr;
    }
  };

  /// @brief Constant iterator for List
  class ConstIterator {
  public:
    using iterator_category = std::bidirectional_iterator_tag;
    using value_type = const data_t;
    using difference_type = std::ptrdiff_t;
    using pointer = const data_t *;
    using reference = const data_t &;

    ConstIterator(const Node *ptr = nullptr) : m_ptr(ptr) {}
    ConstIterator(const Iterator &it) : m_ptr(it.m_ptr) {} // conversion

    reference operator*() const { return m_ptr->m_data; }
    pointer operator->() const { return &(m_ptr->m_data); }

    ConstIterator &operator++() {
      if (m_ptr)
        m_ptr = m_ptr->m_next;
      return *this;
    }
    ConstIterator operator++(int) {
      ConstIterator tmp = *this;
      ++(*this);
      return tmp;
    }
    ConstIterator &operator--() {
      if (m_ptr)
        m_ptr = m_ptr->m_prev;
      return *this;
    }
    ConstIterator operator--(int) {
      ConstIterator tmp = *this;
      --(*this);
      return tmp;
    }

    bool operator==(const ConstIterator &other) const {
      return m_ptr == other.m_ptr;
    }
    bool operator!=(const ConstIterator &other) const {
      return m_ptr != other.m_ptr;
    }

  private:
    const Node *m_ptr;
    friend class List;
  };

  Iterator begin() { return Iterator(m_head); }
  Iterator end() { return Iterator(nullptr); }

  ConstIterator begin() const { return ConstIterator(m_head); }
  ConstIterator end() const { return ConstIterator(nullptr); }

  ConstIterator cbegin() const { return ConstIterator(m_head); }
  ConstIterator cend() const { return ConstIterator(nullptr); }
};
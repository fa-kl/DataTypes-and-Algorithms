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
  List(const List<data_t> &other)
      : m_head(nullptr), m_tail(nullptr), m_length(0) {
    for (auto &el : other) {
      push_back(el);
    }
  }

  /// @brief Move a list
  /// @param other Source list
  List(List<data_t> &&other) noexcept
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
    if (m_length == 0) {
      throw std::runtime_error("Cannot get an element from an empty list");
    }
    if (index >= m_length) {
      throw std::out_of_range("Invalid index");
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
    if (m_length == 0) {
      throw std::runtime_error("Cannot get an element from an empty list");
    }
    if (index >= m_length) {
      throw std::out_of_range("Invalid index");
    }
    Node *tmp = m_head;
    while (index) {
      tmp = tmp->m_next;
      index--;
    }
    return tmp->m_data;
  }

  /// @brief Copy a list
  /// @param other List to be copied
  /// @return A copy of the other list
  List &operator=(const List &other) {
    if (this == &other) {
      return *this;
    }
    clear();
    for (auto &el : other) {
      push_back(el);
    }
    return *this;
  }

  /// @brief Move a list
  /// @param other Source list
  /// @return The moved list
  List &operator=(List &&other) noexcept {
    if (this == &other) {
      return *this;
    }
    clear();
    m_head = other.m_head;
    m_tail = other.m_tail;
    m_length = other.m_length;
    other.m_head = nullptr;
    other.m_tail = nullptr;
    other.m_length = 0;
    return *this;
  }

  /// @brief Get the number of elements in the list
  /// @return The list length
  std::size_t length(void) const { return m_length; }

  /// @brief Check whether the list is empty
  /// @return True if the list is empty
  bool isEmpty(void) const { return m_length == 0; }

  /// @brief Iterator for List
  class Iterator {

  private:
    Node *m_node;
    friend class List;

  public:
    using iterator_category = std::bidirectional_iterator_tag;
    using value_type = data_t;
    using difference_type = std::ptrdiff_t;
    using pointer = data_t *;
    using reference = data_t &;

    Iterator(Node *ptr = nullptr) : m_node(ptr) {}

    reference operator*() const { return m_node->m_data; }
    pointer operator->() const { return &(m_node->m_data); }

    Iterator &operator++() {
      if (m_node)
        m_node = m_node->m_next;
      return *this;
    }

    Iterator operator++(int) {
      Iterator tmp = *this;
      ++(*this);
      return tmp;
    }

    Iterator &operator--() {
      if (m_node) {
        m_node = m_node->m_prev;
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
      return m_node == other.m_node;
    }
    bool operator!=(const Iterator &other) const {
      return m_node != other.m_node;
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

    ConstIterator(const Node *ptr = nullptr) : m_node(ptr) {}
    ConstIterator(const Iterator &it) : m_node(it.m_node) {} // conversion

    reference operator*() const { return m_node->m_data; }
    pointer operator->() const { return &(m_node->m_data); }

    ConstIterator &operator++() {
      if (m_node)
        m_node = m_node->m_next;
      return *this;
    }
    ConstIterator operator++(int) {
      ConstIterator tmp = *this;
      ++(*this);
      return tmp;
    }
    ConstIterator &operator--() {
      if (m_node)
        m_node = m_node->m_prev;
      return *this;
    }
    ConstIterator operator--(int) {
      ConstIterator tmp = *this;
      --(*this);
      return tmp;
    }

    bool operator==(const ConstIterator &other) const {
      return m_node == other.m_node;
    }
    bool operator!=(const ConstIterator &other) const {
      return m_node != other.m_node;
    }

  private:
    const Node *m_node;
    friend class List;
  };

  Iterator begin() { return Iterator(m_head); }
  Iterator end() { return Iterator(nullptr); }

  ConstIterator begin() const { return ConstIterator(m_head); }
  ConstIterator end() const { return ConstIterator(nullptr); }

  ConstIterator cbegin() const { return ConstIterator(m_head); }
  ConstIterator cend() const { return ConstIterator(nullptr); }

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

  /// @brief Remove a list element based on its index
  /// @param index Index of the element to be removed
  void remove(std::size_t index) {
    if (index >= m_length) {
      throw std::out_of_range("Invalid index");
    }
    Node *tmp = m_head;
    for (size_t i = 0; i < index; ++i) {
      tmp = tmp->m_next;
    }
    if (m_length == 1) {
      delete tmp;
      m_head = m_tail = nullptr;
    } else if (tmp == m_head) {
      m_head = tmp->m_next;
      m_head->m_prev = nullptr;
      delete tmp;
    } else if (tmp == m_tail) {
      m_tail = tmp->m_prev;
      m_tail->m_next = nullptr;
      delete tmp;
    } else {
      tmp->m_prev->m_next = tmp->m_next;
      tmp->m_next->m_prev = tmp->m_prev;
      delete tmp;
    }
    m_length--;
  }

  /// @brief Remove a list element based on its index
  /// @param pos Iterator of the element to be removed
  Iterator remove(Iterator &pos) {
    if (pos.m_node == nullptr) {
      throw std::out_of_range("Cannot remove end() iterator");
    }
    Node *tmp = pos.m_node;
    Iterator next = Iterator(tmp->m_next);
    if (m_length == 1) {
      m_head = m_tail = nullptr;
    } else if (tmp == m_head) {
      m_head = tmp->m_next;
      m_head->m_prev = nullptr;
    } else if (tmp == m_tail) {
      m_tail = tmp->m_prev;
      m_tail->m_next = nullptr;
    } else {
      tmp->m_prev->m_next = tmp->m_next;
      tmp->m_next->m_prev = tmp->m_prev;
    }
    delete tmp;
    m_length--;
    return next;
  }

  /// @brief Delete all list elements
  void clear(void) {
    Node *current = m_head;
    while (current) {
      Node *next = current->m_next;
      delete current;
      current = next;
    }
    m_head = m_tail = nullptr;
    m_length = 0;
  }

  /// @brief Find an element in the list
  /// @param element Element to be found
  /// @return Pointer to the element if it was found, null pointer otherwise
  data_t *find(const data_t &element) {
    for (data_t &el : *this) {
      if (el == element) {
        return &el;
      }
    }
    return nullptr;
  }

  /// @brief Check whether an element is in the list
  /// @param element Element to be checked
  /// @return True if the element is in the list
  bool contains(const data_t &element) const {
    for (auto &el : *this) {
      if (el == element) {
        return true;
      }
    }
    return false;
  }

  /// @brief Create a reversed copy of the list
  /// @return Reversed copy
  List reverse(void) const {
    List reversed_list(*this);
    std::swap(reversed_list.m_head, reversed_list.m_tail);
    for (Iterator it = reversed_list.begin(); it != reversed_list.end(); ++it) {
      std::swap(it.m_node->m_next, it.m_node->m_prev);
    }
    return reversed_list;
  }

  /// @brief Create a copy of the list that contains only unique elements
  /// @return Copy of the list with only unique elements
  List unique(void) const {
    List unique_elements;
    for (auto &el : *this) {
      if (!unique_elements.contains(el)) {
        unique_elements.push_back(el);
      }
    }
    return unique_elements;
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
};
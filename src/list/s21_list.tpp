#ifndef S21_LIST_TPP
#define S21_LIST_TPP

#include <limits>
#include <stdexcept>
#define S21_LIST_TPP_CONTEXT
#include "s21_list.h"
#undef S21_LIST_TPP_CONTEXT

namespace s21 {
template <typename T>
list<T>::iterator::iterator(NODE* node) : it(node){};

template <typename T>
T& list<T>::iterator::operator*() {
  return it->data;
};

template <typename T>
T* list<T>::iterator::operator->() {
  return &(it->data);
};

template <typename T>
typename list<T>::iterator& list<T>::iterator::operator++() {
  if (it) it = it->next;
  return *this;
}

template <typename T>
typename list<T>::iterator list<T>::iterator::operator++(int) {
  iterator temp = *this;
  if (it) ++(*this);
  return temp;
}

template <typename T>
typename list<T>::iterator& list<T>::iterator::operator--() {
  if (it) it = it->prev;
  return *this;
}

template <typename T>
typename list<T>::iterator list<T>::iterator::operator--(int) {
  iterator temp = *this;
  if (it) --(*this);
  return temp;
}

template <typename T>
typename list<T>::iterator list<T>::begin() {
  return iterator(head);
}

template <typename T>
typename list<T>::iterator list<T>::end() {
  return iterator(nullptr);
}

template <typename T>
typename list<T>::const_iterator list<T>::begin() const {
  return const_iterator(head);
}

template <typename T>
typename list<T>::const_iterator list<T>::end() const {
  return const_iterator(nullptr);
}

template <typename T>
bool list<T>::iterator::operator==(
    const typename list<T>::iterator& other) const {
  return it == other.it;
}

template <typename T>
bool list<T>::iterator::operator!=(
    const typename list<T>::iterator& other) const {
  return it != other.it;
}

template <typename T>
list<T>::const_iterator::const_iterator(NODE* node) : it(node){};

template <typename T>
const T& list<T>::const_iterator::operator*() const {
  return it->data;
};

template <typename T>
const T* list<T>::const_iterator::operator->() const {
  return &(it->data);
};

template <typename T>
typename list<T>::const_iterator& list<T>::const_iterator::operator++() {
  if (it) it = it->next;
  return *this;
}

template <typename T>
typename list<T>::const_iterator list<T>::const_iterator::operator++(int) {
  const_iterator temp = *this;
  if (it) ++(*this);
  return temp;
}

template <typename T>
typename list<T>::const_iterator& list<T>::const_iterator::operator--() {
  if (it) it = it->prev;
  return *this;
}

template <typename T>
typename list<T>::const_iterator list<T>::const_iterator::operator--(int) {
  const_iterator temp = *this;
  if (it) --(*this);
  return temp;
}

template <typename T>
bool list<T>::const_iterator::operator==(
    const typename list<T>::const_iterator& other) const {
  return it == other.it;
}

template <typename T>
bool list<T>::const_iterator::operator!=(
    const typename list<T>::const_iterator& other) const {
  return it != other.it;
}

template <typename T>
typename list<T>::const_reference list<T>::front() const {
  if (head == nullptr){
    throw std::out_of_range("list::front(): list is empty");
  }
  return head->data;
}

template <typename T>
typename list<T>::const_reference list<T>::back() const {
  if (tail == nullptr){
    throw std::out_of_range("list::back(): list is empty");
  }
  return tail->data;
}

template <typename T>
bool list<T>::empty() {
  return head == nullptr;
}

template <typename T>
typename list<T>::size_type list<T>::size() {
  return size_list;
}


template <typename T>
typename list<T>::size_type list<T>::max_size() {
  return std::numeric_limits<size_type>::max() / sizeof(NODE);
}

template <typename T>
list<T>::list() : head(nullptr), tail(nullptr), size_list(0){};

template <typename T>
list<T>::list(size_type n) : head(nullptr), tail(nullptr), size_list(0) {
  for (size_type i = 0; i < n; i++) push_back(T());
}

template <typename T>
list<T>::list(std::initializer_list<value_type> const& items) : list() {
  for (const auto& x : items) {
    push_back(x);
  }
}

template <typename T>
list<T>::list(const list& l) : list() {
  for (auto x = l.begin(); x != l.end(); x++) {
    push_back(*x);
  }
}

template <typename T>
list<T>::list(list&& l) noexcept
    : head(l.head), tail(l.tail), size_list(l.size_list) {
  l.head = nullptr;
  l.tail = nullptr;
  l.size_list = 0;
}

template <typename T>
list<T>& list<T>::operator=(list&& l) noexcept {
  if (this != &l) {
    clear();
    head = l.head;
    tail = l.tail;
    size_list = l.size_list;
    l.head = nullptr;
    l.tail = nullptr;
    l.size_list = 0;
  }
  return *this;
}

template <typename T>
list<T>::~list() {
  clear();
}

template <typename T>
void list<T>::clear() {
  NODE* cur = head;
  while (cur) {
    NODE* next = cur->next;
    delete cur;
    cur = next;
  }
  head = nullptr;
  tail = nullptr;
  size_list = 0;
}
}

#endif  // S21_LIST_TPP
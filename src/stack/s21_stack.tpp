#ifndef S21_STACK_TPP_
#define S21_STACK_TPP_

#define S21_STACK_TPP_CONTEXT
#include "s21_stack.h"
#undef S21_STACK_TPP_CONTEXT

namespace s21 {

template <typename T>
s21::stack<T>::stack() : head_(nullptr), size_(0) {}

template <typename T>
s21::stack<T>::stack(std::initializer_list<value_type> const &items)
    : head_(nullptr), size_(0) {
  for (const auto &item : items) {
    push(item);
  }
}

template <typename T>
s21::stack<T>::stack(const stack &s) : head_(nullptr), size_(0) {
  CopyFrom(s);
}

template <typename T>
s21::stack<T>::stack(stack &&s) noexcept : head_(s.head_), size_(s.size_) {
  s.head_ = nullptr;
  s.size_ = 0;
}

template <typename T>
s21::stack<T>::~stack() {
  Free();
}

template <typename T>
s21::stack<T> &s21::stack<T>::operator=(stack &&s) noexcept {
  if (this != &s) {
    Free();
    head_ = s.head_;
    size_ = s.size_;
    s.head_ = nullptr;
    s.size_ = 0;
  }
  return *this;
}

template <typename T>
typename s21::stack<T>::const_reference s21::stack<T>::top() const {
  if (empty()) {
    throw std::out_of_range("Stack is empty");
  }
  return head_->value;
}

template <typename T>
bool s21::stack<T>::empty() const {
  return size_ == 0;
}

template <typename T>
typename s21::stack<T>::size_type s21::stack<T>::size() const {
  return size_;
}

template <typename T>
void s21::stack<T>::push(const_reference value) {
  head_ = new Node(value, head_);
  ++size_;
}

template <typename T>
void s21::stack<T>::pop() {
  if (empty()) {
    throw std::out_of_range("Stack is empty");
  }
  Node *temp = head_;
  head_ = head_->next;
  delete temp;
  --size_;
}

template <typename T>
void s21::stack<T>::swap(stack &other) noexcept {
  std::swap(head_, other.head_);
  std::swap(size_, other.size_);
}

template <typename T>
void s21::stack<T>::Free() {
  while (!empty()) {
    pop();
  }
}

template <typename T>
void s21::stack<T>::CopyFrom(const stack &other) {
  if (!other.head_) return;

  Node *current_other = other.head_;
  head_ = new Node(current_other->value);
  Node *current_this = head_;
  size_ = 1;

  try {
    current_other = current_other->next;
    while (current_other) {
      current_this->next = new Node(current_other->value);
      current_this = current_this->next;
      current_other = current_other->next;
      ++size_;
    }
  } catch (...) {
    Free();
    throw;
  }
}

template <typename T>
template <typename... Args>
void s21::stack<T>::insert_many_back(Args &&...args) {
  (push(std::forward<Args>(args)), ...);
}

}  // namespace s21

#endif  // S21_STACK_TPP_

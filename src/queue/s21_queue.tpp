#ifndef S21_QUEUE_TPP
#define S21_QUEUE_TPP

#define S21_QUEUE_TPP_CONTEXT
#include "s21_queue.h"
#undef S21_QUEUE_TPP_CONTEXT

namespace s21 {

template <typename T>
s21::queue<T>::queue() : head_(nullptr), tail_(nullptr), size_(0) {}

template <typename T>
s21::queue<T>::queue(std::initializer_list<value_type> const &items) : queue() {
  for (const auto &item : items) {
    push(item);
  }
}

template <typename T>
s21::queue<T>::queue(const queue &q) : queue() {
  Node *current = q.head_;
  while (current != nullptr) {
    push(current->data);
    current = current->next;
  }
}

template <typename T>
s21::queue<T>::queue(queue &&q)
    : head_(q.head_), tail_(q.tail_), size_(q.size_) {
  q.head_ = nullptr;
  q.tail_ = nullptr;
  q.size_ = 0;
}

template <typename T>
s21::queue<T>::~queue() {
  clear();
}

template <typename T>
s21::queue<T> &s21::queue<T>::operator=(queue &&q) {
  if (this != &q) {
    clear();
    head_ = q.head_;
    tail_ = q.tail_;
    size_ = q.size_;

    q.head_ = nullptr;
    q.tail_ = nullptr;
    q.size_ = 0;
  }
  return *this;
}

template <typename T>
typename s21::queue<T>::const_reference s21::queue<T>::front() const {
  if (empty()) {
    throw std::out_of_range("queue is empty");
  }
  return head_->data;
}

template <typename T>
typename s21::queue<T>::const_reference s21::queue<T>::back() const {
  if (empty()) {
    throw std::out_of_range("queue is empty");
  }
  return tail_->data;
}

template <typename T>
bool s21::queue<T>::empty() const {
  return size_ == 0;
}

template <typename T>
typename s21::queue<T>::size_type s21::queue<T>::size() const {
  return size_;
}

template <typename T>
void s21::queue<T>::push(const_reference value) {
  Node *new_node = new Node(value);
  if (empty()) {
    head_ = new_node;
    tail_ = new_node;
  } else {
    tail_->next = new_node;
    tail_ = new_node;
  }
  size_++;
}

template <typename T>
void s21::queue<T>::pop() {
  if (empty()) {
    throw std::out_of_range("queue is empty");
  }
  Node *temp = head_;
  head_ = head_->next;
  delete temp;
  size_--;

  if (empty()) {
    tail_ = nullptr;
  }
}

template <typename T>
void s21::queue<T>::swap(queue &other) {
  std::swap(head_, other.head_);
  std::swap(tail_, other.tail_);
  std::swap(size_, other.size_);
}

template <typename T>
void s21::queue<T>::clear() {
  while (!empty()) {
    pop();
  }
}

template <typename T>
template <typename... Args>
void s21::queue<T>::insert_many_back(Args &&...args) {
  (push(std::forward<Args>(args)), ...);
}

}  // namespace s21

#endif  // S21_QUEUE_TPP

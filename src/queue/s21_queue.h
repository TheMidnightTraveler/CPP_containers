#ifndef S21_QUEUE_H_
#define S21_QUEUE_H_

#include <initializer_list>
#include <stdexcept>
#include <utility>
#include <cstddef>

namespace s21 {

template <typename T>
class queue {
 public:
  using value_type = T;
  using reference = T &;
  using const_reference = const T &;
  using size_type = std::size_t;

  queue() : head_(nullptr), tail_(nullptr), size_(0) {}

  queue(std::initializer_list<value_type> const &items) : queue() {
    for (const auto &item : items) {
      push(item);
    }
  }

  queue(const queue &q) : queue() {
    Node *current = q.head_;
    while (current) {
      push(current->value);
      current = current->next;
    }
  }

  queue(queue &&q) noexcept : head_(q.head_), tail_(q.tail_), size_(q.size_) {
    q.head_ = nullptr;
    q.tail_ = nullptr;
    q.size_ = 0;
  }

  ~queue() {
    while (!empty()) {
      pop();
    }
  }

  queue &operator=(queue &&q) noexcept {
    if (this != &q) {
      while (!empty()) {
        pop();
      }
      head_ = q.head_;
      tail_ = q.tail_;
      size_ = q.size_;
      
      q.head_ = nullptr;
      q.tail_ = nullptr;
      q.size_ = 0;
    }
    return *this;
  }

  const_reference front() {
    if (empty()) {
      throw std::out_of_range("queue is empty");
    }
    return head_->value;
  }

  const_reference back() {
    if (empty()) {
      throw std::out_of_range("queue is empty");
    }
    return tail_->value;
  }

  bool empty() const {
    return size_ == 0;
  }

  size_type size() const {
    return size_;
  }

  void push(const_reference value) {
    Node *new_node = new Node(value);
    if (empty()) {
      head_ = new_node;
      tail_ = new_node;
    } else {
      tail_->next = new_node;
      tail_ = new_node;
    }
    ++size_;
  }

  void pop() {
    if (empty()) {
      throw std::out_of_range("queue is empty");
    }
    Node *temp = head_;
    head_ = head_->next;
    delete temp;
    --size_;
    if (empty()) {
      tail_ = nullptr;
    }
  }

  void swap(queue &other) noexcept {
    std::swap(head_, other.head_);
    std::swap(tail_, other.tail_);
    std::swap(size_, other.size_);
  }

 private:
  struct Node {
    value_type value;
    Node *next;
    explicit Node(const_reference val) : value(val), next(nullptr) {}
  };

  Node *head_;
  Node *tail_;
  size_type size_;
};

}  // namespace s21

#endif  // S21_QUEUE_H_

#ifndef S21_STACK_H_
#define S21_STACK_H_

#include <cstddef>
#include <initializer_list>
#include <stdexcept>
#include <utility>

namespace s21 {

template <typename T>
class stack {
 public:
  using value_type = T;
  using reference = T &;
  using const_reference = const T &;
  using size_type = std::size_t;

  stack();
  stack(std::initializer_list<value_type> const &items);
  stack(const stack &s);
  stack(stack &&s) noexcept;
  ~stack();

  stack &operator=(stack &&s) noexcept;

  const_reference top() const;
  bool empty() const;
  size_type size() const;

  void push(const_reference value);
  void pop();
  void swap(stack &other) noexcept;

  template <typename... Args>
  void insert_many_back(Args &&...args);

 private:
  struct Node {
    value_type value;
    Node *next;
    Node(const_reference val, Node *next_node = nullptr)
        : value(val), next(next_node) {}
  };

  Node *head_;
  size_type size_;

  void Free();
  void CopyFrom(const stack &other);
};

}  // namespace s21

#include "s21_stack.tpp"

#endif  // S21_STACK_H_

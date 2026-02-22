#ifndef S21_ARRAY_H
#define S21_ARRAY_H

#include <iostream>

namespace s21 {

template <typename T, size_t N>
class array {
 public:
  using value_type = T;
  using reference = T &;
  using const_reference = const T &;
  using iterator = T *;
  using const_iterator = const T *;
  using size_type = size_t;

  array(){};  // TODO: контроль на нулевой и отрицательный размер массива
  array(std::initializer_list<value_type> const &list) {
    for (auto i = 0, p = list.begin(); p < list.end(); i++, p++) array_[i] = *p;
  }
  array(const array &a) {
    for (size_t i = 0; i < array_Len; i++) array_[i] = a.array_[i];
  }
  array(array &&a) { *this = std::move(a); }
  ~array(){};

  array<T, N> operator=(array &&a);

  reference at(size_type pos) {
    if (pos >= array_Len) throw std::out_of_range("Invalid index");
    return *(array_ + pos);
  }
  reference operator[](size_type pos) { return *(array_ + pos); }
  const_reference front() { return *array_; }
  const_reference back() { return *(array_ + array_Len - 1); }
  iterator data() { return array_; }

  iterator begin() { return array_; }
  iterator end() { return array_ + array_Len; }
  // const_iterator begin() { return const array_; }
  // const_iterator end() { return const (array_ + array_Len); }

  bool empty() { return array_Len == 0; }
  size_type size() { return array_Len; }
  size_type max_size() { return array_Len; }

  void swap(array &other);
  void fill(const_reference value) {
    for (size_type i = 0; i < array_Len; i++) array_[i] = value;
  }

 private:
  size_type array_Len = N;
  value_type array_[N];
};

#include "s21_array.tpp"

}  // namespace s21

#endif

#ifndef S21_ARRAY_H
#define S21_ARRAY_H

#include <iostream>

namespace s21 {

template <typename T, size_t N>
class array {
  using value_type = T;
  using reference = T &;
  using const_reference = const T &;
  using iterator = T *;
  using const_iterator = const T *;
  using size_type = size_t;

 private:
  size_type arrayLen_ = N;
  value_type *array_ = new value_type[N];

 public:
  array() {}  // TODO: контроль на отрицательный размер массива

  array(std::initializer_list<value_type> const &list) {
    auto p = list.begin();
    size_type i = 0;
    for (; i < arrayLen_ && p < list.end(); i++, p++) array_[i] = *p;
    for (; i < arrayLen_; i++) array_[i] = value_type{};
  }

  array(const array &a) { *this = a; }

  array(array &&a) noexcept { *this = std::move(a); }

  ~array() { delete[] array_; }

  array &operator=(const array &a) {
    size_type i = 0;
    for (; i < arrayLen_ && i < a.arrayLen_; i++) array_[i] = a.array_[i];
    for (; i < arrayLen_; i++) array_[i] = value_type{};
    return *this;
  }

  array &operator=(array &&a) noexcept {
    delete[] array_;
    array_ = std::exchange(a.array_, nullptr);
    arrayLen_ = std::exchange(a.arrayLen_, 0);
    return *this;
  }

  reference at(size_type pos) {
    if (pos >= arrayLen_) throw std::out_of_range("Index is out of range");
    return *(array_ + pos);
  }

  reference operator[](size_type pos) { return *(array_ + pos); }
  const_reference front() { return *array_; }
  const_reference back() { return *(array_ + arrayLen_ - 1); }
  iterator data() { return array_; }

  iterator begin() { return array_; }
  iterator end() { return array_ + arrayLen_; }
  const_iterator cbegin() const { return array_; }
  const_iterator cend() const { return (array_ + arrayLen_); }

  bool empty() { return arrayLen_ == 0; }
  size_type size() { return arrayLen_; }
  size_type max_size() { return arrayLen_; }

  void swap(array &other) { std::swap(array_, other.array_); }
  void fill(const_reference value) {
    for (size_type i = 0; i < arrayLen_; i++) array_[i] = value;
  }
};

template <typename T>
class array<T, 0> {
  using value_type = T;
  using reference = T &;
  using const_reference = const T &;
  using iterator = T *;
  using const_iterator = const T *;
  using size_type = size_t;

 public:
  reference at(size_type) { throw std::out_of_range("Index is out of range"); }
  const_reference front() const { throw std::invalid_argument("Empty Array"); }
  const_reference back() const { throw std::invalid_argument("Empty Array"); }
  iterator data() { return nullptr; }
  iterator begin() { return nullptr; }
  iterator end() { return nullptr; }
  const_iterator cbegin() const { return nullptr; }
  const_iterator cend() const { return nullptr; }
  size_type size() { return 0; }
  size_type max_size() { return 0; }
  bool empty() { return true; }
  void swap(array &) {}
  void fill(const_reference) {}
};

}  // namespace s21

#endif

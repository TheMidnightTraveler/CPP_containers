#ifndef S21_VECTOR_TPP_CONTEXT
#define S21_VECTOR_TPP_CONTEXT

#include <stdexcept>
#define S21_VECTOR_TPP_CONTEXT
#include "s21_vector.h"
#undef S21_VECTOR_TPP_CONTEXT

namespace s21 {

template <typename T>
vector<T>::iterator::iterator(T *ptr) : it(ptr){};

template <typename T>
T& vector<T>::iterator::operator*() {
  return *it;
}

template <typename T>
T* vector<T>::iterator::operator->() {
  return it;
}

template <typename T>
typename vector<T>::iterator& vector<T>::iterator::operator++() {
  ++it;
  return *this;
}

template <typename T>
typename vector<T>::iterator vector<T>::iterator::operator++(int) {
  iterator temp = *this;
  ++(*this);
  return temp;
}

template <typename T>
typename vector<T>::iterator& vector<T>::iterator::operator--() {
  --it;
  return *this;
}

template <typename T>
typename vector<T>::iterator vector<T>::iterator::operator--(int) {
  iterator temp = *this;
  --(*this);
  return temp;
}

template <typename T>
bool vector<T>::iterator::operator==(const typename vector<T>::iterator& other) const {
  return it == other.it;
}

template <typename T>
bool vector<T>::iterator::operator!=(const typename vector<T>::iterator& other) const {
  return it != other.it;
}

template <typename T>
vector<T>::const_iterator::const_iterator(const T *ptr) : it(ptr){};

template <typename T>
vector<T>::const_iterator::const_iterator(const iterator& other) : it(other.it){};

template <typename T>
const T& vector<T>::const_iterator::operator*() const {
  return *it;
}

template <typename T>
const T* vector<T>::const_iterator::operator->() const {
  return it;
}

template <typename T>
typename vector<T>::const_iterator& vector<T>::const_iterator::operator++() {
  ++it;
  return *this;
}

template <typename T>
typename vector<T>::const_iterator vector<T>::const_iterator::operator++(int) {
  const_iterator temp = *this;
  ++(*this);
  return temp;
}

template <typename T>
typename vector<T>::const_iterator& vector<T>::const_iterator::operator--() {
  --it;
  return *this;
}

template <typename T>
typename vector<T>::const_iterator vector<T>::const_iterator::operator--(int) {
  const_iterator temp = *this;
  --(*this);
  return temp;
}

template <typename T>
bool vector<T>::const_iterator::operator==(
    const typename vector<T>::const_iterator& other) const {
  return it == other.it;
}

template <typename T>
bool vector<T>::const_iterator::operator!=(
    const typename vector<T>::const_iterator& other) const {
  return it != other.it;
}

template <typename T>
typename vector<T>::iterator vector<T>::begin() {
  return iterator(data_vector);
}

template <typename T>
typename vector<T>::iterator vector<T>::end() {
  return iterator(data_vector ? data_vector + size_vector : nullptr);
}

template <typename T>
typename vector<T>::const_iterator vector<T>::begin() const {
  return const_iterator(data_vector);
}

template <typename T>
typename vector<T>::const_iterator vector<T>::end() const {
  return const_iterator(data_vector ? data_vector + size_vector : nullptr);
}

template <typename T>
vector<T>::vector() : data_vector(nullptr), size_vector(0), capacity_vector(0) {};

template <typename T>
vector<T>::vector(size_type n) : data_vector(n ? new T[n]() : nullptr), size_vector(n), capacity_vector(n) {};

template <typename T>
vector<T>::vector(std::initializer_list<value_type> const &items) : vector() {
    for (const auto &x : items) push_back(x);
};

template <typename T>
vector<T>::vector(const vector &v) : vector() {
    for (auto x = v.begin(); x != v.end(); x++) push_back(*x);
};

template <typename T>
vector<T>::vector(vector &&v) noexcept : data_vector(v.data_vector), size_vector(v.size_vector), capacity_vector(v.capacity_vector) {
   v.data_vector = nullptr;
   v.size_vector = 0;
   v.capacity_vector = 0;
};

template <typename T>
vector<T>& vector<T>::operator=(vector&& v) noexcept {
  if (this != &v) {
    clear();
    data_vector = v.data_vector;
    size_vector = v.size_vector;
    capacity_vector = v.capacity_vector;
    v.data_vector = nullptr;
    v.size_vector = 0;
    v.capacity_vector = 0;
  }
  return *this;
}

template <typename T>
vector<T>::~vector() {
  clear();
}

template <typename T>
typename vector<T>::reference vector<T>::at(size_type pos) {
    if (pos >= size()) throw std::out_of_range("vector::at(): pos is out of range");
    return data_vector[pos];
}

template <typename T>
typename vector<T>::reference vector<T>::operator[](size_type pos) {
    return data_vector[pos];
}

template <typename T>
typename vector<T>::const_reference vector<T>::front() const {
  if (size_vector == 0) throw std::out_of_range("vector::front(): vector is empty");
  return data_vector[0];
}

template <typename T>
typename vector<T>::const_reference vector<T>::back() const {
  if (size_vector == 0) throw std::out_of_range("vector::back(): vector is empty");
  return data_vector[size_vector - 1];
}

template <typename T>
T* vector<T>::data() {
  return data_vector;
}

template <typename T>
void vector<T>::clear() {
  delete[] data_vector;
  data_vector = nullptr;
  size_vector = 0;
  capacity_vector = 0;
}

}  // namespace s21

#endif  // S21_VECTOR_TPP_CONTEXT
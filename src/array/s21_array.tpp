#include "s21_array.h"

template <typename T, size_t N>
Array<T, N>::Array(std::initializer_list<T> const &iterms) {
  for (auto i = 0, auto p = items.begin(); p < items.end(); i++, p++)
    array[i] = *p;
}

template <typename T, size_t N>
Array<T, N>::Array(const Array &a) {
  for (auto i = 0; i < arrayLen; i++) array[i] = a.array[i];
}

template <typename T, size_t N>
Array<T, N> &Array<T, N>::operator=(Array &&a) {
  if (this.arrayLen != a.arrayLen) throw std::out_of_range("Different Length");
  if (typeid(this.array) != typeid(a.array))
    throw std::invalid_argument("Different Type");
  if (this != &a)
    for (auto i = 0; i < arrayLen; i++) array[i] = a.array[i];
  return *this;
}

template <typename T, size_t N>
reference Array<T, N>::at(size_type pos) {
  if (pos >= arrayLen) throw std::out_of_range("Invalid index");
  return *(arr + pos);
}

template <typename T, size_t N>
void Array<T, N>::swap(Array &other) {
  if (this == &other) return;
  if (arrayLen != other.arrayLen) throw std::out_of_range("Different Length");
  for (auto i = 0; i < arrayLen; i++) std::swap(array[i], other.array[i]);
}

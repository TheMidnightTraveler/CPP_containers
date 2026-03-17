#ifndef S21_VECTOR_TPP_CONTEXT
#define S21_VECTOR_TPP_CONTEXT

#include <limits>     // std::numeric_limits
#include <stdexcept>  // std::out_of_range, std::length_error
#include <utility>    // std::forward
#define S21_VECTOR_TPP_CONTEXT
#include "s21_vector.h"
#undef S21_VECTOR_TPP_CONTEXT

namespace s21 {

template <typename T>
vector<T>::iterator::iterator(T *ptr) : it(ptr){};

template <typename T>
vector<T>::iterator::iterator(const T *ptr) : it(const_cast<T *>(ptr)){};

template <typename T>
T &vector<T>::iterator::operator*() {
  return *it;
}

template <typename T>
T *vector<T>::iterator::operator->() {
  return it;
}

template <typename T>
typename vector<T>::iterator &vector<T>::iterator::operator++() {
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
typename vector<T>::iterator &vector<T>::iterator::operator--() {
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
bool vector<T>::iterator::operator==(
    const typename vector<T>::iterator &other) const {
  return it == other.it;
}

template <typename T>
bool vector<T>::iterator::operator!=(
    const typename vector<T>::iterator &other) const {
  return it != other.it;
}

template <typename T>
vector<T>::const_iterator::const_iterator(const T *ptr) : it(ptr){};

template <typename T>
vector<T>::const_iterator::const_iterator(const iterator &other)
    : it(other.it){};

template <typename T>
const T &vector<T>::const_iterator::operator*() const {
  return *it;
}

template <typename T>
const T *vector<T>::const_iterator::operator->() const {
  return it;
}

template <typename T>
typename vector<T>::const_iterator &vector<T>::const_iterator::operator++() {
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
typename vector<T>::const_iterator &vector<T>::const_iterator::operator--() {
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
    const typename vector<T>::const_iterator &other) const {
  return it == other.it;
}

template <typename T>
bool vector<T>::const_iterator::operator!=(
    const typename vector<T>::const_iterator &other) const {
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
vector<T>::vector()
    : data_vector(nullptr), size_vector(0), capacity_vector(0){};

template <typename T>
vector<T>::vector(size_type n)
    : data_vector(n ? new T[n]() : nullptr),
      size_vector(n),
      capacity_vector(n){};

template <typename T>
vector<T>::vector(std::initializer_list<value_type> const &items) : vector() {
  for (const auto &x : items) push_back(x);
};

template <typename T>
vector<T>::vector(const vector &v) : vector() {
  for (auto x = v.begin(); x != v.end(); x++) push_back(*x);
};

template <typename T>
vector<T>::vector(vector &&v) noexcept
    : data_vector(v.data_vector),
      size_vector(v.size_vector),
      capacity_vector(v.capacity_vector) {
  v.data_vector = nullptr;
  v.size_vector = 0;
  v.capacity_vector = 0;
};

template <typename T>
vector<T> &vector<T>::operator=(vector &&v) noexcept {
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
  if (pos >= size())
    throw std::out_of_range("vector::at(): pos is out of range");
  return data_vector[pos];
}

template <typename T>
typename vector<T>::reference vector<T>::operator[](size_type pos) {
  return data_vector[pos];
}

template <typename T>
typename vector<T>::const_reference vector<T>::front() const {
  if (size_vector == 0)
    throw std::out_of_range("vector::front(): vector is empty");
  return data_vector[0];
}

template <typename T>
typename vector<T>::const_reference vector<T>::back() const {
  if (size_vector == 0)
    throw std::out_of_range("vector::back(): vector is empty");
  return data_vector[size_vector - 1];
}

template <typename T>
T *vector<T>::data() {
  return data_vector;
}

template <typename T>
bool vector<T>::empty() {
  return size() == 0;
}

template <typename T>
typename vector<T>::size_type vector<T>::size() {
  return size_vector;
}

template <typename T>
typename vector<T>::size_type vector<T>::max_size() {
  return std::numeric_limits<size_type>::max() / sizeof(value_type);
}

template <typename T>
void vector<T>::reserve(size_type size) {
  if (size > max_size())
    throw std::length_error("vector::reserve(): new capacity exceeds max_size");
  if (size <= capacity_vector) return;
  T *new_data = new T[size]();

  for (size_type i = 0; i < size_vector; i++) new_data[i] = data_vector[i];

  delete[] data_vector;
  data_vector = new_data;
  capacity_vector = size;
}

template <typename T>
typename vector<T>::size_type vector<T>::capacity() {
  return capacity_vector;
}

template <typename T>
void vector<T>::shrink_to_fit() {
  if (capacity_vector == size_vector) return;
  if (size_vector == 0) {
    clear();
    return;
  }

  T *new_data = new T[size_vector]();
  for (size_type i = 0; i < size_vector; i++) new_data[i] = data_vector[i];
  delete[] data_vector;
  data_vector = new_data;
  capacity_vector = size_vector;
}

template <typename T>
void vector<T>::clear() {
  delete[] data_vector;
  data_vector = nullptr;
  size_vector = 0;
  capacity_vector = 0;
}

template <typename T>
typename vector<T>::iterator vector<T>::insert(iterator pos,
                                               const_reference value) {
  // Проверяем, что позиция валидна: либо один из элементов, либо end().
  bool valid = (pos == end());
  size_type index = 0;

  // Если это не end(), ищем точное совпадение среди текущих итераторов.
  if (!valid) {
    for (iterator it = begin(); it != end(); it++, index++) {
      if (it == pos) {
        valid = true;
        break;
      }
    }
  } else {
    index = size_vector;
  }

  if (!valid)
    throw std::out_of_range("vector::insert(): iterator out of range");

  // Увеличиваем capacity заранее, чтобы сдвиг записывал в валидную память.
  if (size_vector == capacity_vector)
    reserve(capacity_vector == 0 ? 1 : capacity_vector * 2);

  // Сдвигаем хвост вправо на одну позицию.
  for (size_type i = size_vector; i > index; i--)
    data_vector[i] = data_vector[i - 1];

  // Вставляем новый элемент и увеличиваем размер.
  data_vector[index] = value;
  size_vector++;

  return iterator(data_vector + index);
}

template <typename T>
void vector<T>::erase(iterator pos) {
  // Ищем позицию удаления среди валидных элементов [begin, end).
  size_type index = 0;
  bool valid = false;
  for (iterator it = begin(); it != end(); it++, index++) {
    if (it == pos) {
      valid = true;
      break;
    }
  }

  if (!valid) throw std::out_of_range("vector::erase(): iterator out of range");

  // Сдвигаем элементы после удаляемого влево на одну позицию.
  while (index + 1 != size_vector) {
    data_vector[index] = data_vector[index + 1];
    index++;
  }

  // Логически уменьшаем размер контейнера.
  size_vector--;
}

template <typename T>
void vector<T>::push_back(const_reference value) {
  if (size_vector == capacity_vector)
    reserve(capacity_vector == 0 ? 1 : capacity_vector * 2);

  data_vector[size_vector] = value;
  ++size_vector;
}

template <typename T>
void vector<T>::pop_back() {
  if (size_vector == 0)
    throw std::out_of_range("vector::pop_back(): vector is empty");

  --size_vector;
}

template <typename T>
void vector<T>::swap(vector &other) {
  T *tmp_data = data_vector;
  data_vector = other.data_vector;
  other.data_vector = tmp_data;

  size_type tmp_size = size_vector;
  size_vector = other.size_vector;
  other.size_vector = tmp_size;

  size_type tmp_capacity = capacity_vector;
  capacity_vector = other.capacity_vector;
  other.capacity_vector = tmp_capacity;
}

template <typename T>
template <typename... Args>
typename vector<T>::iterator vector<T>::insert_many(const_iterator pos,
                                                    Args &&...args) {
  iterator original_pos(pos.it);

  if (sizeof...(Args) == 0) {
    return original_pos;
  }

  size_type index = 0;
  for (const_iterator it = begin(); it != pos; ++it) {
    ++index;
  }

  size_type first_index = index;

  value_type tmp[] = {value_type{std::forward<Args>(args)}...};

  for (size_type i = 0; i < sizeof...(Args); ++i) {
    insert(iterator(data_vector + index), tmp[i]);
    ++index;
  }

  return iterator(data_vector + first_index);
}

template <typename T>
template <typename... Args>
void vector<T>::insert_many_back(Args &&...args) {
  value_type tmp[] = {value_type{std::forward<Args>(args)}...};
  for (size_type i = 0; i < sizeof...(Args); ++i) {
    push_back(tmp[i]);
  }
}

}  // namespace s21

#endif  // S21_VECTOR_TPP_CONTEXT
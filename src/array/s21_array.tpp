template <typename T, size_t N>
array<T, N> &array<T, N>::operator=(const array<T, N> &a) {
  if (arrayLen_ != a.arrayLen_) throw std::out_of_range("Different Length");
  if (typeid(array_) != typeid(a.array_))
    throw std::invalid_argument("Different Type");
  if (this != &a)
    for (size_type i = 0; i < arrayLen_; i++) array_[i] = a.array_[i];
  return *this;
}

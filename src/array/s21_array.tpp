template <typename T, size_t N>
array<T, N> array<T, N>::operator=(array &&a) {
  if (array_Len != a.array_Len) throw std::out_of_range("Different Length");
  if (typeid(array_) != typeid(a.array_))
    throw std::invalid_argument("Different Type");
  if (this != &a)
    for (size_t i = 0; i < array_Len; i++) array_[i] = a.array_[i];
  return *this;
}

template <typename T, size_t N>
void array<T, N>::swap(array &other) {
  if (this == &other) return;
  if (array_Len != other.array_Len) throw std::out_of_range("Different Length");
  for (size_t i = 0; i < array_Len; i++) std::swap(array_[i], other.array_[i]);
}

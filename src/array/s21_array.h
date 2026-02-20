#ifndef S21_ARRAY_H
#define S21_ARRAY_H

template <typename T, size_t N>
class Array {
 public:
  using value_type = T;
  using reference = T &;
  using const_reference = const T &;
  using iterator = T *;
  using const_iterator = const T *;
  using size_type = size_t;

  Array(){};  // TODO: контроль на нулевой и отрицательный размер массива
  Array(std::initializer_list<value_type> const &items);
  Array(const array &a);
  Array(array &&a) { *this = std::move(a); }
  ~Array(){};

  Array<T, N> operator=(Array &&a);

  reference at(size_type pos);
  reference operator[](size_type pos) { return *(arr + pos); }
  const_reference front() { return *arr; }
  const_reference back() { return *(arr + arrayLen - 1); }
  iterator data() { return arr; }

  iterator begin() { return arr; }
  iterator end() { return arr + arrayLen - 1; }

  bool empty() { return arrayLen == 0; }
  size_type size() { return arrayLen; }
  size_type max_size() { return arrayLen; }

  void swap(array &other);
  void fill(const_reference value) {
    for (auto i = 0; i < arrayLen; i++) array[i] = value;
  }

 private:
  size_type arrayLen = N;
  value_type array[N];
};

#endif

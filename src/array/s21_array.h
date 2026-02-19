#ifndef S21_ARRAY_H
#define S21_ARRAY_H

template <typename T, size_t N>
class S21_array {
 public:
  using value_type = T;
  using reference = T &;
  using const_reference = const T &;
  using iterator = T *;
  using const_iterator = const T *;
  using size_type = size_t;

  S21_array();                                 |
  S21_array(std::initializer_list<value_type> const &items);
  S21_array(const array &a);
  S21_array(array &&a);
  ~S21_array();

  S21_array<T, N> operator=(S21_array &&a);

  reference at(size_type pos);
  reference operator[](size_type pos);
  const_reference front();
  const_reference back();
  iterator data();

  iterator begin();
  iterator end();

  bool empty();
  size_type size();
  size_type max_size();

  void swap(array& other);
  void fill(const_reference value);
};

#endif

#ifndef S21_VECTOR_H_CONTEXT
#define S21_VECTOR_H_CONTEXT

#include <cstddef>           // std::size_t
#include <initializer_list>  // std::initializer_list

namespace s21 {
template <typename T>
class vector {
 public:
  using value_type = T;
  using size_type = std::size_t;
  using reference = T &;
  using const_reference = const T &;

 private:
  T *data_vector;
  size_type size_vector;
  size_type capacity_vector;

 public:
  class iterator {
    friend class vector<T>;

   private:
    T *it;

   public:
    iterator(T *ptr = nullptr);
    iterator(const T *ptr);
    T &operator*();
    T *operator->();
    iterator &operator++();
    iterator operator++(int);
    iterator &operator--();
    iterator operator--(int);
    bool operator==(const iterator &other) const;
    bool operator!=(const iterator &other) const;
  };

  class const_iterator {
    friend class vector<T>;

   private:
    const T *it;

   public:
    const_iterator(const T *ptr = nullptr);
    const_iterator(const iterator &other);
    const T &operator*() const;
    const T *operator->() const;
    const_iterator &operator++();
    const_iterator operator++(int);
    const_iterator &operator--();
    const_iterator operator--(int);
    bool operator==(const const_iterator &other) const;
    bool operator!=(const const_iterator &other) const;
  };

  vector();
  vector(size_type n);
  vector(std::initializer_list<value_type> const &items);
  vector(const vector &v);
  vector(vector &&v) noexcept;
  vector &operator=(vector &&v) noexcept;
  ~vector();

  reference at(size_type pos);
  reference operator[](size_type pos);
  const_reference front() const;
  const_reference back() const;
  T *data();

  iterator begin();
  iterator end();

  const_iterator begin() const;
  const_iterator end() const;

  bool empty();
  size_type size();
  size_type max_size();
  void reserve(size_type size);
  size_type capacity();
  void shrink_to_fit();

  void clear();
  iterator insert(iterator pos, const_reference value);
  void erase(iterator pos);
  void push_back(const_reference value);
  void pop_back();
  void swap(vector &other);

  template <typename... Args>
  iterator insert_many(const_iterator pos, Args &&...args);

  template <typename... Args>
  void insert_many_back(Args &&...args);
};

}  // namespace s21
#ifndef S21_VECTOR_TPP_CONTEXT
#include "s21_vector.tpp"
#endif

#endif
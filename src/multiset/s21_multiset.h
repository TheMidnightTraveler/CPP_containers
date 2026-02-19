#ifndef S21_MULTISET_H
#define S21_MULTISET_H

template <typename Key>
class S21_Multiset {
 public:
  using key_type = Key;
  using value_type = Key;
  using reference = value_type &;
  using const_reference = const value_type &;
  using iterator = // internal class `MultisetIterator<T>` or `BinaryTree::iterator
  using const_iterator = // internal class `MultisetConstIterator<T>` or `BinaryTree::const_iterator
  using size_type = size_t;

  S21_Multiset();
  S21_Multiset(std::initializer_list<value_type> const &items);
  S21_Multiset(const S21_Multiset &ms);
  S21_Multiset(S21_Multiset &&ms);
  ~S21_Multiset();

  S21_Multiset<Key> operator=(S21_Multiset &&ms);

  iterator begin();
  iterator end();

  bool empty();
  size_type size();
  size_type max_size();

  void clear();
  iterator insert(const value_type& value);
  void erase(iterator pos);
  void swap(multiset& other);
  void merge(multiset& other);

  size_type count(const Key& key);
  iterator find(const Key& key);
  bool contains(const Key& key);
  std::pair<iterator,iterator> equal_range(const Key& key);
  iterator lower_bound(const Key& key);
  iterator upper_bound(const Key& key);
};

#endif

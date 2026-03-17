#ifndef S21_LIST_TPP_CONTEXT
#define S21_LIST_TPP_CONTEXT

#include <limits>     // std::numeric_limits
#include <stdexcept>  // std::out_of_range, std::length_error, std::logic_error
#include <utility>    // std::move, std::forward
#define S21_LIST_TPP_CONTEXT
#include "s21_list.h"
#undef S21_LIST_TPP_CONTEXT

namespace s21 {
template <typename T>
list<T>::iterator::iterator(NODE *node, list<T> *container)
    : it(node), owner(container){};

template <typename T>
T &list<T>::iterator::operator*() {
  return it->data;
};

template <typename T>
T *list<T>::iterator::operator->() {
  return &(it->data);
};

template <typename T>
typename list<T>::iterator &list<T>::iterator::operator++() {
  if (it) it = it->next;
  return *this;
}

template <typename T>
typename list<T>::iterator list<T>::iterator::operator++(int) {
  iterator temp = *this;
  if (it) ++(*this);
  return temp;
}

template <typename T>
typename list<T>::iterator &list<T>::iterator::operator--() {
  if (it) {
    it = it->prev;
  } else if (owner) {
    it = owner->tail;
  }
  return *this;
}

template <typename T>
typename list<T>::iterator list<T>::iterator::operator--(int) {
  iterator temp = *this;
  --(*this);
  return temp;
}

template <typename T>
typename list<T>::iterator list<T>::begin() {
  return iterator(head, this);
}

template <typename T>
typename list<T>::iterator list<T>::end() {
  return iterator(nullptr, this);
}

template <typename T>
typename list<T>::const_iterator list<T>::begin() const {
  return const_iterator(head, this);
}

template <typename T>
typename list<T>::const_iterator list<T>::end() const {
  return const_iterator(nullptr, this);
}

template <typename T>
bool list<T>::iterator::operator==(
    const typename list<T>::iterator &other) const {
  return it == other.it;
}

template <typename T>
bool list<T>::iterator::operator!=(
    const typename list<T>::iterator &other) const {
  return it != other.it;
}

template <typename T>
list<T>::const_iterator::const_iterator(NODE *node, const list<T> *container)
    : it(node), owner(container){};

template <typename T>
list<T>::const_iterator::const_iterator(const iterator &other)
    : it(other.it), owner(other.owner){};

template <typename T>
const T &list<T>::const_iterator::operator*() const {
  return it->data;
};

template <typename T>
const T *list<T>::const_iterator::operator->() const {
  return &(it->data);
};

template <typename T>
typename list<T>::const_iterator &list<T>::const_iterator::operator++() {
  if (it) it = it->next;
  return *this;
}

template <typename T>
typename list<T>::const_iterator list<T>::const_iterator::operator++(int) {
  const_iterator temp = *this;
  if (it) ++(*this);
  return temp;
}

template <typename T>
typename list<T>::const_iterator &list<T>::const_iterator::operator--() {
  if (it) {
    it = it->prev;
  } else if (owner) {
    it = owner->tail;
  }
  return *this;
}

template <typename T>
typename list<T>::const_iterator list<T>::const_iterator::operator--(int) {
  const_iterator temp = *this;
  --(*this);
  return temp;
}

template <typename T>
bool list<T>::const_iterator::operator==(
    const typename list<T>::const_iterator &other) const {
  return it == other.it;
}

template <typename T>
bool list<T>::const_iterator::operator!=(
    const typename list<T>::const_iterator &other) const {
  return it != other.it;
}

template <typename T>
typename list<T>::const_reference list<T>::front() const {
  if (head == nullptr) {
    throw std::out_of_range("list::front(): list is empty");
  }
  return head->data;
}

template <typename T>
typename list<T>::const_reference list<T>::back() const {
  if (tail == nullptr) {
    throw std::out_of_range("list::back(): list is empty");
  }
  return tail->data;
}

template <typename T>
bool list<T>::empty() {
  return head == nullptr;
}

template <typename T>
typename list<T>::size_type list<T>::size() {
  return size_list;
}

template <typename T>
typename list<T>::size_type list<T>::max_size() {
  return std::numeric_limits<size_type>::max() / sizeof(NODE);
}

template <typename T>
list<T>::list() : head(nullptr), tail(nullptr), size_list(0){};

template <typename T>
list<T>::list(size_type n) : head(nullptr), tail(nullptr), size_list(0) {
  for (size_type i = 0; i < n; i++) push_back(T());
}

template <typename T>
list<T>::list(std::initializer_list<value_type> const &items) : list() {
  for (const auto &x : items) {
    push_back(x);
  }
}

template <typename T>
list<T>::list(const list &l) : list() {
  for (auto x = l.begin(); x != l.end(); x++) {
    push_back(*x);
  }
}

template <typename T>
list<T>::list(list &&l) noexcept
    : head(l.head), tail(l.tail), size_list(l.size_list) {
  l.head = nullptr;
  l.tail = nullptr;
  l.size_list = 0;
}

template <typename T>
list<T> &list<T>::operator=(list &&l) noexcept {
  if (this != &l) {
    clear();
    head = l.head;
    tail = l.tail;
    size_list = l.size_list;
    l.head = nullptr;
    l.tail = nullptr;
    l.size_list = 0;
  }
  return *this;
}

template <typename T>
list<T>::~list() {
  clear();
}

template <typename T>
void list<T>::clear() {
  NODE *curr = head;
  while (curr) {
    NODE *next = curr->next;
    delete curr;
    curr = next;
  }
  head = nullptr;
  tail = nullptr;
  size_list = 0;
}

template <typename T>
typename list<T>::iterator list<T>::insert(iterator pos,
                                           const_reference value) {
  // Проверяется, не достигнут ли максимально допустимый размер списка.
  if (size_list >= max_size())
    throw std::length_error("list::insert(): max_size exceeded");

  // Создаётся новый узел с переданным значением.
  NODE *new_el = new NODE(value);

  // Обрабатывается вставка в пустой список.
  if (head == nullptr) {
    // Для пустого списка новый узел становится и головой, и хвостом.
    head = tail = new_el;
  } else {
    // Определяется текущий узел позиции вставки (nullptr при вставке в конец).
    NODE *curr = (pos == end()) ? nullptr : pos.it;
    // Определяется предыдущий узел относительно позиции вставки.
    NODE *prev = (curr == nullptr) ? tail : curr->prev;

    // Новый узел связывается с левым и правым соседями.
    new_el->prev = prev;
    new_el->next = curr;

    // Обновляется левая связь: либо next у предыдущего узла, либо head.
    if (prev)
      prev->next = new_el;
    else
      head = new_el;

    // Обновляется правая связь: либо prev у текущего узла, либо tail.
    if (curr)
      curr->prev = new_el;
    else
      tail = new_el;
  }

  // Увеличивается счётчик элементов после успешной вставки.
  size_list++;
  // Возвращается итератор на вставленный узел.
  return iterator(new_el, this);
}

template <typename T>
void list<T>::erase(iterator pos) {
  if (head == nullptr) throw std::out_of_range("list::erase(): list is empty");
  if (pos == end())
    throw std::logic_error("list::erase(): cannot erase end() iterator");
  NODE *curr = pos.it;
  NODE *prev = curr->prev;
  NODE *next = curr->next;

  if (prev)
    prev->next = next;
  else
    head = next;

  if (next)
    next->prev = prev;
  else
    tail = prev;

  delete curr;
  size_list--;
}

template <typename T>
void list<T>::push_back(const_reference value) {
  if (size_list >= max_size())
    throw std::length_error("list::push_back(): max_size exceeded");

  NODE *new_el = new NODE(value);

  if (head == nullptr) {
    head = tail = new_el;
  } else {
    tail->next = new_el;
    new_el->prev = tail;
    tail = new_el;
  }
  size_list++;
}

template <typename T>
void list<T>::pop_back() {
  if (head == nullptr)
    throw std::out_of_range("list::pop_back(): list is empty");

  NODE *old_tail = tail;
  if (head == tail) {
    head = tail = nullptr;
  } else {
    tail = old_tail->prev;
    tail->next = nullptr;
  }
  delete old_tail;
  size_list--;
}

template <typename T>
void list<T>::push_front(const_reference value) {
  if (size_list >= max_size())
    throw std::length_error("list::push_front(): max_size exceeded");

  NODE *new_el = new NODE(value);

  if (head == nullptr) {
    head = tail = new_el;
  } else {
    head->prev = new_el;
    new_el->next = head;
    head = new_el;
  }

  size_list++;
}

template <typename T>
void list<T>::pop_front() {
  if (head == nullptr)
    throw std::out_of_range("list::pop_front(): list is empty");

  NODE *old_head = head;
  if (head == tail) {
    head = tail = nullptr;
  } else {
    head = old_head->next;
    head->prev = nullptr;
  }
  delete old_head;
  size_list--;
}

template <typename T>
void list<T>::swap(list &other) {
  NODE *tmp_head = other.head;
  NODE *tmp_tail = other.tail;
  size_type tmp_size = other.size_list;
  other.head = this->head;
  other.tail = this->tail;
  other.size_list = this->size_list;
  this->head = tmp_head;
  this->tail = tmp_tail;
  this->size_list = tmp_size;
}

template <typename T>
void list<T>::merge(list &other) {
  if (this == &other || other.empty()) return;

  NODE *curr = head;

  while (other.head) {
    NODE *curr_other = other.head;
    other.head = curr_other->next;
    if (curr_other->next)
      curr_other->next->prev = nullptr;
    else
      other.tail = nullptr;

    curr_other->next = nullptr;
    curr_other->prev = nullptr;

    other.size_list--;

    while (curr != nullptr && curr->data <= curr_other->data) curr = curr->next;
    if (curr == nullptr) {
      curr_other->prev = tail;
      curr_other->next = nullptr;
      if (tail) {
        tail->next = curr_other;
        tail = curr_other;
      } else
        head = tail = curr_other;
    } else {
      NODE *prev = curr->prev;

      curr_other->next = curr;
      curr_other->prev = prev;

      curr->prev = curr_other;

      if (prev)
        prev->next = curr_other;
      else
        head = curr_other;
    }
    size_list++;
  }
}

template <typename T>
void list<T>::splice(const_iterator pos, list &other) {
  if (this == &other || other.empty()) return;

  NODE *curr = pos.it;

  while (other.head) {
    NODE *curr_other = other.head;
    other.head = curr_other->next;
    if (curr_other->next)
      curr_other->next->prev = nullptr;
    else
      other.tail = nullptr;

    curr_other->next = nullptr;
    curr_other->prev = nullptr;

    other.size_list--;

    if (curr == nullptr) {
      curr_other->prev = tail;
      curr_other->next = nullptr;
      if (tail) {
        tail->next = curr_other;
        tail = curr_other;
      } else
        head = tail = curr_other;
    } else {
      NODE *prev = curr->prev;

      curr_other->next = curr;
      curr_other->prev = prev;

      curr->prev = curr_other;

      if (prev)
        prev->next = curr_other;
      else
        head = curr_other;
    }
    size_list++;
  }
}

template <typename T>
void list<T>::splice(const_iterator pos, list &other, const_iterator first,
                     const_iterator last) {
  if (other.empty() || first == last) return;
  if (this == &other) return;

  NODE *first_node = first.it;
  NODE *after_last = last.it;
  if (first_node == nullptr) return;

  NODE *last_moved = (after_last != nullptr) ? after_last->prev : other.tail;
  NODE *before_first = first_node->prev;

  size_type moved = 0;
  for (NODE *n = first_node; n != after_last; n = n->next) {
    ++moved;
  }

  if (before_first)
    before_first->next = after_last;
  else
    other.head = after_last;

  if (after_last)
    after_last->prev = before_first;
  else
    other.tail = before_first;

  NODE *pos_node = pos.it;
  if (pos_node == nullptr) {
    if (tail) {
      tail->next = first_node;
      first_node->prev = tail;
    } else {
      head = first_node;
      first_node->prev = nullptr;
    }
    tail = last_moved;
    last_moved->next = nullptr;
  } else {
    NODE *before_pos = pos_node->prev;
    if (before_pos)
      before_pos->next = first_node;
    else
      head = first_node;

    first_node->prev = before_pos;
    last_moved->next = pos_node;
    pos_node->prev = last_moved;
  }

  size_list += moved;
  other.size_list -= moved;
}

template <typename T>
void list<T>::reverse() {
  if (head == nullptr || head == tail) return;

  NODE *curr = head;
  while (curr) {
    NODE *tmp = curr->next;
    curr->next = curr->prev;
    curr->prev = tmp;
    curr = tmp;
  }
  NODE *tmp = head;
  head = tail;
  tail = tmp;
}

template <typename T>
void list<T>::unique() {
  if (head == nullptr || head == tail) return;
  iterator curr = begin();
  iterator next = curr;
  next++;

  while (next != end()) {
    if (*curr == *next) {
      erase(next);
      next = curr;
      next++;
    } else {
      curr++;
      next++;
    }
  }
}

template <typename T>
void list<T>::sort() {
  if (size() <= 1) return;
  list<T> left;
  list<T> right;

  const list<T> &cleft = left;
  const list<T> &cright = right;
  const list<T> &cthis = *this;

  const_iterator left_end = cthis.begin();
  for (size_type steps = 0; steps != size() / 2; steps++) left_end++;

  left.splice(cleft.begin(), *this, cthis.begin(), left_end);
  right.splice(cright.begin(), *this, left_end, cthis.end());

  left.sort();
  right.sort();

  this->splice(cthis.begin(), left);
  this->merge(right);
}

template <typename T>
template <typename... Args>
typename list<T>::iterator list<T>::insert_many(const_iterator pos,
                                                Args &&...args) {
  iterator it(pos.it, this);
  iterator first = it;
  bool inserted = false;

  value_type tmp[] = {value_type{std::forward<Args>(args)}...};

  for (size_type i = 0; i < sizeof...(Args); i++) {
    iterator curr = insert(it, tmp[i]);
    if (!inserted) {
      first = curr;
      inserted = true;
    }
    it = curr;
    it++;
  }

  return inserted ? first : iterator(pos.it, this);
}

template <typename T>
template <typename... Args>
void list<T>::insert_many_back(Args &&...args) {
  (push_back(std::forward<Args>(args)), ...);
}

template <typename T>
template <typename... Args>
void list<T>::insert_many_front(Args &&...args) {
  (push_front(std::forward<Args>(args)), ...);
}

}  // namespace s21

#endif  // S21_LIST_TPP_CONTEXT
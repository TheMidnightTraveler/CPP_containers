#ifndef S21_REDBLACKTREE_TPP
#define S21_REDBLACKTREE_TPP

#define S21_REDBLACKTREE_TPP_CONTEXT
#include "RedBlackTree.h"
#undef S21_REDBLACKTREE_TPP_CONTEXT

template <typename Key, typename Value, typename KeyOfValue, typename Compare>
struct RedBlackTree<Key, Value, KeyOfValue, Compare>::Node {
  Value data;
  bool color;
  Node *left, *right;
  Node *parent;

  Node() : data(), color(RED), left(nullptr), right(nullptr), parent(nullptr) {}

  Node(const Value &data)
      : data(data),
        color(RED),
        left(nullptr),
        right(nullptr),
        parent(nullptr) {}
};

template <typename Key, typename Value, typename KeyOfValue, typename Compare>
RedBlackTree<Key, Value, KeyOfValue, Compare>::RedBlackTree()
    : isMulti_(false) {
  nil_ = new Node();
  nil_->color = BLACK;
  nil_->left = nil_;
  nil_->right = nil_;
  root_ = nil_;
}

template <typename Key, typename Value, typename KeyOfValue, typename Compare>
RedBlackTree<Key, Value, KeyOfValue, Compare>::RedBlackTree(const bool &isMulti)
    : RedBlackTree() {
  isMulti_ = isMulti;
}

template <typename Key, typename Value, typename KeyOfValue, typename Compare>
RedBlackTree<Key, Value, KeyOfValue, Compare>::RedBlackTree(
    const RedBlackTree &other)
    : RedBlackTree() {
  root_ = copy_tree(other.root_, other.nil_, nullptr);
}

template <typename Key, typename Value, typename KeyOfValue, typename Compare>
RedBlackTree<Key, Value, KeyOfValue, Compare>::RedBlackTree(
    RedBlackTree &&other)
    : RedBlackTree() {
  swap(other);
}

template <typename Key, typename Value, typename KeyOfValue, typename Compare>
RedBlackTree<Key, Value, KeyOfValue, Compare>::~RedBlackTree() {
  clear();
  delete nil_;
}

template <typename Key, typename Value, typename KeyOfValue, typename Compare>
auto RedBlackTree<Key, Value, KeyOfValue, Compare>::operator=(
    const RedBlackTree &other) -> RedBlackTree & {
  if (this != &other) {
    clear();
    root_ = copy_tree(other.root_, other.nil_, nullptr);
  }

  return *this;
}

template <typename Key, typename Value, typename KeyOfValue, typename Compare>
auto RedBlackTree<Key, Value, KeyOfValue, Compare>::operator=(
    RedBlackTree &&other) -> RedBlackTree & {
  swap(other);
  return *this;
}

template <typename Key, typename Value, typename KeyOfValue, typename Compare>
auto RedBlackTree<Key, Value, KeyOfValue, Compare>::insert(const Value &data)
    -> std::pair<iterator, bool> {
  Node *parent = nullptr;
  Node *current = root_;
  while (current != nil_) {
    parent = current;

    if (comp_(key_of_value_(data), key_of_value_(current->data)))
      current = current->left;
    else if (isMulti_ ||
             comp_(key_of_value_(current->data), key_of_value_(data)))
      current = current->right;
    else
      return {iterator(current, this), false};
  }

  Node *new_node = new Node(data);
  new_node->left = new_node->right = nil_;
  new_node->parent = parent;
  if (parent == nullptr) {
    root_ = new_node;
    root_->color = BLACK;
  } else if (comp_(key_of_value_(new_node->data), key_of_value_(parent->data)))
    parent->left = new_node;
  else
    parent->right = new_node;

  fix_insert(new_node);
  ++size_;
  return {iterator(new_node, this), true};
}

template <typename Key, typename Value, typename KeyOfValue, typename Compare>
auto RedBlackTree<Key, Value, KeyOfValue, Compare>::find(const Key &key)
    -> iterator {
  Node *current = root_;

  while (current != nil_) {
    if (comp_(key, key_of_value_(current->data)))
      current = current->left;
    else if (comp_(key_of_value_(current->data), key))
      current = current->right;
    else
      return iterator(current, this);
  }

  return end();
}

template <typename Key, typename Value, typename KeyOfValue, typename Compare>
void RedBlackTree<Key, Value, KeyOfValue, Compare>::erase(iterator pos) {
  Node *x = nil_;
  Node *y = pos.node_;
  bool y_original_color = y->color;

  if (pos.node_->left == nil_) {
    x = pos.node_->right;
    transplant(pos.node_, pos.node_->right);
  } else if (pos.node_->right == nil_) {
    x = pos.node_->left;
    transplant(pos.node_, pos.node_->left);
  } else {
    y = minimum(pos.node_->right);
    y_original_color = y->color;
    x = y->right;

    if (y->parent == pos.node_)
      x->parent = y;
    else {
      transplant(y, y->right);
      y->right = pos.node_->right;
      y->right->parent = y;
    }

    transplant(pos.node_, y);
    y->left = pos.node_->left;
    y->left->parent = y;
    y->color = pos.node_->color;
  }

  if (y_original_color == BLACK) fix_erase(x);
  --size_;
  delete pos.node_;
}

template <typename Key, typename Value, typename KeyOfValue, typename Compare>
void RedBlackTree<Key, Value, KeyOfValue, Compare>::clear() {
  if (root_ != nil_) {
    free_node(root_);
    root_ = nil_;
    size_ = 0;
  }
}

template <typename Key, typename Value, typename KeyOfValue, typename Compare>
auto RedBlackTree<Key, Value, KeyOfValue, Compare>::getRoot() -> Node * {
  return root_;
}

template <typename Key, typename Value, typename KeyOfValue, typename Compare>
void RedBlackTree<Key, Value, KeyOfValue, Compare>::LeftRotate(Node *x) {
  Node *y = x->right;
  x->right = y->left;

  if (y->left != nil_) y->left->parent = x;

  y->parent = x->parent;

  if (x->parent == nullptr)
    root_ = y;
  else if (x == x->parent->left)
    x->parent->left = y;
  else
    x->parent->right = y;

  y->left = x;
  x->parent = y;
}

template <typename Key, typename Value, typename KeyOfValue, typename Compare>
void RedBlackTree<Key, Value, KeyOfValue, Compare>::RightRotate(Node *x) {
  Node *y = x->left;
  x->left = y->right;

  if (y->right != nil_) y->right->parent = x;

  y->parent = x->parent;

  if (x->parent == nullptr)
    root_ = y;
  else if (x == x->parent->right)
    x->parent->right = y;
  else
    x->parent->left = y;

  y->right = x;
  x->parent = y;
}

template <typename Key, typename Value, typename KeyOfValue, typename Compare>
auto RedBlackTree<Key, Value, KeyOfValue, Compare>::minimum(Node *node) const
    -> Node * {
  while (node->left != nil_) node = node->left;
  return node;
}

template <typename Key, typename Value, typename KeyOfValue, typename Compare>
void RedBlackTree<Key, Value, KeyOfValue, Compare>::transplant(Node *u,
                                                               Node *v) {
  if (u->parent == nullptr)
    root_ = v;
  else if (u == u->parent->left)
    u->parent->left = v;
  else
    u->parent->right = v;

  v->parent = u->parent;
}

template <typename Key, typename Value, typename KeyOfValue, typename Compare>
auto RedBlackTree<Key, Value, KeyOfValue, Compare>::copy_tree(Node *n,
                                                              Node *nil,
                                                              Node *parent)
    -> Node * {
  if (n == nil) return nil_;

  Node *new_n = new Node(n->data);
  new_n->color = n->color;
  new_n->parent = parent;
  ++size_;

  new_n->left = copy_tree(n->left, nil, new_n);
  new_n->right = copy_tree(n->right, nil, new_n);

  return new_n;
}

template <typename Key, typename Value, typename KeyOfValue, typename Compare>
void RedBlackTree<Key, Value, KeyOfValue, Compare>::swap(RedBlackTree &other) {
  std::swap(root_, other.root_);
  std::swap(nil_, other.nil_);
  std::swap(comp_, other.comp_);
  std::swap(key_of_value_, other.key_of_value_);
  std::swap(isMulti_, other.isMulti_);
  std::swap(size_, other.size_);
}

template <typename Key, typename Value, typename KeyOfValue, typename Compare>
void RedBlackTree<Key, Value, KeyOfValue, Compare>::fix_insert(Node *n) {
  while (n->parent && n->parent->color == RED) {
    Node *uncle = nullptr;
    if (n->parent == n->parent->parent->left) {
      uncle = n->parent->parent->right;
      if (uncle->color == RED) {
        n->parent->color = BLACK;
        uncle->color = BLACK;
        n->parent->parent->color = RED;
        n = n->parent->parent;
      } else {
        if (n == n->parent->right) {
          n = n->parent;
          LeftRotate(n);
        }
        n->parent->color = BLACK;
        n->parent->parent->color = RED;
        RightRotate(n->parent->parent);
      }
    } else {
      uncle = n->parent->parent->left;
      if (uncle->color == RED) {
        n->parent->color = BLACK;
        uncle->color = BLACK;
        n->parent->parent->color = RED;
        n = n->parent->parent;
      } else {
        if (n == n->parent->left) {
          n = n->parent;
          RightRotate(n);
        }
        n->parent->color = BLACK;
        n->parent->parent->color = RED;
        LeftRotate(n->parent->parent);
      }
    }

    root_->color = BLACK;
  }
}

template <typename Key, typename Value, typename KeyOfValue, typename Compare>
void RedBlackTree<Key, Value, KeyOfValue, Compare>::fix_erase(Node *n) {
  while (n != root_ && n->color == BLACK) {
    Node *sibling = nullptr;
    if (n == n->parent->left) {
      sibling = n->parent->right;

      if (sibling->color == RED) {
        sibling->color = BLACK;
        n->parent->color = RED;
        LeftRotate(n->parent);
        sibling = n->parent->right;
      }

      if (sibling->left->color == BLACK && sibling->right->color == BLACK) {
        sibling->color = RED;
        n = n->parent;
      } else {
        if (sibling->right->color == BLACK) {
          sibling->left->color = BLACK;
          sibling->color = RED;
          RightRotate(sibling);
          sibling = n->parent->right;
        }

        sibling->color = n->parent->color;
        n->parent->color = BLACK;
        sibling->right->color = BLACK;
        LeftRotate(n->parent);
        n = root_;
      }
    } else {
      sibling = n->parent->left;

      if (sibling->color == RED) {
        sibling->color = BLACK;
        n->parent->color = RED;
        RightRotate(n->parent);
        sibling = n->parent->left;
      }

      if (sibling->right->color == BLACK && sibling->left->color == BLACK) {
        sibling->color = RED;
        n = n->parent;
      } else {
        if (sibling->left->color == BLACK) {
          sibling->right->color = BLACK;
          sibling->color = RED;
          LeftRotate(sibling);
          sibling = n->parent->left;
        }

        sibling->color = n->parent->color;
        n->parent->color = BLACK;
        sibling->left->color = BLACK;
        RightRotate(n->parent);
        n = root_;
      }
    }
  }
  n->color = BLACK;
}

template <typename Key, typename Value, typename KeyOfValue, typename Compare>
void RedBlackTree<Key, Value, KeyOfValue, Compare>::free_node(Node *n) {
  if (n == nil_) return;

  free_node(n->left);
  free_node(n->right);
  delete n;
}

template <typename Key, typename Value, typename KeyOfValue, typename Compare>
template <typename T, bool IsConst>
class RedBlackTree<Key, Value, KeyOfValue, Compare>::Iterator {
 private:
  Node *node_;
  const RedBlackTree *tree;
  friend class RedBlackTree;

 public:
  using value_type = T;
  using reference =
      std::conditional_t<IsConst, const value_type &, value_type &>;
  using pointer = std::conditional_t<IsConst, const value_type *, value_type *>;

  Iterator() : node_(nullptr), tree(nullptr) {}
  Iterator(Node *n, const RedBlackTree *t) : node_(n), tree(t) {}
  Iterator(const Iterator<value_type, false> &other)
      : node_(other.node_), tree(other.tree) {}

  reference operator*() const { return node_->data; }
  pointer operator->() const { return &node_->data; }
  Iterator &operator=(const Iterator &) = default;

  bool operator==(const Iterator &other) const { return node_ == other.node_; }
  bool operator!=(const Iterator &other) const { return node_ != other.node_; }

  Iterator &operator++() {
    if (node_ == tree->nil_) return *this;

    if (node_->right != tree->nil_) {
      node_ = node_->right;
      while (node_->left != tree->nil_) node_ = node_->left;
    } else {
      Node *parent = node_->parent;
      while (parent && node_ == parent->right) {
        node_ = parent;
        parent = parent->parent;
      }
      node_ = (parent ? parent : tree->nil_);
    }

    return *this;
  }

  Iterator operator++(int) {
    Iterator tmp = *this;
    ++(*this);
    return tmp;
  }

  Iterator &operator--() {
    if (node_ == tree->nil_) {
      node_ = tree->root_;
      while (node_->right != tree->nil_) node_ = node_->right;
      return *this;
    }

    if (node_->left != tree->nil_) {
      node_ = node_->left;
      while (node_->right != tree->nil_) node_ = node_->right;
    } else {
      Node *parent = node_->parent;
      while (parent && node_ == parent->left) {
        node_ = parent;
        parent = parent->parent;
      }
      node_ = (parent ? parent : tree->nil_);
    }
    return *this;
  }

  Iterator operator--(int) {
    Iterator tmp = *this;
    --(*this);
    return tmp;
  }
};

template <typename Key, typename Value, typename KeyOfValue, typename Compare>
auto RedBlackTree<Key, Value, KeyOfValue, Compare>::begin() -> iterator {
  Node *current = root_;
  if (current == nil_) return end();

  while (current->left != nil_) current = current->left;

  return iterator(current, this);
}

template <typename Key, typename Value, typename KeyOfValue, typename Compare>
auto RedBlackTree<Key, Value, KeyOfValue, Compare>::end() -> iterator {
  return iterator(nil_, this);
}

template <typename Key, typename Value, typename KeyOfValue, typename Compare>
auto RedBlackTree<Key, Value, KeyOfValue, Compare>::begin() const
    -> const_iterator {
  Node *current = root_;
  if (current == nil_) return end();

  while (current->left != nil_) current = current->left;

  return const_iterator(current, this);
}

template <typename Key, typename Value, typename KeyOfValue, typename Compare>
auto RedBlackTree<Key, Value, KeyOfValue, Compare>::end() const
    -> const_iterator {
  return const_iterator(nil_, this);
}

template <typename Key, typename Value, typename KeyOfValue, typename Compare>
auto RedBlackTree<Key, Value, KeyOfValue, Compare>::cbegin() const
    -> const_iterator {
  return begin();
}

template <typename Key, typename Value, typename KeyOfValue, typename Compare>
auto RedBlackTree<Key, Value, KeyOfValue, Compare>::cend() const
    -> const_iterator {
  return end();
}

template <typename Key, typename Value, typename KeyOfValue, typename Compare>
template <typename... Args>
auto RedBlackTree<Key, Value, KeyOfValue, Compare>::insert_many(Args &&...args)
    -> std::vector<std::pair<iterator, bool>> {
  std::vector<std::pair<iterator, bool>> results;
  (results.push_back(insert(args)), ...);
  return results;
}

#endif  // S21_REDBLACKTREE_TPP

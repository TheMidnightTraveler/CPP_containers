#include "RedBlackTree.h"

template <typename Key, typename Value, typename KeyOfValue, typename Compare>
RedBlackTree<Key, Value, KeyOfValue, Compare>::RedBlackTree() {
  nil_ = new Node();
  nil_->color = BLACK;
  nil_->left = nil_;
  nil_->right = nil_;
  root_ = nil_;
}

template <typename Key, typename Value, typename KeyOfValue, typename Compare>
auto RedBlackTree<Key, Value, KeyOfValue, Compare>::insert(const Value& data)
    -> std::pair<iterator, bool> {
  Node* new_node = new Node(data);
  new_node->left = new_node->right = nil_;

  Node* parent = nullptr;
  Node* current = root_;
  while (current != nil_) {
    parent = current;

    if (comp_(key_of_value_(new_node->data), key_of_value_(current->data)))
      current = current->left;
    else if (comp_(key_of_value_(current->data), key_of_value_(new_node->data)))
      current = current->right;
    else
      return {iterator(current), false};
  }

  new_node->parent = parent;
  if (parent == nullptr) {
    root_ = new_node;
    root_->color = BLACK;
  } else if (comp_(key_of_value_(new_node->data), key_of_value_(parent->data)))
    parent->left = new_node;
  else
    parent->right = new_node;

  fix_insert(new_node);
  return {iterator(new_node), true};
};

template <typename Key, typename Value, typename KeyOfValue, typename Compare>
auto RedBlackTree<Key, Value, KeyOfValue, Compare>::getRoot() -> Node* {
  return root_;
}

template <typename Key, typename Value, typename KeyOfValue, typename Compare>
void RedBlackTree<Key, Value, KeyOfValue, Compare>::LeftRotate(Node* x) {
  Node* y = x->right;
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
void RedBlackTree<Key, Value, KeyOfValue, Compare>::RightRotate(Node* x) {
  Node* y = x->left;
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
void RedBlackTree<Key, Value, KeyOfValue, Compare>::fix_insert(Node* n) {
  while (n->parent && n->parent->color == RED) {
    Node* uncle = nullptr;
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
auto RedBlackTree<Key, Value, KeyOfValue, Compare>::begin() -> iterator {
  Node* current = root_;
  if (current == nil_) return end();

  while (current->left != nil_) current = current->left;

  return iterator(current, this);
}

template <typename Key, typename Value, typename KeyOfValue, typename Compare>
auto RedBlackTree<Key, Value, KeyOfValue, Compare>::end() -> iterator {
  return iterator(nil_, this);
}
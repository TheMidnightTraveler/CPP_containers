#ifndef REDBLACKTREE_H
#define REDBLACKTREE_H

#include <functional>
#define BLACK 0
#define RED 1

template <typename Key, typename Value, typename KeyOfValue,
          typename Compare = std::less<Key>>
class RedBlackTree {
 private:
  struct Node {
    Value data;
    bool color;
    Node *left, *right;
    Node* parent;

    Node()
        : data(), color(RED), left(nullptr), right(nullptr), parent(nullptr) {}

    Node(const Value& data)
        : data(data),
          color(RED),
          left(nullptr),
          right(nullptr),
          parent(nullptr) {}
  };

  Node* root_;
  Node* nil_;

  KeyOfValue key_of_value_;
  Compare comp_;

  void LeftRotate(Node* x);
  void RightRotate(Node* x);
  void fix_insert(Node* n);

 public:
  struct iterator {
    Node* node;
    const RedBlackTree* tree;

    iterator(Node* n = nullptr, const RedBlackTree* t = nullptr)
        : node(n), tree(t) {}

    Value& operator*() { return node->data; }
    Value* operator->() { return &node->data; }
    bool operator==(const iterator& other) const { return node == other.node; }
    bool operator!=(const iterator& other) const { return node != other.node; }

    iterator& operator++() {
      if (node == tree->nil_) return *this;

      if (node->right != tree->nil_) {
        node = node->right;
        while (node->left != tree->nil_) node = node->left;
      } else {
        Node* parent = node->parent;
        while (parent && node == parent->right) {
          node = parent;
          parent = parent->parent;
        }
        node = (parent ? parent : tree->nil_);
      }

      return *this;
    }
  };

  RedBlackTree();

  std::pair<iterator, bool> insert(const Value& data);

  Node* getRoot();

  iterator begin();
  iterator end();
};

#include "RedBlackTree.tpp"

#endif  // REDBLACKTREE_H
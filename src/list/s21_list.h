#ifndef S21_LIST_H
#define S21_LIST_H

#include <iostream>

namespace s21 {
template <typename T>

class list {
    private:
        struct NODE {
            T data;
            NODE *next;
            NODE *prev;
            NODE(const T& value) : data(value), next(nullptr), prev(nullptr) {};
        };
        NODE *head;
        NODE *tail;
        size_t size_list;
    
    public: 
        using value_type = T;
        using size_type = std::size_t;
        using reference = T&;
        using const_reference = const T&;

        class iterator {
            private:
                NODE *it;
            public:
                iterator(NODE *node = nullptr) : it(node) {};
                T& operator*() {return it->data;};
                iterator& operator++() {
                    if (it) it = it->next;
                    return *this;
                }
                iterator operator++(int) {
                    iterator temp = *this;
                    if (it) ++(*this);
                    return temp;
                }
                iterator& operator--() {
                    if (it) it = it->prev;
                    return *this;
                }
                iterator operator--(int) {
                    iterator temp = *this;
                    if (it) --(*this);
                    return temp;
                }
        };

        list();
        list(size_type n);
        list(std::initializer_list<value_type> const &items);
        list(const list &l);
        list(list &&l) noexcept;
        ~list();

        iterator begin();
        iterator end();

        void push_back(const_reference value);
        size_t size();

};
}


#endif
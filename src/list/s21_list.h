#ifndef S21_LIST_H
#define S21_LIST_H

#include "s21_list.tpp"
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
    
    public: 
        using size_type = std::size_t;

        list() : head(nullptr), tail(nullptr) {};
        list(size_type n) : head(nullptr), tail(nullptr) {
            for (size_type i = 0; i < n; i++) s21_push_back(T());
        };
        ~list();
};
}


#endif
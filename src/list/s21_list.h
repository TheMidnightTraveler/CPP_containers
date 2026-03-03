#ifndef S21_LIST_H
#define S21_LIST_H

#include <cstddef>
#include <initializer_list>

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
            friend class list<T>;
            private:
                NODE *it;
            public:
                iterator(NODE *node = nullptr);
                T& operator*();
                T* operator->();
                iterator& operator++();
                iterator operator++(int);
                iterator& operator--();
                iterator operator--(int);
                bool operator==(const iterator& other) const;
                bool operator!=(const iterator& other) const;
        };

        class const_iterator {
            friend class list<T>;
            private:
                NODE *it;
            public:
                const_iterator(NODE *node = nullptr);
                const T& operator*() const;
                const T* operator->() const;
                const_iterator& operator++();
                const_iterator operator++(int);
                const_iterator& operator--();
                const_iterator operator--(int);
                bool operator==(const const_iterator& other) const;
                bool operator!=(const const_iterator& other) const;
        };

        list();
        list(size_type n);
        list(std::initializer_list<value_type> const &items);
        list(const list &l);
        list(list &&l) noexcept;
        list& operator=(list &&l) noexcept;
        ~list();

        iterator begin();
        iterator end();

        const_iterator begin() const;
        const_iterator end() const;

        const_reference front() const;
        const_reference back() const;

        bool empty();
        size_type size();
        size_type max_size();

        void clear();
        iterator insert(iterator pos, const_reference value);
        void erase(iterator pos);
        void push_back(const_reference value);
        void pop_back();
        void push_front(const_reference value);
        void pop_front();
        void swap(list& other);
        void merge(list& other);
        void splice(const_iterator pos, list& other);
        void splice(const_iterator pos, list& other, const_iterator first, const_iterator last);
        void reverse();
        void unique();
        void sort();

};

}
#ifndef S21_LIST_TPP_CONTEXT
#include "s21_list.tpp"
#endif

#endif
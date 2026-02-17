#include "s21_list.h"

namespace s21 {
    template <typename T>
    list<T>::list() : head(nullptr), tail(nullptr) {};

    template <typename T>
    list<T>::list(size_type n) : head(nullptr), tail(nullptr) {
            for (size_type i = 0; i < n; i++) push_back(T());
    };

    template <typename T>
    list<T>::list(std::initializer_list<value_type> const &items) : list() {
        for (const auto &x : items) {
            push_back(x);
        }
    }

    template <typename T>
    list<T>::list(const list &l) : list() {
        for (auto x = l.begin(); x != l.end(); x++) {
            push_back(x);
        }
    }

    template <typename T>
    list<T>::list(list &&l) noexcept : head(l.head), tail(l.tail), size_list(l.size_list) {
        l.head = nullptr;
        l.tail = nullptr;
        l.size_list = 0;
    }
}
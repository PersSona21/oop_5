#pragma once
#include <cstddef>
#include <iterator>
#include <memory_resource>

template <typename T> class DynamicArray {
  public:
    // конструктор
    explicit DynamicArray(std::pmr::memory_resource *mr);

    void push_back(const T &value);
    size_t size() const;

    // доступ к элементу по []
    T &operator[](size_t index);
    const T &operator[](size_t index) const;

    // итератор
    class Iterator {
      public:
        // только вперёд
        using iterator_category = std::forward_iterator_tag;
        using value_type = T;
        using reference = T &;
        using pointer = T *;
        // конструктор
        Iterator(pointer ptr) : ptr_(ptr) {}
        reference operator*() const { return *ptr_; }
        pointer operator->() const { return ptr_; }

        Iterator &operator++() {
            ptr_++;
            return *this;
        }
        Iterator operator++(int) {
            Iterator tmp(*this);
            ++(*this);
            return tmp;
        }
        // сравнение
        bool operator==(const Iterator &other) const {
            return ptr_ == other.ptr_;
        }
        bool operator!=(const Iterator &other) const {
            return !(*this == other);
        }

      private:
        pointer ptr_;
    };
    // начало и конец динам списка
    Iterator begin();
    Iterator end();

  private:
    // аллокатор
    std::pmr::polymorphic_allocator<T> alloc_;
    // указатель на массив
    T *data_;
    // размер
    size_t size_;
    // емкость
    size_t capacity_;
};

#include "DynamicArray.tpp"

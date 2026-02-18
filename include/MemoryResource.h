#ifndef DYNAMIC_ARRAY_HPP
#define DYNAMIC_ARRAY_HPP

#include <algorithm>
#include <cstddef>
#include <list>
#include <memory_resource>

class ListMemoryResource : public std::pmr::memory_resource {
  public:
    // конструктор принимает размер буфера
    explicit ListMemoryResource(size_t bytes);
    // деструктор
    ~ListMemoryResource();

  protected:
    // переопределение стандартных методов
    // выделяет память заданного размера с выравниванием
    void *do_allocate(size_t bytes, size_t alignment) override;
    // освобождает память
    void do_deallocate(void *p, size_t bytes, size_t alignment) override;
    // проверяет равенство аллокаторов
    bool
    do_is_equal(const std::pmr::memory_resource &other) const noexcept override;

  private:
    // свободный блок указатель и размер
    struct FreeBlock {
        std::byte *ptr;
        size_t size;
    };

    std::byte *buffer_;
    size_t capacity_;
    // текущая позиция
    size_t offset_;
    // список свободных блоков
    std::list<FreeBlock> free_blocks_;

    // выравнивает адрес вверх
    static std::uintptr_t align_up(std::uintptr_t p, size_t align) {
        size_t a = align;
        if (a == 0)
            return p;
        std::uintptr_t mask = static_cast<std::uintptr_t>(a - 1);
        return (p + mask) & ~mask;
    }

    // для переиспользования
    void *allocate_from_free_blocks(size_t bytes, size_t alignment);
    void *allocate_from_buffer(size_t bytes, size_t alignment);
    // слияние соседних блоков
    void coalesce_free_blocks();
};

#endif
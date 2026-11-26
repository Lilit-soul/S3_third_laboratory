#pragma once
#include <fstream>
#include <cstddef>
#include <string>
#include <stdexcept>

class DynamicArray {
private:
    std::string* data_;
    std::size_t size_;
    std::size_t capacity_;
    void grow();

public:
    DynamicArray();
    explicit DynamicArray(std::size_t initialCapacity);
    DynamicArray(const DynamicArray& other);
    DynamicArray& operator=(const DynamicArray& other);
    DynamicArray(DynamicArray&& other) noexcept;
    DynamicArray& operator=(DynamicArray&& other) noexcept;
    ~DynamicArray();

    void push_back(const std::string& value);
    void insert(std::size_t index, const std::string& value);
    void pop_back();
    void remove_at(std::size_t index);
    
    std::string& operator[](std::size_t index);
    const std::string& operator[](std::size_t index) const;
    
    std::string& at(std::size_t index);
    const std::string& at(std::size_t index) const;
    
    void set(std::size_t index, const std::string& value);

    std::size_t size() const noexcept { return size_; }
    std::size_t capacity() const noexcept { return capacity_; }
    bool empty() const noexcept { return size_ == 0; }
    void clear() noexcept;

    void saveBinary(const std::string& filename) const;
    void loadBinary(const std::string& filename);

    void saveText(const std::string& filename) const;
    void loadText(const std::string& filename);
};
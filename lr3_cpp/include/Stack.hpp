#pragma once
#include <cstddef>
#include <string>
#include <stdexcept>

class Stack {
private:
    std::string* data_;
    std::size_t size_;
    std::size_t capacity_;
    void grow();

public:
    Stack();
    explicit Stack(std::size_t initialCapacity);
    ~Stack();
    Stack(const Stack&) = delete;
    Stack& operator=(const Stack&) = delete;

    void push(const std::string& value);
    std::string pop();
    std::string& top();
    const std::string& top() const;

    std::size_t size() const noexcept { return size_; }
    bool empty() const noexcept { return size_ == 0; }
    void clear() noexcept;

    void saveBinary(const std::string& filename) const;
    void loadBinary(const std::string& filename);

    void saveText(const std::string& filename) const;
    void loadText(const std::string& filename);
};
#pragma once
#include <cstddef>
#include <string>
#include <stdexcept>

class Queue {
private:
    std::string* data_;
    std::size_t head_;
    std::size_t tail_;
    std::size_t size_;
    std::size_t capacity_;
    void grow();

public:
    Queue();
    explicit Queue(std::size_t initialCapacity);
    ~Queue();
    Queue(const Queue&) = delete;
    Queue& operator=(const Queue&) = delete;

    void push(const std::string& value);
    std::string pop();
    std::string& front();
    const std::string& front() const;

    std::size_t size() const noexcept { return size_; }
    bool empty() const noexcept { return size_ == 0; }
    void clear() noexcept;

    void saveBinary(const std::string& filename) const;
    void loadBinary(const std::string& filename);
    
    void saveText(const std::string& filename) const;
    void loadText(const std::string& filename);
};
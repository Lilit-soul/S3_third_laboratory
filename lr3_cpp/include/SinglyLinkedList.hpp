#pragma once
#include <cstddef>
#include <string>
#include <stdexcept>

class SinglyLinkedList {
private:
    struct Node {
        std::string value;
        Node* next;
        Node(const std::string& v) : value(v), next(nullptr) {}
    };
    Node* head_;
    std::size_t size_;

public:
    SinglyLinkedList();
    ~SinglyLinkedList();
    SinglyLinkedList(const SinglyLinkedList&) = delete;
    SinglyLinkedList& operator=(const SinglyLinkedList&) = delete;

    void push_front(const std::string& value);
    void push_back(const std::string& value);
    void insert_after(const std::string& target, const std::string& value);
    void insert_before(const std::string& target, const std::string& value);

    void pop_front();
    void pop_back();
    bool remove(const std::string& value);
    bool remove_after(const std::string& target);
    bool remove_before(const std::string& target);

    std::string& front();
    const std::string& front() const;
    std::string& back();
    const std::string& back() const;
    std::string& at(std::size_t index);
    const std::string& at(std::size_t index) const;

    bool contains(const std::string& value) const;
    std::size_t size() const noexcept { return size_; }
    bool empty() const noexcept { return size_ == 0; }
    void clear() noexcept;

    void saveBinary(const std::string& filename) const;
    void loadBinary(const std::string& filename);

    void saveText(const std::string& filename) const;
    void loadText(const std::string& filename);
};
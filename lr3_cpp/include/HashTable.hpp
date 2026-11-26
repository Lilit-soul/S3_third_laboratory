#pragma once
#include <cstddef>
#include <string>
#include <stdexcept>
#include <fstream>

template <typename V>
class HashTable {
private:
    struct Node {
        std::string key;
        V value;
        Node* next;
        Node(const std::string& k, const V& v) : key(k), value(v), next(nullptr) {}
    };
    Node** table_;
    std::size_t size_;
    std::size_t count_;

    std::size_t hash(const std::string& key) const;

public:
    explicit HashTable(std::size_t size = 1024);
    ~HashTable();
    HashTable(const HashTable&) = delete;
    HashTable& operator=(const HashTable&) = delete;

    void insert(const std::string& key, const V& value);
    bool get(const std::string& key, V& out) const;
    bool remove(const std::string& key);
    bool contains(const std::string& key) const;
    std::size_t size() const noexcept { return count_; }
    std::size_t capacity() const noexcept { return size_; }
    void clear() noexcept;

    // Сериализация
    void saveBinary(const std::string& filename) const;
    void loadBinary(const std::string& filename);

    void saveText(const std::string& filename) const;
    void loadText(const std::string& filename);
};
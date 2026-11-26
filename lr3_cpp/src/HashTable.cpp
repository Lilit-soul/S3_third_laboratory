#include "HashTable.hpp"
#include <fstream>
#include <cstdint>
#include <stdexcept>

template <typename V>
HashTable<V>::HashTable(std::size_t size) : size_(size ? size : 1), count_(0) {
    table_ = new Node*[size_];
    for (std::size_t i = 0; i < size_; ++i) table_[i] = nullptr;
}

template <typename V>
HashTable<V>::~HashTable() {
    clear();
    delete[] table_;
}

template <typename V>
std::size_t HashTable<V>::hash(const std::string& key) const {
    std::uint64_t h = 1469598103934665603ULL;
    for (char c : key) {
        h ^= (unsigned char)c;
        h *= 1099511628211ULL;
    }
    return h % size_;
}

template <typename V>
void HashTable<V>::insert(const std::string& key, const V& value) {
    std::size_t idx = hash(key);
    for (Node* c = table_[idx]; c; c = c->next) {
        if (c->key == key) {
            c->value = value;
            return;
        }
    }
    Node* n = new Node(key, value);
    n->next = table_[idx];
    table_[idx] = n;
    ++count_;
}

template <typename V>
bool HashTable<V>::get(const std::string& key, V& out) const {
    std::size_t idx = hash(key);
    for (Node* c = table_[idx]; c; c = c->next)
        if (c->key == key) { out = c->value; return true; }
    return false;
}

template <typename V>
bool HashTable<V>::remove(const std::string& key) {
    std::size_t idx = hash(key);
    Node* prev = nullptr;
    for (Node* c = table_[idx]; c; c = c->next) {
        if (c->key == key) {
            if (prev) prev->next = c->next;
            else table_[idx] = c->next;
            delete c;
            --count_;
            return true;
        }
        prev = c;
    }
    return false;
}

template <typename V>
bool HashTable<V>::contains(const std::string& key) const {
    std::size_t idx = hash(key);
    for (Node* c = table_[idx]; c; c = c->next)
        if (c->key == key) return true;
    return false;
}

template <typename V>
void HashTable<V>::clear() noexcept {
    for (std::size_t i = 0; i < size_; ++i) {
        Node* c = table_[i];
        while (c) {
            Node* t = c;
            c = c->next;
            delete t;
        }
        table_[i] = nullptr;
    }
    count_ = 0;
}

template <typename V>
void HashTable<V>::saveBinary(const std::string& filename) const {
    std::ofstream out(filename, std::ios::binary);
    if (!out) throw std::runtime_error("Cannot open file for writing");
    
    out.write(reinterpret_cast<const char*>(&size_), sizeof(size_));
    out.write(reinterpret_cast<const char*>(&count_), sizeof(count_));
    
    for (std::size_t i = 0; i < size_; ++i) {
        for (Node* c = table_[i]; c; c = c->next) {
    
            std::size_t len = c->key.length();
    
            out.write(reinterpret_cast<const char*>(&len), sizeof(len));
            out.write(c->key.c_str(), static_cast<std::streamsize>(len));
            out.write(reinterpret_cast<const char*>(&c->value), sizeof(V));
        }
    }
}

template <typename V>
void HashTable<V>::loadBinary(const std::string& filename) {
    std::ifstream in(filename, std::ios::binary);
    
    if (!in) throw std::runtime_error("Cannot open file for reading");
    clear();
    
    std::size_t newSize = 0, newCount = 0;
    
    if (!in.read(reinterpret_cast<char*>(&newSize), sizeof(newSize)))
        throw std::runtime_error("Corrupted file: header");
    
        if (!in.read(reinterpret_cast<char*>(&newCount), sizeof(newCount)))
        throw std::runtime_error("Corrupted file: header");
    
    for (std::size_t i = 0; i < newCount; ++i) {
        std::size_t len = 0; 
    
        if (!in.read(reinterpret_cast<char*>(&len), sizeof(len)))
            throw std::runtime_error("Corrupted file: data");
    
        std::string key(len, '\0');
    
        if (!in.read(&key[0], static_cast<std::streamsize>(len)))
            throw std::runtime_error("Corrupted file: data");
        V value;

        if (!in.read(reinterpret_cast<char*>(&value), sizeof(V)))
            throw std::runtime_error("Corrupted file: data");
        insert(key, value);
    }
}

template <typename V>
void HashTable<V>::saveText(const std::string& filename) const {
    std::ofstream out(filename);
    if (!out) throw std::runtime_error("Cannot open file for writing");
    out << count_ << "\n";
    for (std::size_t i = 0; i < size_; ++i) {
        for (Node* c = table_[i]; c; c = c->next) {
            out << c->key << " " << c->value << "\n";
        }
    }
}

template <typename V>
void HashTable<V>::loadText(const std::string& filename) {
    std::ifstream in(filename);
    if (!in) throw std::runtime_error("Cannot open file for reading");
    clear();
    std::size_t newCount = 0;
    if (!(in >> newCount)) throw std::runtime_error("Corrupted file: header");
    for (std::size_t i = 0; i < newCount; ++i) {
        std::string key;
        V value;
        if (!(in >> key >> value)) throw std::runtime_error("Corrupted file: data");
        insert(key, value);
    }
}

template class HashTable<int>;
#include "DoublyLinkedList.hpp"
#include <fstream> 
#include <stdexcept>
#include <string>

DoublyLinkedList::DoublyLinkedList() : head_(nullptr), tail_(nullptr), size_(0) {}

DoublyLinkedList::~DoublyLinkedList() { clear(); }

void DoublyLinkedList::push_front(const std::string& value) {
    Node* n = new Node(value);
    n->next = head_;
    if (head_) head_->prev = n;
    else tail_ = n; 
    head_ = n;
    ++size_;
}

void DoublyLinkedList::push_back(const std::string& value) {
    Node* n = new Node(value);
    n->prev = tail_;
    if (tail_) tail_->next = n;
    else head_ = n; 
    tail_ = n;
    ++size_;
}

void DoublyLinkedList::insert_after(const std::string& target, const std::string& value) {
    Node* c = head_;
    while (c && c->value != target) c = c->next;
    if (!c) throw std::runtime_error("insert_after: target not found");

    Node* n = new Node(value);
    n->prev = c;
    n->next = c->next;
    if (c->next) c->next->prev = n;
    else tail_ = n; 
    c->next = n;
    ++size_;
}

void DoublyLinkedList::insert_before(const std::string& target, const std::string& value) {
    Node* c = head_;
    while (c && c->value != target) c = c->next;
    if (!c) throw std::runtime_error("insert_before: target not found");

    Node* n = new Node(value);
    n->next = c;
    n->prev = c->prev;
    if (c->prev) c->prev->next = n;
    else head_ = n;
    c->prev = n;
    ++size_;
}

bool DoublyLinkedList::remove_before(const std::string& target) {
    if (!head_) return false;
    Node* c = head_;
    while (c && c->value != target) {
        c = c->next;
    }
    if (!c || !c->prev) return false;
    Node* to_del = c->prev;

    if (to_del->prev) {
        to_del->prev->next = c;
    } else {
        head_ = c;
    }
    c->prev = to_del->prev;
    delete to_del;
    --size_;
    return true;
}

void DoublyLinkedList::pop_front() {
    if (!head_) throw std::out_of_range("pop_front on empty");
    Node* t = head_;
    head_ = head_->next;
    if (head_) head_->prev = nullptr;
    else tail_ = nullptr; 
    delete t;
    --size_;
}

void DoublyLinkedList::pop_back() {
    if (!tail_) throw std::out_of_range("pop_back on empty");
    Node* t = tail_;
    tail_ = tail_->prev;
    if (tail_) tail_->next = nullptr;
    else head_ = nullptr; 
    delete t;
    --size_;
}

bool DoublyLinkedList::remove(const std::string& value) {
    Node* c = head_;
    while (c && c->value != value) c = c->next;
    if (!c) return false;

    if (c->prev) c->prev->next = c->next;
    else head_ = c->next;
    
    if (c->next) c->next->prev = c->prev;
    else tail_ = c->prev;

    delete c;
    --size_;
    return true;
}

bool DoublyLinkedList::remove_after(const std::string& target) {
    Node* c = head_;
    while (c && c->value != target) c = c->next;
    if (!c || !c->next) return false;

    Node* to_del = c->next;
    c->next = to_del->next;
    if (to_del->next) to_del->next->prev = c;
    else tail_ = c;

    delete to_del;
    --size_;
    return true;
}

std::string& DoublyLinkedList::front() {
    if (!head_) throw std::out_of_range("front on empty");
    return head_->value;
}

const std::string& DoublyLinkedList::front() const {
    if (!head_) throw std::out_of_range("front on empty");
    return head_->value;
}

std::string& DoublyLinkedList::back() {
    if (!tail_) throw std::out_of_range("back on empty");
    return tail_->value;
}

const std::string& DoublyLinkedList::back() const {
    if (!tail_) throw std::out_of_range("back on empty");
    return tail_->value;
}

std::string& DoublyLinkedList::at(std::size_t index) {
    if (index >= size_) throw std::out_of_range("index out of range");
    Node* c = head_;
    for (std::size_t i = 0; i < index; ++i) c = c->next;
    return c->value;
}

const std::string& DoublyLinkedList::at(std::size_t index) const {
    if (index >= size_) throw std::out_of_range("index out of range");
    Node* c = head_;
    for (std::size_t i = 0; i < index; ++i) c = c->next;
    return c->value;
}

bool DoublyLinkedList::contains(const std::string& value) const {
    for (Node* c = head_; c; c = c->next)
        if (c->value == value) return true;
    return false;
}

void DoublyLinkedList::clear() noexcept {
    Node* c = head_;
    while (c) {
        Node* next = c->next;
        delete c;
        c = next;
    }
    head_ = tail_ = nullptr;
    size_ = 0;
}

void DoublyLinkedList::saveBinary(const std::string& filename) const {
    std::ofstream out(filename, std::ios::binary);
    if (!out) throw std::runtime_error("Cannot open file for writing");

    out.write(reinterpret_cast<const char*>(&size_), sizeof(size_));

    Node* curr = head_;
    while (curr) {
        std::size_t len = curr->value.length();
        out.write(reinterpret_cast<const char*>(&len), sizeof(len));
        out.write(curr->value.c_str(), static_cast<std::streamsize>(len)); 
        curr = curr->next;
    }
}

void DoublyLinkedList::loadBinary(const std::string& filename) {
    
    std::ifstream in(filename, std::ios::binary);
    if (!in) throw std::runtime_error("Cannot open file for reading");

    clear();

    std::size_t newSize = 0;
    in.read(reinterpret_cast<char*>(&newSize), sizeof(newSize));

    for (std::size_t i = 0; i < newSize; ++i) {
        std::streamsize len = 0; 
        in.read(reinterpret_cast<char*>(&len), sizeof(len));
        
        std::string str(len, '\0'); 
        in.read(&str[0], len);
        
        push_back(str);
    }
}

void DoublyLinkedList::saveText(const std::string& filename) const {
    std::ofstream out(filename);
    if (!out) throw std::runtime_error("Cannot open file for writing");
    out << size_ << "\n";
    for (Node* c = head_; c; c = c->next) {
        out << c->value << "\n";
    }
}

void DoublyLinkedList::loadText(const std::string& filename) {
    std::ifstream in(filename);
    if (!in) throw std::runtime_error("Cannot open file for reading");
    clear();
    std::size_t newSize = 0;
    if (!(in >> newSize)) throw std::runtime_error("Corrupted file: header");
    std::string line;
    std::getline(in, line);
    for (std::size_t i = 0; i < newSize; ++i) {
        std::string val;
        if (!std::getline(in, val)) throw std::runtime_error("Corrupted file: data");
        push_back(val);
    }
}
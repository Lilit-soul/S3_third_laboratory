#include "SinglyLinkedList.hpp"
#include <fstream> 
#include <stdexcept>
#include <string>

SinglyLinkedList::SinglyLinkedList() : head_(nullptr), size_(0) {}

SinglyLinkedList::~SinglyLinkedList() { clear(); }


void SinglyLinkedList::push_front(const std::string& value) {
    Node* n = new Node(value);
    n->next = head_;
    head_ = n;
    ++size_;
}

void SinglyLinkedList::push_back(const std::string& value) {
    Node* n = new Node(value);
    if (!head_) {
        head_ = n;
    } else {
        Node* c = head_;
        while (c->next) c = c->next;
        c->next = n;
    }
    ++size_;
}

void SinglyLinkedList::insert_after(const std::string& target, const std::string& value) {
    Node* c = head_;
    while (c && c->value != target) c = c->next;
    if (!c) throw std::runtime_error("insert_after: target not found");
    
    Node* n = new Node(value);
    n->next = c->next;
    c->next = n;
    ++size_;
}

void SinglyLinkedList::insert_before(const std::string& target, const std::string& value) {
    if (!head_) throw std::runtime_error("insert_before: list is empty");
    if (head_->value == target) {
        push_front(value);
        return;
    }
    Node* c = head_;
    while (c->next && c->next->value != target) c = c->next;
    if (!c->next) throw std::runtime_error("insert_before: target not found");
    
    Node* n = new Node(value);
    n->next = c->next;
    c->next = n;
    ++size_;
}

void SinglyLinkedList::pop_front() {
    if (!head_) throw std::out_of_range("pop_front on empty");
    Node* t = head_;
    head_ = head_->next;
    delete t;
    --size_;
}

void SinglyLinkedList::pop_back() {
    if (!head_) throw std::out_of_range("pop_back on empty");
    if (!head_->next) {
        delete head_;
        head_ = nullptr;
    } else {
        Node* c = head_;
        while (c->next->next) c = c->next;
        delete c->next;
        c->next = nullptr;
    }
    --size_;
}

bool SinglyLinkedList::remove(const std::string& value) {
    Node* prev = nullptr;
    Node* c = head_;
    while (c) {
        if (c->value == value) {
            if (prev) prev->next = c->next;
            else head_ = c->next;
            delete c;
            --size_;
            return true;
        }
        prev = c;
        c = c->next;
    }
    return false;
}

bool SinglyLinkedList::remove_after(const std::string& target) {
    Node* c = head_;
    while (c && c->value != target) c = c->next;
    if (!c || !c->next) return false;
    
    Node* to_del = c->next;
    c->next = to_del->next;
    delete to_del;
    --size_;
    return true;
}

bool SinglyLinkedList::remove_before(const std::string& target) {
    if (!head_ || head_->value == target) return false;
    
    Node* p_prev = nullptr;  
    Node* prev = head_;      
    Node* curr = head_->next;
    
    while (curr && curr->value != target) {
        p_prev = prev;
        prev = curr;
        curr = curr->next;
    }
    
    if (!curr) return false; 
    
    if (p_prev == nullptr) {
        head_ = curr;
    } else {
        p_prev->next = curr;
    }
    delete prev;
    --size_;
    return true;
}

std::string& SinglyLinkedList::front() {
    if (!head_) throw std::out_of_range("front on empty");
    return head_->value;
}

const std::string& SinglyLinkedList::front() const {
    if (!head_) throw std::out_of_range("front on empty");
    return head_->value;
}

std::string& SinglyLinkedList::back() {
    if (!head_) throw std::out_of_range("back on empty");
    Node* c = head_;
    while (c->next) c = c->next;
    return c->value;
}

const std::string& SinglyLinkedList::back() const {
    if (!head_) throw std::out_of_range("back on empty");
    Node* c = head_;
    while (c->next) c = c->next;
    return c->value;
}

std::string& SinglyLinkedList::at(std::size_t index) {
    if (index >= size_) throw std::out_of_range("index out of range");
    Node* c = head_;
    for (std::size_t i = 0; i < index; ++i) c = c->next;
    return c->value;
}

const std::string& SinglyLinkedList::at(std::size_t index) const {
    if (index >= size_) throw std::out_of_range("index out of range");
    Node* c = head_;
    for (std::size_t i = 0; i < index; ++i) c = c->next;
    return c->value;
}

bool SinglyLinkedList::contains(const std::string& value) const {
    for (Node* c = head_; c; c = c->next)
        if (c->value == value) return true;
    return false;
}

void SinglyLinkedList::clear() noexcept {
    while (head_) {
        Node* t = head_;
        head_ = head_->next;
        delete t;
    }
    size_ = 0;
}

void SinglyLinkedList::saveBinary(const std::string& filename) const {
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

void SinglyLinkedList::loadBinary(const std::string& filename) {
    std::ifstream in(filename, std::ios::binary);
    if (!in) throw std::runtime_error("Cannot open file for reading");

    clear();

    std::size_t newSize = 0;
    in.read(reinterpret_cast<char*>(&newSize), sizeof(newSize));

    for (std::size_t i = 0; i < newSize; ++i) {
        std::size_t len = 0;
        in.read(reinterpret_cast<char*>(&len), sizeof(len));
        
        std::string str(len, '\0');
        in.read(&str[0], static_cast<std::streamsize>(len));
        push_back(str);
    }
}

void SinglyLinkedList::saveText(const std::string& filename) const {
    std::ofstream out(filename);
    if (!out) throw std::runtime_error("Cannot open file for writing");
    out << size_ << "\n";
    for (Node* c = head_; c; c = c->next) {
        out << c->value << "\n";
    }
}

void SinglyLinkedList::loadText(const std::string& filename) {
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
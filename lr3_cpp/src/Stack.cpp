#include "Stack.hpp"
#include <fstream> 

Stack::Stack() : data_(nullptr), size_(0), capacity_(0) {}

Stack::Stack(std::size_t initialCapacity)
    : data_(initialCapacity ? new std::string[initialCapacity] : nullptr),
      size_(0), capacity_(initialCapacity) {}

Stack::~Stack() { delete[] data_; }

void Stack::grow() {
    std::size_t newCap = capacity_ ? capacity_ * 2 : 1;
    std::string* newData = new std::string[newCap];
    for (std::size_t i = 0; i < size_; ++i) newData[i] = data_[i];
    delete[] data_;
    data_ = newData;
    capacity_ = newCap;
}

void Stack::push(const std::string& value) {
    if (size_ == capacity_) grow();
    data_[size_++] = value;
}

std::string Stack::pop() {
    if (size_ == 0) throw std::out_of_range("pop on empty");
    return data_[--size_];
}

std::string& Stack::top() {
    if (size_ == 0) throw std::out_of_range("top on empty");
    return data_[size_ - 1];
}

const std::string& Stack::top() const {
    if (size_ == 0) throw std::out_of_range("top on empty");
    return data_[size_ - 1];
}

void Stack::clear() noexcept { size_ = 0; }

void Stack::saveBinary(const std::string& filename) const {
    
    std::ofstream out(filename, std::ios::binary);
    if (!out) throw std::runtime_error("Cannot open file for writing");

    out.write(reinterpret_cast<const char*>(&size_), sizeof(size_));

    for (std::size_t i = 0; i < size_; ++i) {
        std::size_t len = data_[i].length();
    
        out.write(reinterpret_cast<const char*>(&len), sizeof(len));
        out.write(data_[i].c_str(), static_cast<std::streamsize>(len)); 
    }
}

void Stack::loadBinary(const std::string& filename) {
    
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
        push(str);
    }
}

void Stack::saveText(const std::string& filename) const {
    std::ofstream out(filename);
    if (!out) throw std::runtime_error("Cannot open file for writing");
    out << size_ << "\n";
    for (std::size_t i = 0; i < size_; ++i) {
        out << data_[i] << "\n";
    }
}

void Stack::loadText(const std::string& filename) {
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
        push(val);
    }
}
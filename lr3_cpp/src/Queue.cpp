#include "Queue.hpp"
#include <fstream> 

Queue::Queue() : data_(nullptr), head_(0), tail_(0), size_(0), capacity_(0) {}

Queue::Queue(std::size_t initialCapacity)
    : data_(initialCapacity ? new std::string[initialCapacity] : nullptr),
      head_(0), tail_(0), size_(0), capacity_(initialCapacity) {}

Queue::~Queue() { delete[] data_; }

void Queue::grow() {
    std::size_t newCap = capacity_ ? capacity_ * 2 : 1;
    std::string* newData = new std::string[newCap];
    
    for (std::size_t i = 0; i < size_; ++i)
        newData[i] = data_[(head_ + i) % capacity_];
    delete[] data_;
    data_ = newData;
    head_ = 0;
    tail_ = size_;
    capacity_ = newCap;
}

void Queue::push(const std::string& value) {
    if (size_ == capacity_) grow();
    data_[tail_] = value;
    tail_ = (tail_ + 1) % capacity_;
    ++size_;
}

std::string Queue::pop() {
    if (size_ == 0) throw std::out_of_range("pop on empty");
    std::string val = data_[head_];
    head_ = (head_ + 1) % capacity_;
    --size_;
    return val;
}

std::string& Queue::front() {
    if (size_ == 0) throw std::out_of_range("front on empty");
    return data_[head_];
}

const std::string& Queue::front() const {
    if (size_ == 0) throw std::out_of_range("front on empty");
    return data_[head_];
}

void Queue::clear() noexcept { head_ = tail_ = size_ = 0; }

void Queue::saveBinary(const std::string& filename) const {
    std::ofstream out(filename, std::ios::binary);
    if (!out) throw std::runtime_error("Cannot open file for writing");

    out.write(reinterpret_cast<const char*>(&size_), sizeof(size_));

    for (std::size_t i = 0; i < size_; ++i) {
        std::size_t idx = (head_ + i) % capacity_;
        std::size_t len = data_[idx].length();
        
        out.write(reinterpret_cast<const char*>(&len), sizeof(len));
        out.write(data_[idx].c_str(), static_cast<std::streamsize>(len)); 
    }
}

void Queue::loadBinary(const std::string& filename) {
    std::ifstream in(filename, std::ios::binary);
    
    if (!in) throw std::runtime_error("Cannot open file for reading");
    clear();
    std::size_t newSize = 0;
    
    if (!in.read(reinterpret_cast<char*>(&newSize), sizeof(newSize)))
        throw std::runtime_error("Corrupted file: header");
    
    for (std::size_t i = 0; i < newSize; ++i) {
        std::size_t len = 0; 
       
        if (!in.read(reinterpret_cast<char*>(&len), sizeof(len)))
            throw std::runtime_error("Corrupted file: data");
        std::string str(len, '\0');
        
        if (!in.read(&str[0], static_cast<std::streamsize>(len)))
            throw std::runtime_error("Corrupted file: data");
        push(str);
    }
}

void Queue::saveText(const std::string& filename) const {
    std::ofstream out(filename);
    if (!out) throw std::runtime_error("Cannot open file for writing");
    out << size_ << "\n";
    for (std::size_t i = 0; i < size_; ++i) {
        out << data_[(head_ + i) % capacity_] << "\n";
    }
}

void Queue::loadText(const std::string& filename) {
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
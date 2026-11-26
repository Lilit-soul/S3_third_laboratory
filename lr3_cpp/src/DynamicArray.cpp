#include "DynamicArray.hpp"
#include <utility>
#include <string>

DynamicArray::DynamicArray() : data_(nullptr), size_(0), capacity_(0) {}

DynamicArray::DynamicArray(std::size_t initialCapacity)
    : data_(initialCapacity ? new std::string[initialCapacity] : nullptr),
      size_(0), capacity_(initialCapacity) {}

DynamicArray::DynamicArray(const DynamicArray& other)
    : data_(other.capacity_ ? new std::string[other.capacity_] : nullptr),
      size_(other.size_), capacity_(other.capacity_) {
    if (data_) { 
        for (std::size_t i = 0; i < size_; ++i) data_[i] = other.data_[i];
    }
}

DynamicArray& DynamicArray::operator=(const DynamicArray& other) {
    if (this != &other) {
        DynamicArray tmp(other);
        std::swap(data_, tmp.data_);
        std::swap(size_, tmp.size_);
        std::swap(capacity_, tmp.capacity_);
    }
    return *this;
}

DynamicArray::DynamicArray(DynamicArray&& other) noexcept
    : data_(other.data_), size_(other.size_), capacity_(other.capacity_) {
    other.data_ = nullptr; other.size_ = 0; other.capacity_ = 0;
}

DynamicArray& DynamicArray::operator=(DynamicArray&& other) noexcept {
    if (this != &other) {
        delete[] data_;
        data_ = other.data_; size_ = other.size_; capacity_ = other.capacity_;
        other.data_ = nullptr; other.size_ = 0; other.capacity_ = 0;
    }
    return *this;
}

DynamicArray::~DynamicArray() { delete[] data_; }

void DynamicArray::grow() {
    std::size_t newCap = capacity_ ? capacity_ * 2 : 1;
    std::string* newData = new std::string[newCap];
    for (std::size_t i = 0; i < size_; ++i) newData[i] = data_[i];
    delete[] data_;
    data_ = newData;
    capacity_ = newCap;
}

void DynamicArray::push_back(const std::string& value) {
    if (size_ == capacity_) grow();
    data_[size_++] = value;
}

void DynamicArray::insert(std::size_t index, const std::string& value) {
    if (index > size_) throw std::out_of_range("insert: index out of range");
    if (size_ == capacity_) grow();
    
    // Сдвигаем элементы вправо (с конца до index)
    for (std::size_t i = size_; i > index; --i) {
        data_[i] = data_[i - 1];
    }
    data_[index] = value;
    ++size_;
}

void DynamicArray::pop_back() {
    if (size_ == 0) throw std::out_of_range("pop_back on empty");
    --size_;
}

void DynamicArray::remove_at(std::size_t index) {
    if (index >= size_) throw std::out_of_range("remove_at: index out of range");
    // Сдвигаем элементы влево (от index до конца)
    for (std::size_t i = index; i < size_ - 1; ++i) {
        data_[i] = data_[i + 1];
    }
    --size_;
}

std::string& DynamicArray::operator[](std::size_t index) {
    if (index >= size_) throw std::out_of_range("index out of range");
    return data_[index];
}

const std::string& DynamicArray::operator[](std::size_t index) const {
    if (index >= size_) throw std::out_of_range("index out of range");
    return data_[index];
}

std::string& DynamicArray::at(std::size_t index) {
    if (index >= size_) throw std::out_of_range("index out of range");
    return data_[index];
}

const std::string& DynamicArray::at(std::size_t index) const {
    if (index >= size_) throw std::out_of_range("index out of range");
    return data_[index];
}

void DynamicArray::set(std::size_t index, const std::string& value) {
    if (index >= size_) throw std::out_of_range("set: index out of range");
    data_[index] = value;
}

void DynamicArray::clear() noexcept {
    size_ = 0;
}

void DynamicArray::saveBinary(const std::string& filename) const {
    std::ofstream out(filename, std::ios::binary);
    if (!out) throw std::runtime_error("Cannot open file for writing");

    out.write(reinterpret_cast<const char*>(&size_), sizeof(size_));

    for (std::size_t i = 0; i < size_; ++i) {
        std::size_t len = data_[i].length();
        out.write(reinterpret_cast<const char*>(&len), sizeof(len));
        out.write(data_[i].c_str(), static_cast<std::streamsize>(len));
    }
}

void DynamicArray::loadBinary(const std::string& filename) {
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
        push_back(str);
    }
}
void DynamicArray::saveText(const std::string& filename) const {
    std::ofstream out(filename);
    if (!out) throw std::runtime_error("Cannot open file for writing");
    out << size_ << "\n";
    for (std::size_t i = 0; i < size_; ++i) {
        out << data_[i] << "\n";
    }
}

void DynamicArray::loadText(const std::string& filename) {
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
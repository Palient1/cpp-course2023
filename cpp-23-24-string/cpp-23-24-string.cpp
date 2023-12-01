#include "cpp-23-24-string.hpp"

String::String(): capacity(0), size(0), arr(nullptr) {}

String::String(size_t sz, char character): capacity(sz), size(sz), arr(new char[capacity]) {
  std::memset(arr, character, size);
}

String::String(const char* other): capacity(strlen(other)), size(std::strlen(other)), arr(new char[capacity]) {
  std::memcpy(arr, other, size);
}

String::String(const String& other): capacity(other.capacity), size(other.size), arr(new char[capacity]) {
  std::memcpy(arr, other.arr, size);
}

String& String::operator=(const String& other) {
  String copy = other;
  Swap(copy);
  return *this;
}

String::~String() {
  delete[] arr;
}

void String::Clear() { size = 0; }

void String::PushBack(char character) {
  if (size == capacity) {
    capacity *= capacity_multiplier;
    size++;
    arr[size] = character;
  } else {
    size++;
    arr[size] = character;
  }
}

void String::PopBack() {
  if (size != 0) {
    size--;
  }
}

void String::Resize(size_t new_size) {
  if (new_size > capacity) {
    delete[] arr;
    char* new_arr = new char[new_size];
    arr = new_arr;
  }
  size = new_size;
}

void String::Resize(size_t new_size, char character) {
  size_t old_size = size;
  Resize(new_size);
  for (int i = 0; i < new_size - old_size; ++i) {
    arr[old_size + i] = character;
  }
}

void String::Reserve(size_t new_cap) {
  if (new_cap > capacity) {
    capacity = new_cap;
  }
}

void String::ShrinkToFit() {
  if (capacity > size) {
    capacity = size;
  }
}

void String::Swap(String& other) {
  ::Swap(capacity, other.capacity);
  ::Swap(size, other.size);
  ::Swap(arr, other.arr);
}

char& String::operator[](size_t index) {
  return arr[index];
}

char String::operator[](size_t index) const{
  return arr[index];
}

char& String::Front() {
  return arr[0];
}

char String::Front() const {
  return arr[0];
}

char& String::Back() {
  return arr[size - 1];
}

char String::Back() const {
  return arr[size - 1];
}

bool String::Empty() {
  return size == 0;
}

size_t String::Size() {
  return size;
}

size_t String::Capacity() {
  return capacity;
}

char* String::Data() {
  this->PushBack('\0');
  return arr;
}







String& String::operator+=(String other) {
  while (capacity < size + other.size) {
    capacity *= capacity_multiplier;
  }
  memcpy(arr + size, other.arr, other.size);
  size += other.size;
  return *this;
}

std::vector<String> String::Split(const String& delim = " ") {
  bool is_delim;
  std::vector<size_t> indexes;
  std::vector<String> result;

  for (int i = 0; i < size; i+=delim.size) {
    is_delim = false;
    for (int j = 0; j < delim.size; ++j) {
      if (arr[i + j] == delim[j]) {
        is_delim = true;
      } else { is_delim = false;}
    }
    if (is_delim) {
      indexes.push_back(i);
    }
  }

  for (size_t index: indexes) {

  }

  return result;
}





String operator+(String& first, String& second) {
  String result = first;
  result+=second;
  return result;
}

void Swap(size_t& num1, size_t& num2) {
  size_t temp = num1;
  num1 = num2;
  num2 = temp;
}

void Swap(char* arr1, char* arr2) {
  char* temp = arr1;
  arr1 = arr2;
  arr2 = temp;
}
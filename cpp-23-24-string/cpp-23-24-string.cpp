#include "cpp-23-24-string.hpp"

String::String() : capacity(0), size(0), arr(new char[capacity + 1]) {
  arr[0] = '\0';
}

String::String(size_t sz, char character)
    : capacity(sz), size(sz), arr(new char[capacity + 1]) {
  std::memset(arr, character, size);
  arr[size] = '\0';
}

String::String(const char* other)
    : capacity(strlen(other)),
      size(std::strlen(other)),
      arr(new char[capacity + 1]) {
  std::memcpy(arr, other, size);
  arr[size] = '\0';
}

String::String(const char* other, size_t begin, size_t end)
    : capacity(end - begin), size(capacity), arr(new char[capacity + 1]) {
  if (begin == end) {
    *this = String();
    return;
  }
  std::memcpy(arr, other + begin, size);
  arr[size] = '\0';
}

String::String(const String& other)
    : capacity(other.capacity), size(other.size), arr(new char[capacity + 1]) {
  std::memcpy(arr, other.arr, size);
  arr[size] = '\0';
}

String& String::operator=(const String& other) {
  String copy = other;
  Swap(copy);
  return *this;
}

String::~String() { delete[] arr; }

void String::Clear() {
  size = 0;
  arr[size] = '\0';
}

void String::PushBack(char character) {
  if (size == capacity) {
    if (capacity == 0) {
      size++;
      capacity++;
      char* temp = arr;
      arr = new char[capacity + 1];
      arr[size] = '\0';
      arr[0] = character;
      delete[] temp;
      return;
    }
    size++;
    size_t new_cap = capacity;
    new_cap *= capacity_multiplier;
    this->Reserve(new_cap);
    capacity = new_cap;
    arr[size - 1] = character;
  } else {
    arr[size] = character;
    size++;
    arr[size] = '\0';
  }
}

void String::PopBack() {
  if (size != 0) {
    size--;
    arr[size] = '\0';
  }
}

void String::Resize(size_t new_size) {
  if (new_size > capacity) {
    char* temp = arr;
    arr = new char[new_size + 1];
    memcpy(arr, temp, size);
    delete[] temp;
  }
  size = new_size;
  arr[size] = '\0';
}

void String::Resize(size_t new_size, char character) {
  size_t old_size = size;
  Resize(new_size);
  if (new_size > old_size) {
    for (size_t i = 0; i < new_size - old_size; ++i) {
      arr[old_size + i] = character;
    }
    arr[size] = '\0';
  }
}

void String::Reserve(size_t new_cap) {
  if (new_cap > capacity) {
    char* temp = arr;
    arr = new char[new_cap + 1];
    memcpy(arr, temp, size);
    arr[size] = '\0';
    delete[] temp;
    capacity = new_cap;
  }
}

void String::ShrinkToFit() {
  if (capacity > size) {
    char* temp = arr;
    arr = new char[size + 1];
    memcpy(arr, temp, size);
    delete[] temp;
    capacity = size;
    arr[size] = '\0';
  }
}

void String::Swap(String& other) {
  ::Swap(capacity, other.capacity);
  ::Swap(size, other.size);
  ::Swap(arr, other.arr);
}

char& String::operator[](size_t index) { return arr[index]; }

const char& String::operator[](size_t index) const { return arr[index]; }

char& String::Front() { return arr[0]; }

const char& String::Front() const { return arr[0]; }

char& String::Back() { return arr[size - 1]; }

const char& String::Back() const { return arr[size - 1]; }

bool String::Empty() const { return size == 0; }

size_t String::Size() const { return size; }

size_t String::Capacity() const { return capacity; }

const char* String::Data() const { return arr; }

bool String::operator==(const String other) const {
  int result = std::strcmp(arr, other.arr);
  if (result == 0) {
    return true;
  }
  return false;
}

bool String::operator<(const String other) const {
  int result = std::strcmp(arr, other.arr);
  if (result < 0) {
    return true;
  }
  return false;
}

bool String::operator<=(const String other) const { return not(*this > other); }

bool String::operator>(const String other) const { return other < *this; }

bool String::operator>=(const String other) const { return not(*this < other); }

bool String::operator!=(const String other) const {
  return not(*this == other);
}

String& String::operator+=(const String other) {
  if (capacity < size + other.size) {
    char* temp = arr;
    arr = new char[size + other.size + 1];
    memcpy(arr, temp, size);
    delete[] temp;
    capacity = size + other.size;
  }
  memcpy(arr + size, other.arr, other.size);
  size += other.size;
  arr[size] = '\0';
  return *this;
}
String& String::operator*=(const size_t multiplier) {
  if (capacity < size * multiplier) {
    char* temp = arr;
    arr = new char[size * multiplier + 1];
    memcpy(arr, temp, size);
    delete[] temp;
    capacity = size * multiplier;
  }
  for (size_t i = 1; i < multiplier; ++i) {
    memcpy(arr + i * size, arr, size);
  }
  size *= multiplier;
  arr[size] = '\0';
  return *this;
}

std::vector<String> String::Split(const String& delim) const {
  std::vector<size_t> indexes;
  std::vector<String> result;
  if (*this == delim) {
    String empty;
    result.emplace_back(empty);
    result.emplace_back(empty);
    return result;
  }
  // Finding first indexes of delim
  bool is_delim;
  for (size_t i = 0; i < size; i += 1) {
    is_delim = false;
    for (size_t j = 0; j < delim.size; ++j) {
      if (arr[i + j] == delim[j]) {
        is_delim = true;
      } else {
        is_delim = false;
        break;
      }
    }
    if (is_delim) {
      indexes.push_back(i);
      i += delim.size - 1;
    }
  }

  // Push_back substrings
  size_t begin = 0;
  for (size_t i = 0; i < indexes.size(); ++i) {
    String temp_string(arr, begin, indexes[i]);
    result.push_back(temp_string);
    begin = indexes[i] + delim.size;
  }

  // Check if there is substring after last index
  if (!indexes.empty() && indexes[indexes.size() - 1] != size) {
    String temp_string(arr, indexes[indexes.size() - 1] + 1, size);
    result.push_back(temp_string);
  }
  if (result.empty()) {
    result.push_back(*this);
  }
  return result;
}

std::ostream& operator<<(std::ostream& output, const String& string) {
  output << string.Data();
  return output;
}

std::istream& operator>>(std::istream& input, String& string) {
  char character;
  string.Clear();
  while (input >> character) {
    string.PushBack(character);
  }
  return input;
}

String String::Join(const std::vector<String>& strings) {
  String result = strings[0];
  for (size_t i = 1; i < strings.size(); ++i) {
    result += *this;
    result += strings[i];
  }
  return result;
}

String operator+(const String& first, const String& second) {
  String result = first;
  result += second;
  return result;
}

String operator*(const String& string, const size_t multiplier) {
  String result(string);
  result *= multiplier;
  return result;
}

void Swap(size_t& num1, size_t& num2) {
  size_t temp = num1;
  num1 = num2;
  num2 = temp;
}

void Swap(char*& ptr1, char*& ptr2) {
  char* temp = ptr1;
  ptr1 = ptr2;
  ptr2 = temp;
}

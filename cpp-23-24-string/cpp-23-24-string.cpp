#include "cpp-23-24-string.hpp"

String::String(): capacity(0), size(0), arr(nullptr) {}

String::String(size_t sz, char character): capacity(Pow(2,sz / 2 + 1)), size(sz), arr(new char[capacity]) {
  std::memset(arr, character, size);
}

String::String(const char* other): capacity(Pow(2,std::strlen(other))), size(std::strlen(other)), arr(new char[capacity]) {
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

void String::Clear() {

}



void String::Swap(String& other) {
  ::Swap(capacity, other.capacity);
  ::Swap(size, other.size);
  ::Swap(arr, other.arr);
}








size_t Pow(size_t number, size_t power) {
  for(int i = 0; i < power; ++i) {
    number *= number;
  }
  return number;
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
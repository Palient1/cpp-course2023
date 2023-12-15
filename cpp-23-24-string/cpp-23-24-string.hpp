#pragma once
#include <cstring>
#include <iostream>
#include <vector>

class String {
 private:
  size_t capacity;
  size_t size;
  char* arr;
  const size_t capacity_multiplier = 2;

 public:
  String();
  String(size_t, char);
  String(const char*);
  String(const char*, size_t, size_t);
  String(const String&);
  String(const size_t);
  ~String();

  String& operator=(const String&);

  void Clear();

  void PushBack(char);

  void PopBack();

  void Resize(size_t);
  void Resize(size_t, char);

  void Reserve(size_t);

  void ShrinkToFit();

  void Swap(String&);

  char& operator[](size_t);
  const char& operator[](size_t) const;

  char& Front();
  const char& Front() const;
  char& Back();
  const char& Back() const;

  bool Empty() const;

  size_t Size() const;

  size_t Capacity() const;

  const char* Data() const;

  bool operator==(const String&) const;
  bool operator<(const String&) const;
  bool operator<=(const String&) const;
  bool operator>(const String&) const;
  bool operator>=(const String&) const;
  bool operator!=(const String&) const;

  std::vector<String> Split(const String& delim = " ") const;

  String Join(const std::vector<String>&) const;

  String& operator+=(const String&);

  String& operator*=(const size_t);

  void MemoryRelocation(size_t);
};

String operator*(const String&, const size_t);

std::istream& operator>>(std::istream&, String&);
std::ostream& operator<<(std::ostream&, const String&);

String operator+(const String&, const String&);

void Swap(size_t&, size_t&);
void Swap(char*&, char*&);

void StringCopy(char*, const char*, size_t);

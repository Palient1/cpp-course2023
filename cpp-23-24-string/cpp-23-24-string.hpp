#pragma once
#include <cstring>
#include <vector>

class String {
  size_t capacity;
  size_t size;
  char* arr;
  const size_t capacity_multiplier = 2;
 public:
  String();

  String(size_t, char);

  String(const char*);

  String(const String&);

  String& operator=(const String&);

  ~String();

  void Clear();

  void PushBack(char);

  void PopBack();

  void Resize(size_t);

  void Resize(size_t, char);

  void Reserve(size_t);

  void ShrinkToFit();

  void Swap(String&);

  char& operator[](size_t);

  char operator[](size_t) const;

  char& Front();

  char Front() const;

  char& Back();

  char Back() const;

  bool Empty();

  size_t Size();

  size_t Capacity();

  char* Data();

  std::vector<String> Split(const String&);



  String& operator+=(String);
};

String operator+(String&, String&);

void Swap(size_t&, size_t&);

void Swap(char*, char*);
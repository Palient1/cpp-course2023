#pragma once
#include <cstring>

class String {
  size_t capacity;
  size_t size;
  char* arr;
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
};

size_t Pow(size_t, size_t);

void Swap(size_t&, size_t&);

void Swap(char*, char*);
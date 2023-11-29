#pragma once
#include <cstddef>

class RingBuffer {
  size_t const cap;
  int* const arr;
  size_t start;
  size_t end;
  size_t size;

 public:
  explicit RingBuffer(size_t capacity)
      : cap(capacity), arr(new int[cap]), end(0), start(0), size(0) {}
  ~RingBuffer() { delete[] arr; }

  size_t Size() const { return size; }

  bool Empty() const {
    if (size != 0) {
      return false;
    }
    return true;
  }

  bool TryPush(int element) {
    if (size == cap) {
      return false;
    }
    arr[end] = element;
    end = (end + 1) % cap;
    size++;
    return true;
  }

  bool TryPop(int* element) {
    if (size == 0) {
      return false;
    }
    *element = arr[start];
    start = (start + 1) % cap;
    size--;
    return true;
  }
};
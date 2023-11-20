#include <utility>

std::pair<int, const int*> Range(int from, int to, int step = 1) {
  if (from == to || step == 0) {
    return {0, nullptr};
  }
  if ((from > to && step > 0) || (from < to && step < 0) ) {
    return {0, nullptr};
  }

  int size = (to - from) / step;
  if ((to - from) % step != 0) {
    size++;
  }
  int* arr = new int[size];

  for (int i = 0; i < size; ++i) {
    arr[i] = from + i * step;
  }

  return {size, arr};
}
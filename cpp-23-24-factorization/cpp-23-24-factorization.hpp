#pragma once
#include <cmath>
#include <vector>

std::vector<int> Factorize(int num) {
  std::vector<int> result;
  int i = static_cast<int>(std::sqrt(num)) + 1;
  for (int j = 2; j < i; ++j) {
    while (num % j == 0) {
      num /= j;
      result.push_back(j);
    }
  }
  if (num != 1) {
    result.push_back(num);
  }
  return result;
}

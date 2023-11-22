#pragma once

#include <algorithm>

/*
 * Верните 0 если и только если треугольник невозможно построить
 * Верните 1 если и только если треугольник вырожденный
 * Верните 2 если и только если треугольник остроугольный
 * Верните 3 если и только если треугольник прямоугольный
 * Верните 4 если и только если треугольник тупоугольный
 */

int Max(int a, int b, int c) {
  if (a > b && a > c) {
    return a;
  }
  if (b > a && b > c) {
    return b;
  }
  return c;
}

int Cos(long double a, long double b, long double c) {
  if (static_cast<long double>(1) == (a / c) * (a / c) + (b / c) * (b / c)) {
    return 0;
  }
  if (static_cast<long double>(1) > (a / c) * (a / c) + (b / c) * (b / c)) {
    return -1;
  }
  return 1;
}

int WhichTriangle(int a, int b, int c) {
  int max = Max(a, b, c);
  if (max < a + b + c - max) {
    int counter = 0;
    do {
      if (Cos(a, b, c) < 0) {
        return 4;
      }
      if (Cos(a, b, c) == 0) {
        return 3;
      }
      counter++;
      std::swap(a, b);
      std::swap(b, c);
    } while (counter < 3);
    return 2;
  }
  if (max == a + b + c - max) {
    return 1;
  }
  return 0;
}

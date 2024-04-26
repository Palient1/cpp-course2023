#pragma once

#include <algorithm>
#include <cstddef>
#include <vector>

template <size_t N, size_t M, typename T = int64_t>
class Matrix {
 public:
  Matrix() : matrix_(N, std::vector<T>(M, T())) {}

  explicit Matrix(std::vector<std::vector<T>> vector) : matrix_(vector) {}

  explicit Matrix(const T& elem) : matrix_(N, std::vector<T>(M, T(elem))) {}

  Matrix<M, N, T> Transposed() const {
    Matrix<M, N, T> result;
    for (size_t row_num = 0; row_num < N; ++row_num) {
      for (size_t col_num = 0; col_num < M; ++col_num) {
        result(row_num, col_num) = matrix_[col_num][row_num];
      }
    }
    return result;
  }

  Matrix& operator+=(const Matrix<N, M, T>& matrix) {
    for (size_t row_num = 0; row_num < N; ++row_num) {
      for (size_t col_num = 0; col_num < M; ++col_num) {
        matrix_[row_num][col_num] += matrix.matrix_[row_num][col_num];
      }
    }
    return *this;
  }

  Matrix& operator-=(const Matrix<N, M, T>& matrix) {
    for (size_t row_num = 0; row_num < N; ++row_num) {
      for (size_t col_num = 0; col_num < M; ++col_num) {
        matrix_[row_num][col_num] -= matrix.matrix_[row_num][col_num];
      }
    }
    return *this;
  }

  Matrix& operator*=(const T& elem) {
    for (size_t row_num = 0; row_num < N; ++row_num) {
      for (size_t col_num = 0; col_num < M; ++col_num) {
        matrix_[row_num][col_num] *= elem;
      }
    }
    return *this;
  }

  bool operator==(const Matrix& matrix) const {
    for (size_t row_num = 0; row_num < N; ++row_num) {
      for (size_t col_num = 0; col_num < M; ++col_num) {
        if (matrix_[row_num][col_num] != matrix.matrix_[row_num][col_num]) {
          return false;
        }
      }
    }
    return true;
  }

  Matrix<N, M, T> operator+(const Matrix<N, M, T>& mat) const {
    Matrix<N, M, T> temp = *this;
    return temp += mat;
  }

  Matrix<N, M, T> operator-(const Matrix<N, M, T>& mat) const {
    Matrix<N, M, T> temp = *this;
    return temp -= mat;
  }

  Matrix<N, M, T> operator*(const T& elem) const {
    Matrix<N, M, T> temp = *this;
    return temp *= elem;
  }

  template <size_t P>
  Matrix<N, P, T> operator*(const Matrix<M, P, T>& mat) const {
    Matrix<N, P, T> result;
    for (size_t row_num = 0; row_num < N; row_num++) {
      for (size_t col_num = 0; col_num < P; col_num++) {
        result(row_num, col_num) = 0;
        for (size_t k = 0; k < M; k++) {
          result(row_num, col_num) += matrix_[row_num][k] * mat(k, col_num);
        }
      }
    }
    return result;
  }

  T operator()(const size_t& row_num, const size_t& col_num) const {
    return matrix_[row_num][col_num];
  }

  T& operator()(const size_t& row_num, const size_t& col_num) {
    return matrix_[row_num][col_num];
  }

  T Trace() { return TraceMat(*this); }

 private:
  std::vector<std::vector<T>> matrix_;
};

// Square matrix

template <size_t N, typename T>
T TraceMat(const Matrix<N, N, T>& matrix) {
  T result = {};
  for (size_t row_num = 0; row_num < N; ++row_num) {
    result += matrix(row_num, row_num);
  }
  return result;
}

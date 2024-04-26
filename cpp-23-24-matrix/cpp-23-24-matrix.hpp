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

  T operator()(const size_t& row_num, const size_t& col_num) const {
    return matrix_[row_num][col_num];
  }

  T& operator()(const size_t& row_num, const size_t& col_num) {
    return matrix_[row_num][col_num];
  }

  T Trace() { return TraceMat(*this); }

  template <size_t P>
  Matrix<N, P, T> operator*=(Matrix<M, P, T> mat) {
    return MultMat(*this, mat);
  }

  friend Matrix operator+(const Matrix<N, M, T>& mat1,
                          const Matrix<N, M, T>& mat2);
  friend Matrix operator-(const Matrix<N, M, T>& mat1,
                          const Matrix<N, M, T>& mat2);
  friend Matrix operator*(const Matrix<N, M, T>& mat, const T& elem);
  friend Matrix operator*(const T& elem, const Matrix<N, M, T>& mat);
  template <size_t P>
  friend Matrix<N, P, T> operator*(const Matrix<N, M, T>& mat1,
                                   const Matrix<M, P, T>& mat2);

 private:
  std::vector<std::vector<T>> matrix_;
};

// Equal size matrix

template <size_t N, size_t M, typename T = int64_t>
Matrix<N, M, T> operator+(const Matrix<N, M, T>& mat1,
                          const Matrix<N, M, T>& mat2) {
  return mat1 += mat2;
}

template <size_t N, size_t M, typename T = int64_t>
Matrix<N, M, T> operator-(const Matrix<N, M, T>& mat1,
                          const Matrix<N, M, T>& mat2) {
  return mat1 -= mat2;
}

template <size_t N, size_t M, typename T = int64_t>
Matrix<N, M, T> operator*(const Matrix<N, M, T>& mat, const T& elem) {
  return mat *= elem;
}

template <size_t N, size_t M, typename T = int64_t>
Matrix<N, M, T> operator*(const T& elem, const Matrix<N, M, T>& mat) {
  return mat *= elem;
}

// Square matrix

template <size_t N, typename T>
T TraceMat(const Matrix<N, N, T>& matrix) {
  T result = {};
  for (size_t row_num = 0; row_num < N; ++row_num) {
    result += matrix(row_num, row_num);
  }
  return result;
}

// Able to multiply matrix

template <size_t N, size_t M, size_t P, typename T>
Matrix<N, P, T> MultMat(const Matrix<N, M, T>& mat1,
                        const Matrix<M, P, T>& mat2) {
  Matrix<N, P, T> temp;
  for (size_t row_num = 0; row_num < N; row_num++) {
    for (size_t col_num = 0; col_num < P; col_num++) {
      temp(row_num, col_num) = 0;
      for (size_t k = 0; k < M; k++) {
        temp(row_num, col_num) += mat1(row_num, k) * mat2(k, col_num);
      }
    }
  }
  return temp;
}

template <size_t N, size_t M, size_t P, typename T>
Matrix<N, P, T> operator*(const Matrix<N, M, T>& mat1,
                          const Matrix<M, P, T>& mat2) {
  return (mat1 *= mat2);
}

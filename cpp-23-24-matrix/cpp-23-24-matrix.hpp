#pragma once

#include <algorithm>
#include <vector>
#include <cmath>

template<size_t N, size_t M, typename T = int64_t>
class Matrix {
 public:
  Matrix() : matrix_(N, std::vector<T>(M, {})) {}

  explicit Matrix(std::vector<std::vector<T>> vector) : matrix_(N, vector) {}

  explicit Matrix(const T& elem) : matrix_(N, std::vector<T>(M, {elem})) {}

  Matrix Transposed() const {
    Matrix<M, N, T> result;
    for (int i = 0; i < N; ++i) {
      for (int j = 0; j < M; ++j) {
        result.matrix_[i][j] = matrix_[j][i];
      }
    }
    return result;
  }

  Matrix& operator+=(const Matrix<N, M, T>& matrix) {
    for (int i = 0; i < N; ++i) {
      for (int j = 0; j < M; ++j) {
        matrix_[i][j] += matrix.matrix_[i][j];
      }
    }
    return *this;
  }

  Matrix& operator-=(const Matrix<N, M, T>& matrix) {
    for (int i = 0; i < N; ++i) {
      for (int j = 0; j < M; ++j) {
        matrix_[i][j] -= matrix.matrix_[i][j];
      }
    }
    return *this;
  }

  Matrix& operator*=(const T& elem) {
    for (int i = 0; i < N; ++i) {
      for (int j = 0; j < M; ++j) {
        matrix_[i][j] *= elem;
      }
    }
    return *this;
  }

  bool operator==(const Matrix& matrix) const {
    for (int i = 0; i < N; ++i) {
      for (int j = 0; j < M; ++j) {
        if (matrix_[i][j] != matrix.matrix_[i][j]) {
          return false;
        }
      }
    }
    return true;
  }

  T operator()(const size_t& i, const size_t& j) const {
    return matrix_[i][j];
  }

  T& operator()(const size_t& i, const size_t& j) {
    return matrix_[i][j];
  }

  T Trace() {
    return TraceMat(*this);
  }

  template<size_t P>
  Matrix<N, P, T> operator*=(Matrix<M, P, T> mat) {
    return MultMat(*this, mat);
  }

friend Matrix operator+(const Matrix<N, M, T>& mat1, const Matrix<N, M, T>& mat2);
friend Matrix operator-(const Matrix<N, M, T>& mat1, const Matrix<N, M, T>& mat2);
friend Matrix operator*(const Matrix<N, M, T>& mat, const T& elem);
friend Matrix operator*(const T& elem, const Matrix<N, M, T>& mat);
template<size_t P>
friend Matrix<N, P, T> operator*(Matrix<N, M, T> mat1, Matrix<M, P, T> mat2);

 private:
  std::vector<std::vector<T>> matrix_;
};

// Equal size matrix

template<size_t N, size_t M, typename T = int64_t>
Matrix<N, M, T> operator+(const Matrix<N, M, T>& mat1, const Matrix<N, M, T>& mat2) {
  return mat1 += mat2;
}

template<size_t N, size_t M, typename T = int64_t>
Matrix<N, M, T> operator-(const Matrix<N, M, T>& mat1, const Matrix<N, M, T>& mat2) {
  return mat1 -= mat2;
}

template<size_t N, size_t M, typename T = int64_t>
Matrix<N, M, T> operator*(const Matrix<N, M, T>& mat, const T& elem) {
  return mat *= elem;
}

template<size_t N, size_t M, typename T = int64_t>
Matrix<N, M, T> operator*(const T& elem, const Matrix<N, M, T>& mat) {
  return mat *= elem;
}

// Square matrix

template<size_t N, typename T>
T TraceMat(const Matrix<N, N, T>& matrix) {
  T result = {};
  for (int i = 0; i < N; ++i) {
    result += matrix(i, i);
  }
  return result;
}

// Able to multiply matrix

template<size_t N, size_t M, size_t P, typename T>
Matrix<N, P, T> MultMat(const Matrix<N, M, T>& mat1, const Matrix<M, P, T>& mat2) {
  Matrix<N, P, T> temp;
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < P; j++) {
      temp(i, j) = 0;
      for (int k = 0; k < M; k++) {
        temp(i, j) += mat1(i, k) * mat2(k, j);
      }
    }
  }
  return temp;
}

template<size_t N, size_t M, size_t P, typename T>
Matrix<N, P, T> operator*(Matrix<N, M, T> mat1, Matrix<M, P, T> mat2) {
  return (mat1 *= mat2);
}

void OuterSquare(int** arr, int counter, int i, int j, int size) {
  for (int m = 0; m < size; ++m, ++counter) {
    arr[i][j + m] = counter;
  }
  j += size - 1;
  i += 1;
  for (int n = 0; n < size - 2; ++n, ++counter) {
    arr[i + n][j] = counter;
  }
  i += size - 2;
  for (int m = 0; m < size; ++m, ++counter) {
    arr[i][j - m] = counter;
  }
  j -= size - 1;
  i -= 1;
  for (int n = 0; n < size - 2; ++n, ++counter) {
    arr[i - n][j] = counter;
  }
}

int** MakeSpiral(int n) {
  int** arr = new int*[n];
  for (int i = 0; i < n; ++i) {
    arr[i] = new int[n];
  }
  int counter = 1;
  int iteration = n / 2 + n % 2;
  int i = 0;
  int j = 0;
  for (i, j, counter,  iteration, n; iteration > 0;
       --iteration, ++i, ++j, counter += (n - 1) * 4, n -= 2) {
    OuterSquare(arr, counter, i, j, n);
  }
  return arr;
}

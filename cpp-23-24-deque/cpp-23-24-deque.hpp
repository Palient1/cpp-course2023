#include <algorithm>
#include <cstring>
#include <stdexcept>
#include <vector>

template <typename T>
class Deque {
 private:
  static const size_t kBucketSize = 16;
  size_t size_;
  size_t first_;
  std::vector<T*> buckets_;

 public:
  template <bool IsConst>
  class Iterator {
   private:
    using deque_pointer =
        typename std::conditional<IsConst, const Deque*, Deque*>::type;
    size_t index_;
    deque_pointer deque_;

   public:
    // Usings

    using value_type = std::conditional_t<IsConst, const T, T>;
    using pointer = value_type*;
    using iterator_category = std::random_access_iterator_tag;
    using reference = value_type&;
    using difference_type = std::ptrdiff_t;

    // Constructors

    Iterator(const Iterator& other)
        : deque_(other.deque_), index_(other.index_) {}
    Iterator(size_t index, deque_pointer deque)
        : deque_(deque), index_(index) {}

    // Cast

    operator Iterator<true>() { return Iterator<true>(index_, deque_); }

    // Arithmetic operators with numbers

    Iterator& operator+=(difference_type delta) {
      index_ += delta;
      return *this;
    }
    Iterator operator+(difference_type delta) const {
      Iterator copy = *this;
      copy += delta;
      return copy;
    }
    Iterator& operator++() {
      *this += 1;
      return *this;
    }
    Iterator operator++(int) {
      Iterator copy = *this;
      *this += 1;
      return copy;
    }
    Iterator& operator-=(difference_type delta) {
      *this += -delta;
      return *this;
    }
    Iterator operator-(difference_type delta) const {
      Iterator copy = *this;
      copy -= delta;
      return copy;
    }
    Iterator operator--(int) {
      Iterator copy = *this;
      *this -= 1;
      return copy;
    }
    Iterator& operator--() {
      *this -= 1;
      return *this;
    }

    // Arithmetic operator with iterator

    difference_type operator-(const Iterator& other) {
      return (index_ - other.index_);
    }

    // Comparison operators

    bool operator<(const Iterator& other) const {
      return (index_ < other.index_);
    }
    bool operator<=(const Iterator& other) const {
      return (*this < other || *this == other);
    }
    bool operator>(const Iterator& other) const {
      return (index_ > other.index_);
    }
    bool operator>=(const Iterator& other) const {
      return (*this < other || *this == other);
    }
    bool operator==(const Iterator& other) const {
      return (index_ == other.index_);
    }
    bool operator!=(const Iterator& other) const { return !(*this == other); }

    // Dereference operators

    reference operator*() const {
      return *(deque_->buckets_[index_ / kBucketSize] + index_ % kBucketSize);
    }
    reference operator*() {
      return *(deque_->buckets_[index_ / kBucketSize] + index_ % kBucketSize);
    }
    pointer operator->() const {
      return deque_->buckets_[index_ / kBucketSize] + index_ % kBucketSize;
    }
    pointer operator->() {
      return deque_->buckets_[index_ / kBucketSize] + index_ % kBucketSize;
    }

    //

    Iterator& operator=(const Iterator& other) {
      Iterator copy = other;
      std::swap(index_, copy.index_);
      std::swap(deque_, copy.deque_);
      return *this;
    }
  };

  // Usings

  using iterator = Iterator<false>;
  using const_iterator = Iterator<true>;
  using reverse_iterator = std::reverse_iterator<iterator>;
  using const_reverse_iterator = std::reverse_iterator<const_iterator>;

  // Constructors and destructor

  Deque() : size_(0), first_(0), buckets_(1) {
    buckets_[0] = reinterpret_cast<T*>(new char[sizeof(T) * kBucketSize]);
  }

  Deque(const Deque& other)
      : size_(other.size_),
        first_(other.first_),
        buckets_(other.buckets_.size()) {
    for (size_t i = 0; i < other.buckets_.size(); ++i) {
      buckets_[i] = reinterpret_cast<T*>(new char[sizeof(T) * kBucketSize]);
      for (size_t j = 0; j < kBucketSize; ++j) {
        new (buckets_[i / kBucketSize] + i % kBucketSize + j)
            T(*(other.buckets_[i / kBucketSize] + i % kBucketSize + j));
      }
    }
  }

  Deque(const size_t& count)
      : size_(count), first_(0), buckets_(count / kBucketSize + 1) {
    for (size_t i = 0; i < buckets_.size(); ++i) {
      buckets_[i] = reinterpret_cast<T*>(new char[sizeof(T) * kBucketSize]);
    }

    size_t counter = 0;
    try {
      for (size_t i = 0; i < count; ++i) {
        new (buckets_[i / kBucketSize] + i % kBucketSize) T();
      }
    } catch (...) {
      for (size_t i = 0; i < buckets_.size(); ++i) {
        delete[] buckets_[i];
        for (size_t j = 0; j < kBucketSize; ++j) {
          (buckets_[i / kBucketSize] + i % kBucketSize + j)->~T();
        }
      }
      size_ = 0;
      throw;
    }
  }

  Deque(const size_t& count, const T& value)
      : size_(count), first_(0), buckets_(count / kBucketSize + 1) {
    for (size_t i = 0; i < buckets_.size(); ++i) {
      buckets_[i] = reinterpret_cast<T*>(new char[sizeof(T) * kBucketSize]);
    }

    size_t counter = 0;
    try {
      for (size_t i = 0; i < count; ++i) {
        new (buckets_[i / kBucketSize] + i % kBucketSize) T(value);
        ++counter;
      }
    } catch (...) {
      for (size_t i = 0; i < buckets_.size(); ++i) {
        delete[] buckets_[i];
        for (size_t j = 0; j < kBucketSize; ++j) {
          (buckets_[i / kBucketSize] + i % kBucketSize + j)->~T();
        }
      }
      size_ = 0;
      throw;
    }
  }

  ~Deque() {
    for (size_t i = 0; i < buckets_.size(); ++i) {
      delete[] buckets_[i];
      for (size_t j = 0; j < kBucketSize; ++j) {
        (buckets_[i / kBucketSize] + i % kBucketSize + j)->~T();
      }
    }
  }

  //

  Deque& operator=(const Deque& other) {
    Deque copy(other);
    std::swap(first_, copy.first_);
    std::swap(size_, copy.size_);
    std::swap(buckets_, copy.buckets_);
    return *this;
  }
  size_t size() const { return size_; }
  bool empty() const { return size_ == 0; };

  // Element access operators

  const T& operator[](const size_t& index) const {
    return buckets_[(first_ + index) / kBucketSize]
                   [(first_ + index) % kBucketSize];
  }
  T& operator[](const size_t& index) {
    return buckets_[(first_ + index) / kBucketSize]
                   [(first_ + index) % kBucketSize];
  }

  const T& at(const size_t& index) const {
    if (index >= size_) {
      throw std::out_of_range("Invalid index");
    }
    return buckets_[(first_ + index) / kBucketSize]
                   [(first_ + index) % kBucketSize];
  }
  T& at(const size_t& index) {
    if (index >= size_) {
      throw std::out_of_range("Invalid index");
    }
    return buckets_[(first_ + index) / kBucketSize]
                   [(first_ + index) % kBucketSize];
  }

  // Modify elements operators

  void push_back(const T& value) {
    if (first_ + size_ == buckets_.size() * kBucketSize) {
      reallocate();
    }

    new (buckets_[(first_ + size_) / kBucketSize] +
         ((first_ + size_) % kBucketSize)) T(value);

    ++size_;
  }

  void pop_back() {
    (buckets_[(first_ + size_ - 1) / kBucketSize] + (size_ - 1) % kBucketSize)
        ->~T();
    --size_;
  }

  void push_front(const T& value) {
    if (first_ == 0) {
      reallocate();
    }

    try {
      new (buckets_[(first_ - 1) / kBucketSize] + (first_ - 1) % kBucketSize)
          T(value);
    } catch (...) {
      throw;
    }
    --first_;
    ++size_;
  }

  void pop_front() {
    (buckets_[(first_) / kBucketSize] + (first_) % kBucketSize)->~T();
    ++first_;
    --size_;
  }

  // Iterators methods

  iterator begin() { return iterator(first_, this); }
  const_iterator begin() const { return const_iterator(first_, this); }
  const_iterator cbegin() const { return const_iterator(first_, this); }
  reverse_iterator rbegin() { return reverse_iterator(end()); }
  const_reverse_iterator rbegin() const {
    return const_reverse_iterator(end());
  }
  const_reverse_iterator crbegin() const {
    return const_reverse_iterator(cend());
  }

  iterator end() { return iterator(first_ + size_, this); }
  const_iterator end() const { return const_iterator(first_ + size_, this); }
  const_iterator cend() const { return const_iterator(first_ + size_, this); }
  reverse_iterator rend() { return reverse_iterator(begin()); }
  const_reverse_iterator rend() const {
    return const_reverse_iterator(begin());
  }
  const_reverse_iterator crend() const {
    return const_reverse_iterator(cbegin());
  }

  //

  void insert(iterator target, const T& value) {
    if (target == begin()) {
      push_front(value);
      return;
    }
    if (target == end()) {
      push_back(value);
      return;
    }
    if (first_ + size_ == kBucketSize * buckets_.size()) {
      reallocate();
    }

    push_back(value);
    reverse_iterator rtarget = std::reverse_iterator(target);
    for (reverse_iterator it = rbegin(); it != rtarget - 1; ++it) {
      std::swap(*it, *(it + 1));
    }
  }

  void erase(iterator target) {
    if (target == begin()) {
      pop_front();
      return;
    }
    if (target == end() - 1) {
      pop_back();
      return;
    }

    for (iterator it = target; it < end() - 1; ++it) {
      std::swap(*it, *(it + 1));
    }

    pop_back();
  }

 private:
  void reallocate() {
    // Moving
    if (size_ <= buckets_.size() / 2) {
      // Move right
      if (first_ / kBucketSize < buckets_.size() / 4) {
        for (auto from = (first_ + size_) / kBucketSize,
                  to = buckets_.size() - buckets_.size() / 4;
             from >= first_ / kBucketSize; --from, --to) {
          std::swap(from, to);
        }
      }
      // Move right
      if ((first_ + size()) / kBucketSize >
          buckets_.size() - buckets_.size() / 4) {
        for (auto from = first_ / kBucketSize,
                  to = buckets_.size() / 4;
             from <= (first_ + size()) / kBucketSize; ++from, ++to) {
          std::swap(from, to);
        }
      }
    }

    // Reallocate
    std::vector<T*> new_buckets(3 * buckets_.size());
    for (size_t i = 0; i < new_buckets.size(); ++i) {
      if (buckets_.size() <= i && i < 2 * buckets_.size()) {
        new_buckets[i] = buckets_[i - buckets_.size()];
      } else {
        new_buckets[i] =
            reinterpret_cast<T*>(new char[sizeof(T) * kBucketSize]);
      }
    }
    first_ += kBucketSize * buckets_.size();
    buckets_ = new_buckets;
  }
};

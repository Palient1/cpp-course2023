#include <algorithm>
#include <stdexcept>
#include <vector>

template <typename T>
class Deque {
 private:
  static const size_t kBucketSize = 16;
  size_t size_;
  size_t first_;
  std::vector<T*> buckets_;

  void reallocate() {
    std::vector<T*> new_vec(3 * buckets_.size());
    for (size_t i = 0; i < new_vec.size(); ++i) {
      if (buckets_.size() <= i && i < 2 * buckets_.size()) {
        new_vec[i] = buckets_[i - buckets_.size()];
      } else {
        new_vec[i] = reinterpret_cast<T*>(new char[sizeof(T) * kBucketSize]);
      }
    }
    first_ += kBucketSize * buckets_.size();
    buckets_ = new_vec;
  }

 public:
  template <bool IsConst>
  class Iterator {
   private:
    using iterator_typename =
        typename std::conditional<IsConst,
                                  typename std::vector<T*>::const_iterator,
                                  typename std::vector<T*>::iterator>::type;
    size_t bucket_num_;
    size_t index_;
    iterator_typename start_;
    T* value_;

   public:
    // Usings

    using value_type = std::conditional_t<IsConst, const T, T>;
    using pointer = value_type*;
    using iterator_category = std::random_access_iterator_tag;
    using reference = value_type&;
    using difference_type = std::ptrdiff_t;

    // Constructors

    Iterator() : start_(nullptr), value_(nullptr), bucket_num_(0), index_(0) {}
    Iterator(const iterator_typename& other)
        : bucket_num_(other.bucket_num_),
          index_(other.index_),
          start_(other.start_),
          value_(other.value_) {}
    Iterator(size_t bucket_num, size_t index, iterator_typename start)
        : bucket_num_(bucket_num),
          index_(index),
          start_(start),
          value_(start_[bucket_num_] + index_) {}

    // Cast

    operator Iterator<true>() {
      return Iterator<true>(bucket_num_, index_, start_);
    }

    // Arithmetic operators with numbers

    Iterator& operator+=(difference_type delta) {
      size_t position = bucket_num_ * kBucketSize + index_ + delta;
      bucket_num_ = position / kBucketSize;
      index_ = position % kBucketSize;
      value_ = start_[bucket_num_] + index_;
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
      return (bucket_num_ - other.bucket_num_) * kBucketSize + index_ -
             other.index_;
    }

    // Comparison operators

    bool operator<(const Iterator& other) const {
      return (bucket_num_ < other.bucket_num_ && index_ < other.index_);
    }
    bool operator<=(const Iterator& other) const {
      return (*this < other || *this == other);
    }
    bool operator>(const Iterator& other) const {
      return (bucket_num_ > other.bucket_num_ && index_ > other.index_);
    }
    bool operator>=(const Iterator& other) const {
      return (*this < other || *this == other);
    }
    bool operator==(const Iterator& other) const {
      return (bucket_num_ == other.bucket_num_ && index_ == other.index_);
    }
    bool operator!=(const Iterator& other) const { return !(*this == other); }

    // Dereference operators

    reference operator*() const { return *value_; }
    reference operator*() { return *value_; }
    pointer operator->() const { return value_; }
    pointer operator->() { return value_; }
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
      buckets_(size_ / kBucketSize + 1) {
    for (size_t i = 0; i < other.buckets_.size(); ++i) {
      buckets_[i] = reinterpret_cast<T*>(new char[sizeof(T) * kBucketSize]);
      memcpy(buckets_[i], other.buckets_[i], sizeof(T) * kBucketSize);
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
      for (size_t i = 0; i < counter; ++i) {
        (buckets_[i / kBucketSize] + i % kBucketSize)->~T();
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
      for (size_t i = 0; i < counter; ++i) {
        (buckets_[i / kBucketSize] + i % kBucketSize)->~T();
      }
      size_ = 0;
      throw;
    }
  }

  ~Deque() {
    for (size_t i = 0; i < buckets_.size(); ++i) {
      delete[] buckets_[i];
      (buckets_[(first_ + i) / kBucketSize] + (first_ + i) % kBucketSize)->~T();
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

    try {
      new (buckets_[(first_ + size_) / kBucketSize] +
           ((first_ + size_) % kBucketSize)) T(value);
    } catch (...) {
      throw;
    }

    size_++;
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

  iterator begin() {
    return iterator(first_ / kBucketSize, first_ % kBucketSize,
                    buckets_.begin());
  }
  const_iterator begin() const {
    return const_iterator(first_ / kBucketSize, first_ % kBucketSize,
                          buckets_.begin());
  }
  const_iterator cbegin() const {
    return const_iterator(first_ / kBucketSize, first_ % kBucketSize,
                          buckets_.begin());
  }
  reverse_iterator rbegin() { return reverse_iterator(end()); }
  const_reverse_iterator rbegin() const {
    return const_reverse_iterator(end());
  }
  const_reverse_iterator crbegin() const {
    return const_reverse_iterator(cend());
  }

  iterator end() {
    return iterator((first_ + size_) / kBucketSize,
                    (first_ + size_) % kBucketSize, buckets_.begin());
  }
  const_iterator end() const {
    return const_iterator((first_ + size_) / kBucketSize,
                          (first_ + size_) % kBucketSize, buckets_.begin());
  }
  const_iterator cend() const {
    return const_iterator((first_ + size_) / kBucketSize,
                          (first_ + size_) % kBucketSize, buckets_.begin());
  }
  reverse_iterator rend() { return reverse_iterator(begin()); }
  const_reverse_iterator rend() const {
    return const_reverse_iterator(begin() + 1);
  }
  const_reverse_iterator crend() const {
    return const_reverse_iterator(cbegin() + 1);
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

    reverse_iterator rtarget = std::reverse_iterator(target);
    for (reverse_iterator from = rbegin(), to = rbegin(); from <= rtarget;
         ++from, ++to) {
      std::swap(*to, *from);
    }
    new (&(*target)) T(value);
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

    target->~T();

    for (reverse_iterator from = rbegin(), to = from + 1;
         from != std::reverse_iterator(target) - 1;
         ++from, ++to) {
      std::swap(*to, *from);
    }

    (end() - 1)->~T();
    --size_;
  }
};

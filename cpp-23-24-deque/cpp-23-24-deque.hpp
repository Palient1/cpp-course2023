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

  template<bool IsConst>
  class Iterator {
   private:
    typename std::conditional<IsConst,
                              typename std::vector<T*>::iterator,
                              typename std::vector<T*>::const_iterator> begin_;
    T* value_;
    size_t bucket_num_;
    size_t index_;

   public:

    // Usings

    using value_type = T;
    using pointer = typename std::conditional<IsConst, const T*, T*>;
    using iterator_category = std::random_access_iterator_tag;
    using reference = typename std::conditional<IsConst, const T&, T&>;

    // Constructors

    Iterator() : begin_(nullptr), value_(nullptr), bucket_num_(0), index_(0) {}
    Iterator(const Iterator& other) : begin_(other.begin_), value_(other.value_),
                                      bucket_num_(other.bucket_num_), index_(other.index_) {}

    // Arithmetic operators with numbers

    Iterator& operator+=(const size_t& delta) {
      size_t position = bucket_num_ * kBucketSize + index_ + delta;
      bucket_num_ = position / kBucketSize;
      index_ = position % kBucketSize;
      value_ = begin_[index_];
    }
    Iterator& operator+(const size_t& delta) {
      *this += delta;
    }
    Iterator& operator++() {
      *this += 1;
    }
    Iterator& operator-=(const size_t& delta) {
      *this += -delta;
    }
    Iterator& operator-(const size_t& delta) {
      *this -= delta;
    }
    Iterator& operator--() {
      *this -= 1;
    }

    // Arithmetic operator with Iterator

    size_t operator-(const Iterator& other) {
      return abs((bucket_num_ - other.bucket_num_) * kBucketSize + index_ - other.index_);
    }

    // Comparison operators

    bool operator<(const Iterator& other) const {
      return (bucket_num_ < other.bucket_num_ &&
          index_ < other.index_);
    }
    bool operator<=(const Iterator& other) const {
      return (*this < other ||
          *this == other);
    }
    bool operator>(const Iterator& other) const {
      return (bucket_num_ > other.bucket_num_ &&
          index_ > other.index_);
    }
    bool operator>=(const Iterator& other) const {
      return (*this < other ||
          *this == other);
    }
    bool operator==(const Iterator& other) const {
      return (bucket_num_ == other.bucket_num_ &&
          index_ == other.index_);
    }
    bool operator!=(const Iterator& other) const {
      return *this != other;
    }

    // Dereference operators

    reference operator*() {
      return *value_;
    }
    pointer operator->() {
      return value_;
    }
  };


 public:

  // Constructors and destructor

  Deque() : size_(0), first_(0), buckets_(1) {
    buckets_[0] = reinterpret_cast<T*>(new char[sizeof(T) * kBucketSize]);
  }

  Deque(const Deque& other) : size_(other.size_), first_(other.first_), buckets_(other.buckets_) {}

  Deque(const size_t& count) : size_(count), first_(0), buckets_(count / kBucketSize + 1) {
    for (size_t i = 0; i < buckets_.size(); ++i) {
      buckets_[i] = reinterpret_cast<T*>(new char[sizeof(T) * kBucketSize]);
    }
    for (size_t i = 0; i < count; ++i) {
      new(buckets_[i / kBucketSize] + i % kBucketSize) T();
    }
  }

  Deque(const size_t& count, const T& value) : size_(count), first_(0), buckets_(count / kBucketSize + 1) {
    for (size_t i = 0; i < buckets_.size(); ++i) {
      buckets_[i] = reinterpret_cast<T*>(new char[sizeof(T) * kBucketSize]);
    }
    for (size_t i = 0; i < count; ++i) {
      new(buckets_[i / kBucketSize] + i % kBucketSize) T(value);
    }
  }

  ~Deque() {
    for (size_t i = 0; i < buckets_.size(); ++i) {
      delete[] buckets_[i];
      (buckets_[(first_ + i) / kBucketSize] + (first_ + i) % kBucketSize)->~T();
    }
  }

  //

  void operator=(const Deque& other) {
    size_ = other.size_;
    first_ = other.first_;
    buckets_ = other.buckets_;
  }
  size_t size() const { return size_; }
  bool empty() const { return size_ == 0; };

  // Element access operators

  const T& operator[](const size_t& index) const {
    return buckets_[(first_ + index) / kBucketSize][(first_ + index) % kBucketSize];
  }
  T& operator[](const size_t& index) {
    return buckets_[(first_ + index) / kBucketSize][(first_ + index) % kBucketSize];
  }

  const T& at(const size_t& index) const {
    if (index >= size_) {
      throw std::out_of_range("Invalid index");
    }
    return buckets_[(first_ + index) / kBucketSize][(first_ + index) % kBucketSize];
  }
  T& at(const size_t& index) {
    if (index >= size_) {
      throw std::out_of_range("Invalid index");
    }
    return buckets_[(first_ + index) / kBucketSize][(first_ + index) % kBucketSize];
  }

  // Modify elements operators

  void push_back(const T& value) {
    if (first_ + size_ == buckets_.size() * kBucketSize) {
      reallocate();
    }
    new(buckets_[(first_ + size_) / kBucketSize] +
        ((first_ + size_) % kBucketSize))
        T(value);
    size_++;
  }

  void pop_back() {
    (buckets_[(first_ + size_) / kBucketSize] +
        (first_ + size_) % kBucketSize)->~T();
    size_--;
  }

  void push_front(const T& value) {
    if (first_ == 0) {
      reallocate();
    }
    new(buckets_[(first_ - 1) / kBucketSize] +
        (first_ - 1) % kBucketSize)
        T(value);
    first_--;
  }

  void pop_front() {
    buckets_[first_]->~T();
    first_++;
  }

};
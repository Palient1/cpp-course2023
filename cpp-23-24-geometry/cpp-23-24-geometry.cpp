#include "cpp-23-24-geometry.hpp"

int64_t LineEquation(const Point& point, const Point& start, const Point& end) {
  return (point.GetX() * (end.GetY() - start.GetY()) +
          point.GetY() * (start.GetX() - end.GetX()) +
          (start.GetY() * end.GetX() - start.GetX() * end.GetY()));
}

int64_t PointsDistance(const Point& point1, const Point& point2) {
  return ((point1.GetX() - point2.GetX()) * (point1.GetX() - point2.GetX()) +
          (point1.GetY() - point2.GetY()) * (point1.GetY() - point2.GetY()));
}

int64_t Area(const Point& point1, const Point& point2, const Point& point3) {
  Vector p1p2 = {point2.GetX() - point1.GetX(), point2.GetY() - point1.GetY()};
  Vector p2p3 = {point3.GetX() - point2.GetX(), point3.GetY() - point2.GetY()};
  Vector p3p1 = {point1.GetX() - point3.GetX(), point1.GetY() - point3.GetY()};
  return (p1p2 ^ p2p3) + (p2p3 ^ p3p1) + (p3p1 ^ p1p2);
}

// VECTOR

// CONSTRUCTORS

Vector::Vector() : x_(0), y_(0) {}
Vector::Vector(const int64_t& x_coord, const int64_t& y_coord)
    : x_(x_coord), y_(y_coord) {}
Vector::Vector(const Vector& vector) : x_(vector.x_), y_(vector.y_) {}
Vector::Vector(const Point& point) : x_(point.GetX()), y_(point.GetY()) {}

// PUBLIC METHODS

int64_t Vector::GetX() const { return x_; }
int64_t Vector::GetY() const { return y_; }

// OPERATORS

Vector& Vector::operator=(const Vector& vector) {
  x_ = vector.x_;
  y_ = vector.y_;
  return *this;
}

Vector& Vector::operator+=(const Vector& vector) {
  x_ += vector.x_;
  y_ += vector.y_;
  return *this;
}

Vector& Vector::operator-=(const Vector& vector) { return *this += -vector; }

Vector& Vector::operator*=(const int& number) {
  x_ *= number;
  y_ *= number;
  return *this;
}

Vector operator-(const Vector& vector) {
  Vector result = {-vector.x_, -vector.y_};
  return result;
}

Vector operator+(const Vector& vector1, const Vector& vector2) {
  Vector result = vector1;
  result += vector2;
  return result;
}

Vector operator-(const Vector& vector1, const Vector& vector2) {
  Vector result = vector1;
  result -= vector2;
  return result;
}

int64_t operator*(const Vector& vector1, const Vector& vector2) {
  return vector1.x_ * vector2.x_ + vector1.y_ * vector2.y_;
}

int64_t operator^(const Vector& vector1, const Vector& vector2) {
  return vector1.x_ * vector2.y_ - vector1.y_ * vector2.x_;
}

Vector operator*(const Vector& vector, const int& number) {
  Vector result = vector;
  result *= number;
  return result;
}

Vector operator*(const int& number, Vector const& vector) {
  Vector result = vector;
  result *= number;
  return result;
}

// POINT

// OWN METHODS

Point::Point(const int64_t& x_coord, const int64_t& y_coord)
    : x_(x_coord), y_(y_coord) {}

int64_t Point::GetX() const { return x_; }
int64_t Point::GetY() const { return y_; }

// VIRTUAL METHODS

void Point::Move(const Vector& vector) {
  x_ += vector.GetX();
  y_ += vector.GetY();
}

bool Point::ContainsPoint(const Point& point) const {
  return x_ == point.GetX() && y_ == point.GetY();
}

bool Point::CrossSegment(const Segment& segment) const {
  Vector vector1 = {x_ - segment.GetA().GetX(), y_ - segment.GetA().GetY()};
  Vector vector2 = {x_ - segment.GetB().GetX(), y_ - segment.GetB().GetY()};
  if ((vector1 ^ vector2) != 0) {
    return false;
  }
  return ((segment.GetA().GetX() <= x_ && x_ <= segment.GetB().GetX()) ||
          (segment.GetB().GetX() <= x_ && x_ <= segment.GetA().GetX())) &&
         ((segment.GetA().GetY() <= y_ && y_ <= segment.GetB().GetY()) ||
          (segment.GetB().GetY() <= y_ && y_ <= segment.GetA().GetY()));
}

IShape* Point::Clone() { return new Point(*this); }

// ADDITIONAL METHOD

Point operator-(const Point& point1, const Point& point2) {
  Point result = {point1.GetX() - point2.GetX(), point1.GetY() - point2.GetY()};
  return result;
}

// SEGMENT

// OWN METHODS

Segment::Segment(const Point& start, const Point& end) : a_(start), b_(end) {}

Point Segment::GetA() const { return a_; }
Point Segment::GetB() const { return b_; }

// VIRTUAL METHODS

void Segment::Move(const Vector& vector) {
  a_.Move(vector);
  b_.Move(vector);
}

bool Segment::ContainsPoint(const Point& point) const {
  return point.CrossSegment(*this);
}

bool Segment::CrossSegment(const Segment& segment) const {
  Vector vector1 = {b_.GetX() - a_.GetX(), b_.GetY() - a_.GetY()};
  Vector vector2 = {segment.GetB().GetX() - segment.GetA().GetX(),
                    segment.GetB().GetY() - segment.GetA().GetY()};

  if (this->ContainsPoint(segment.GetA()) ||
      this->ContainsPoint(segment.GetB()) || segment.ContainsPoint(a_) ||
      segment.ContainsPoint(b_)) {
    return true;
  }
  if ((vector1 ^ vector2) == 0) {
    return false;
  }
  if (LineEquation(segment.GetA(), a_, b_) *
          LineEquation(segment.GetB(), a_, b_) >
      0) {
    return false;
  }
  return (LineEquation(a_, segment.GetA(), segment.GetB()) *
                  LineEquation(b_, segment.GetA(), segment.GetB()) <
              0 &&
          LineEquation(segment.GetA(), a_, b_) *
                  LineEquation(segment.GetB(), a_, b_) <
              0);
}

IShape* Segment::Clone() { return new Segment(*this); }

// LINE

// OWN METHODS

Line::Line(const Point& start, const Point& end) : a_(start), b_(end) {}

int64_t Line::GetA() const { return (b_.GetY() - a_.GetY()); }

int64_t Line::GetB() const { return (a_.GetX() - b_.GetX()); }

int64_t Line::GetC() const {
  return (a_.GetY() * b_.GetX() - a_.GetX() * b_.GetY());
}

// VIRTUAL METHODS

void Line::Move(const Vector& vector) {
  a_.Move(vector);
  b_.Move(vector);
}

bool Line::ContainsPoint(const Point& point) const {
  return (((point.GetX() - a_.GetX()) * (b_.GetY() - a_.GetY())) ==
          ((point.GetY() - a_.GetY()) * (b_.GetX() - a_.GetX())));
}

bool Line::CrossSegment(const Segment& segment) const {
  return (LineEquation(segment.GetA(), a_, b_) *
              LineEquation(segment.GetB(), a_, b_) <=
          0);
}

IShape* Line::Clone() { return new Line(*this); }

// RAY

// OWN METHODS

Ray::Ray(const Point& start, const Point& guiding_vector)
    : o_(start), a_(guiding_vector) {}

Point Ray::GetA() const { return o_; }

Vector Ray::GetVector() const {
  Vector result = {a_.GetX() - o_.GetX(), a_.GetY() - o_.GetY()};
  return result;
}

// VIRTUAL METHODS

void Ray::Move(const Vector& vector) {
  o_.Move(vector);
  a_.Move(vector);
}

bool Ray::ContainsPoint(const Point& point) const {
  Line ray_line = {o_, a_};
  Point normal_vector = {ray_line.GetA(), ray_line.GetB()};
  return (LineEquation(point, o_, a_) == 0 &&
          (LineEquation(a_, o_, normal_vector) *
               LineEquation(point, o_, normal_vector) >=
           0));
}

bool Ray::CrossSegment(const Segment& segment) const {
  Vector ray_vec = {a_.GetX() - o_.GetX(), a_.GetY() - o_.GetY()};
  Vector seg_vec = {segment.GetA().GetX() - segment.GetB().GetX(),
                    segment.GetA().GetY() - segment.GetB().GetX()};
  Vector seg_vec1 = {segment.GetA().GetX() - o_.GetX(),
                     segment.GetA().GetY() - o_.GetY()};
  Vector seg_vec2 = {segment.GetB().GetX() - o_.GetX(),
                     segment.GetB().GetY() - o_.GetY()};
  if ((this->ContainsPoint(segment.GetA()) ||
      this->ContainsPoint(segment.GetA()))) {
    return true;
  }
  if ((ray_vec ^ seg_vec) == 0) {
    return false;
  }
  if (Area(a_, segment.GetA(), o_) <
        0 ||
      Area(a_, segment.GetB(), o_) <
        0) {
    return false;
  }
  return (seg_vec1 * seg_vec > 0) ||
          (seg_vec2 * seg_vec > 0);
}

IShape* Ray::Clone() { return new Ray(*this); }

// CIRCLE

// OWN METHODS

Circle::Circle(const Point& point, const int64_t& radius)
    : o_(point), r_(radius) {}

Point Circle::GetCentre() const { return o_; }

int64_t Circle::GetRadius() const { return r_; }

// VIRTUAL METHODS

void Circle::Move(const Vector& vector) { o_.Move(vector); }

bool Circle::ContainsPoint(const Point& point) const {
  if (point.GetX() == o_.GetX() && point.GetY() == o_.GetY()) {
    return true;
  }
  return (((point.GetX() - o_.GetX()) * (point.GetX() - o_.GetX())) +
          ((point.GetY() - o_.GetY()) * (point.GetY() - o_.GetY()))) <= r_ * r_;
}

bool Circle::CrossSegment(const Segment& segment) const {
  Line line = {segment.GetA(), segment.GetB()};
  if (PointsDistance(segment.GetA(), o_) < (r_ * r_) &&
      PointsDistance(segment.GetB(), o_) < (r_ * r_)) {
    return false;
  }
  return ((line.GetA() * o_.GetX() + line.GetB() * o_.GetY() + line.GetC()) *
          (line.GetA() * o_.GetX() + line.GetB() * o_.GetY() + line.GetC())) <=
         r_ * r_ * (line.GetA() * line.GetA() + line.GetB() * line.GetB());
}

IShape* Circle::Clone() { return new Circle(*this); }

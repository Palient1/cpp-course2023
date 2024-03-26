#include "cpp-23-24-geometry.hpp"

int64_t detMat(int64_t a, int64_t b, int64_t c, int64_t d) {
  return (a * c - b * d);
}

// VECTOR

// CONSTRUCTORS

Vector::Vector() : x(0), y(0) {};
Vector::Vector(int64_t x, int64_t y) : x(x), y(y) {};


// PUBLIC METHODS

int64_t Vector::GetX() const {
  return x;
}
int64_t Vector::GetY() const {
  return y;
}


// OPERATORS

Vector& Vector::operator=(const Vector& vector) = default;

Vector& Vector::operator+= (const Vector& vector) {
  x += vector.x;
  y += vector.y;
  return *this;
}

Vector& Vector::operator-= (const Vector& vector) {
  return *this += -vector;
}

Vector& Vector::operator*= (const int& number) {
  x *= number;
  y *= number;
  return *this;
}

Vector operator-(const Vector& vector) {
  Vector result = {-vector.x, -vector.y};
  return result;
}

Vector operator+ (const Vector& vector1, const Vector& vector2) {
  Vector result = vector1;
  result += vector2;
  return result;
}

Vector operator- (const Vector& vector1, const Vector& vector2) {
  Vector result = vector1;
  result -= vector2;
  return result;
}

int64_t operator* (const Vector& vector1, const Vector& vector2) {
  return vector1.x * vector2.x + vector1.y * vector2.y;
}

int64_t operator^ (const Vector& vector1, const Vector& vector2) {
  return vector1.x * vector2.y - vector1.y * vector2.x;
}

Vector operator* (const Vector& vector, const int& number) {
  Vector result = vector;
  result *= number;
  return result;
}

Vector operator* (const int& number, Vector const& vector) {
  Vector result = vector;
  result *= number;
  return result;
}




// POINT

// OWN METHODS

int64_t Point::GetX() const {
  return x;
}
int64_t Point::GetY() const {
  return y;
}


// VIRTUAL METHODS

void Point::Move(const Vector& vector) {
  x += vector.GetX();
  y += vector.GetY();
}

bool Point::ContainsPoint(const Point& point) const {
  return x == point.GetX() && y == point.GetY();
}

bool Point::CrossSegment(const Segment& segment) const {
  return (((x - segment.GetA().GetX()) * (segment.GetB().GetY() - segment.GetA().GetY())) ==
          ((y - segment.GetA().GetY()) * (segment.GetB().GetX() - segment.GetA().GetX()))) &&
         ((segment.GetA().GetX() <= x && x <= segment.GetB().GetX()) ||
          (segment.GetA().GetY() <= y && y <= segment.GetB().GetY()));
}

IShape* Point::Clone() {
  return new Point(*this);
}




// SEGMENT

// OWN METHODS

Point Segment::GetA() const {
  return a;
}
Point Segment::GetB() const {
  return b;
}


// VIRTUAL METHODS

void Segment::Move(const Vector& vector) {
  a.Move(vector);
  b.Move(vector);
}

bool Segment::ContainsPoint(const Point& point) const {
  return point.CrossSegment(*this);
}

bool Segment::CrossSegment(const Segment& segment) const {
  Vector vector1 = {b.GetX() - a.GetX(), b.GetY() - a.GetY()};
  Vector vector2 = {segment.GetB().GetX() - segment.GetA().GetX(), segment.GetB().GetY() - segment.GetA().GetY()};
  return ((vector1 ^ vector2) == 0 && (this->ContainsPoint(segment.GetA()) || this->ContainsPoint(segment.GetB())) ||
          detMat(b.GetY() - a.GetY(), b.GetX() - a.GetX(),
                 segment.GetB().GetY() - segment.GetA().GetY(), segment.GetB().GetX() - segment.GetA().GetX()) != 0);
}

IShape* Segment::Clone() {
  return new Segment(*this);
}


#include "cpp-23-24-geometry.hpp"

int64_t DetMat(int64_t a, int64_t b, int64_t c, int64_t d) {
  return (a * c - b * d);
}

int64_t LineEquation(const Point& x, const Point& a, const Point& b) {
  return (x.GetX() * (b.GetY() - a.GetY()) + x.GetY() * (a.GetX() - b.GetX()) +
          (a.GetY() * b.GetX() - a.GetX() * b.GetY()));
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

Point::Point(int64_t x, int64_t y) : x(x), y(y) {}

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

// ADDITIONAL METHOD

Point operator-(const Point& a, const Point& b) {
  Point result = {a.GetX() - b.GetX(), a.GetY() - b.GetY()};
  return result;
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
          DetMat(b.GetY() - a.GetY(), b.GetX() - a.GetX(),
                 segment.GetB().GetY() - segment.GetA().GetY(), segment.GetB().GetX() - segment.GetA().GetX()) != 0);
}

IShape* Segment::Clone() {
  return new Segment(*this);
}




// LINE

// OWN METHODS

Line::Line(const Point& a, const Point& b) : a(a), b(b) {}

int64_t Line::GetA() const {
  return (b.GetY() - a.GetY());
}

int64_t Line::GetB() const {
  return (a.GetX() - b.GetX());
}

int64_t Line::GetC() const {
  return (a.GetY() * b.GetY() - a.GetX() * b.GetY());
}

// VIRTUAL METHODS

void Line::Move(const Vector& vector) {
  a.Move(vector);
  b.Move(vector);
}

bool Line::ContainsPoint(const Point& point) const {
  return (((point.GetX() - a.GetX()) * (b.GetY() - a.GetY())) ==
          ((point.GetY() - a.GetY()) * (b.GetX() - a.GetX())));
}

bool Line::CrossSegment(const Segment& segment) const {
  return (LineEquation(segment.GetA(), a, b) * LineEquation(segment.GetB(), a, b) <= 0);
}

IShape* Line::Clone() {
  return new Line(*this);
}




// RAY

// OWN METHODS

Point Ray::GetA() const {
  return o;
}

Vector Ray::GetVector() const {
  Vector result = {a.GetX() - o.GetX(), a.GetY() - o.GetY()};
  return result;
}


// VIRTUAL METHODS

void Ray::Move(const Vector& vector) {
  o.Move(vector);
  a.Move(vector);
}

bool Ray::ContainsPoint(const Point& point) const {
  Line rayLine = {o, a};
  Point normalVector = {rayLine.GetA(), rayLine.GetB()};
  return (LineEquation(point, o, a) == 0 &&
          (LineEquation(a, o, normalVector) * LineEquation(point, o, normalVector) >= 0));
}

bool Ray::CrossSegment(const Segment& segment) const {
  Line rayLine = {o, a};
  Line segmentLine = {segment.GetA(), segment.GetB()};
  int64_t detSystem = DetMat(rayLine.GetA(), rayLine.GetB(), segmentLine.GetA(), segmentLine.GetB());
  if (detSystem != 0) {
    return false;
  }
  Point intersection = {-DetMat(-rayLine.GetC(), rayLine.GetB(), -segmentLine.GetC(), segmentLine.GetB()) / detSystem,
                        -DetMat(rayLine.GetA(), -rayLine.GetC(), segmentLine.GetA(), -segmentLine.GetC()) / detSystem};
  return (segment.ContainsPoint(intersection) && this->ContainsPoint(intersection));
}

IShape* Ray::Clone() {
  return new Ray(*this);
}




// CIRCLE

// OWN METHODS

Point Circle::GetCentre() const {
  return o;
}

int64_t Circle::GetRadius() const {
  return r;
}


// VIRTUAL METHODS

void Circle::Move(const Vector& vector) {
  o.Move(vector);
}

bool Circle::ContainsPoint(const Point& point) const {
  return (((point.GetX() - o.GetX()) * (point.GetX() - o.GetX())) +
          ((point.GetY() - o.GetY()) * (point.GetY() - o.GetY()))) == r * r;
}

bool Circle::CrossSegment(const Segment& segment) const {
  Line line = {segment.GetA(), segment.GetB()};
  return ((line.GetA() * o.GetX() + line.GetB() * o.GetY() + line.GetC()) *
          (line.GetA() * o.GetX() + line.GetB() * o.GetY() + line.GetC())) /
          (line.GetA() * line.GetA() + line.GetB() * line.GetB()) <= r;
}

IShape* Circle::Clone() {
  return new Circle(*this);
}
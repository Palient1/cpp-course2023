#pragma once
#include <cstdint>

class Point;
class Segment;

int64_t DetMat(int64_t mat_a, int64_t mat_b, int64_t mat_c, int64_t mat_d);
int64_t CircleEquation(const Point& point, const Point& center, const int64_t& radius);

class Vector {
  int64_t x_;
  int64_t y_;

 public:
  Vector();
  Vector(const int64_t& x_coord, const int64_t& y_coord);
  Vector(const Vector& vector);
  Vector(const Point& point);

  int64_t GetX() const;
  int64_t GetY() const;

  Vector& operator=(const Vector& vector);
  Vector& operator+=(const Vector& vector);
  Vector& operator-=(const Vector& vector);
  Vector& operator*=(const int& number);
  friend Vector operator-(const Vector& vector);

  friend Vector operator+(const Vector& vector1, const Vector& vector2);
  friend Vector operator-(const Vector& vector1, const Vector& vector2);
  friend int64_t operator*(const Vector& vector1, const Vector& vector2);
  friend int64_t operator^(const Vector& vector1, const Vector& vector2);
  friend Vector operator*(const Vector& vector, const int& number);
  friend Vector operator*(const int& number, const Vector& vector);
};

class IShape {
 public:
  virtual void Move(const Vector& vector) = 0;
  virtual bool ContainsPoint(const Point& point) const = 0;
  virtual bool CrossSegment(const Segment& segment) const = 0;
  virtual IShape* Clone() = 0;
  virtual ~IShape() = default;
};

class Point : public IShape {
  int64_t x_;
  int64_t y_;

 public:
  Point(const int64_t& x_coord, const int64_t& y_coord);

  int64_t GetX() const;
  int64_t GetY() const;

  void Move(const Vector& vector) override;
  bool ContainsPoint(const Point& point) const override;
  bool CrossSegment(const Segment& segment) const override;
  IShape* Clone() override;
  friend Point operator-(const Point& point1, const Point& point2);
};

Point operator-(const Point& point1, const Point& point2);

class Segment : public IShape {
  Point a_;
  Point b_;

 public:
  Segment(const Point& start, const Point& end);

  Point GetA() const;
  Point GetB() const;

  void Move(const Vector& vector) override;
  bool ContainsPoint(const Point& point) const override;
  bool CrossSegment(const Segment& segment) const override;
  IShape* Clone() override;
};

int64_t LineEquation(const Point& point, const Point& start, const Point& end);

class Line : public IShape {
  Point a_;
  Point b_;

 public:
  Line(const Point& start, const Point& end);

  int64_t GetA() const;
  int64_t GetB() const;
  int64_t GetC() const;

  void Move(const Vector& vector) override;
  bool ContainsPoint(const Point& point) const override;
  bool CrossSegment(const Segment& segment) const override;
  IShape* Clone() override;
};

class Ray : public IShape {
  Point o_;
  Point a_;

 public:
  Ray(const Point& start, const Point& guiding_vector);

  Point GetA() const;
  Vector GetVector() const;

  void Move(const Vector& vector) override;
  bool ContainsPoint(const Point& point) const override;
  bool CrossSegment(const Segment& segment) const override;
  IShape* Clone() override;
};

class Circle : public IShape {
  Point o_;
  int64_t r_;

 public:
  Circle(const Point& point, const int64_t& radius);

  Point GetCentre() const;
  int64_t GetRadius() const;

  void Move(const Vector& vector) override;
  bool ContainsPoint(const Point& point) const override;
  bool CrossSegment(const Segment& segment) const override;
  IShape* Clone() override;
};

#pragma once
#include <cstdint>

int64_t detMat(int64_t, int64_t, int64_t, int64_t);


class Vector {
    int64_t x;
    int64_t y;

public:
    Vector();
    Vector(int64_t, int64_t);

    int64_t GetX() const;
    int64_t GetY() const;

    Vector& operator=(const Vector&);
    Vector& operator+= (const Vector&);
    Vector& operator-= (const Vector&);
    Vector& operator*= (const int&);
    friend Vector operator-(const Vector&);

    friend Vector operator+ (const Vector&, const Vector&);
    friend Vector operator- (const Vector&, const Vector&);
    friend int64_t operator* (const Vector&, const Vector&);
    friend int64_t operator^ (const Vector&, const Vector&);
    friend Vector operator* (const Vector&, const int&);
    friend Vector operator* (const int&, const Vector&);

};

class Point;
class Segment;

class IShape {
    virtual void Move(const Vector&);
    virtual bool ContainsPoint(const Point&) const;
    virtual bool CrossSegment(const Segment&) const;
    virtual IShape* Clone();
};

class Point : public IShape {
    int64_t x;
    int64_t y;

public:
    Point(int64_t, int64_t);

    int64_t GetX() const;
    int64_t GetY() const;

    void Move(const Vector&) override;
    bool ContainsPoint(const Point&) const override;
    bool CrossSegment(const Segment&) const override;
    IShape* Clone() override;
};
Point operator-(const Point&, const Point&);

class Segment : public IShape {
    Point a;
    Point b;

public:
    Point GetA() const;
    Point GetB() const;

    void Move(const Vector&) override;
    bool ContainsPoint(const Point&) const override;
    bool CrossSegment(const Segment&) const override;
    IShape* Clone() override;
};


int64_t LineEquation(const Point&, const Point&, const Point&);

class Line: public IShape {
    Point a;
    Point b;

public:
    Line(const Point&, const Point&);

    int64_t GetA() const;
    int64_t GetB() const;
    int64_t GetC() const;

    void Move(const Vector&) override;
    bool ContainsPoint(const Point&) const override;
    bool CrossSegment(const Segment&) const override;
    IShape* Clone() override;
};


class Ray: public IShape {
    Point o;
    Point a;

public:
    Point GetA() const;
    Vector GetVector() const;

    void Move(const Vector&) override;
    bool ContainsPoint(const Point&) const override;
    bool CrossSegment(const Segment&) const override;
    IShape* Clone() override;
};

class Circle : public IShape {
    Point o;
    int64_t r;

public:
    Point GetCentre() const;
    int64_t GetRadius() const;

    void Move(const Vector&) override;
    bool ContainsPoint(const Point&) const override;
    bool CrossSegment(const Segment&) const override;
    IShape* Clone() override;
};
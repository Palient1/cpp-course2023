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
    int64_t GetX() const;
    int64_t GetY() const;

    void Move(const Vector&) override;
    bool ContainsPoint(const Point&) const override;
    bool CrossSegment(const Segment&) const override;
    IShape* Clone() override;
};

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
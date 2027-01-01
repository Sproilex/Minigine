#pragma once

class Vector3{

public:
    float x,y,z;

public:
    Vector3() = default;
    Vector3( const float& value ) : x(value), y(value), z(value) {}
    Vector3( const float& x, const float& y, const float& z ): x(x), y(y), z(z) {}

    Vector3& PointTo( const Vector3& target );

    Vector3 operator+(const Vector3& right) const;
    Vector3& operator+=(const Vector3& right);

    Vector3 operator-(const Vector3& right) const;
    Vector3& operator-=(const Vector3& right);
    Vector3& operator*=(const float factor);

};
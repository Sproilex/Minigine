#include "Vector3.h"

Vector3 Vector3::operator+(const Vector3& right) const{

    return Vector3{ x + right.x, y + right.y, z + right.z };

}

Vector3& Vector3::operator+=(const Vector3& right){

    x += right.x;
    y += right.y;
    z += right.z;

    return *this;

}
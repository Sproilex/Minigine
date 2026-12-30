#pragma once

class Quaternion{

public:
    float x,y,z,w;

    Quaternion() = default;
    Quaternion( const float& value ) : x(value), y(value), z(value) {}
    Quaternion( const float& x, const float& y, const float& z, const float& w ): x(x), y(y), z(z), w(w) {}

};
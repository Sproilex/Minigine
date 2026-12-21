#pragma once

#include "Vector3.h"
#include "Quaternion.h"

class Transform{

private:
    Transform* m_parent = nullptr;
    Vector3 m_position;
    Quaternion m_rotation;
    Vector3 m_scale;

public:

    Transform();

    void SetPosition( Vector3& newPosition );
    void SetPosition( float& x, float& y, float& z );

    Vector3& GetPosition();

};
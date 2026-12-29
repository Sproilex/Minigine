#pragma once

#include "Component.h"
#include "Vector3.h"
#include "Quaternion.h"

class Transform : public Component{

private:
    Transform* m_parent = nullptr;
    Vector3 m_position;
    Quaternion m_rotation;
    Vector3 m_scale;

public:
    Transform( GameObject* owner );
    Transform( GameObject* owner, Transform* parent );

    void SetPosition( const Vector3& newPosition );
    void SetPosition( float x, float y, float z );

    Vector3& GetPosition();

    Transform& GetParent();
    void SetParent( Transform* parent );

};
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
    Transform() = default;
    Transform( GameObject* owner, Transform* parent = nullptr );

    void SetPosition( const Vector3& newPosition );
    void SetPosition( float x, float y, float z );

    void SetScale( const Vector3& newScale );
    void SetScale( float x, float y, float z );

    void SetRotation( const Quaternion& newRotation );
    void SetRotation( float x, float y, float z, float w );

    Vector3& GetPosition();
    Vector3& GetScale();
    Quaternion& GetRotation();

    Transform& GetParent();

};
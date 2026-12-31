#include "Transform.h"
#include <iostream>
#include "GameObject.h"

Transform::Transform( GameObject* owner, Transform* parent ) : Component(owner) {
    this->m_parent = parent;
}

Transform& Transform::GetParent(){
    return *this->m_parent;
}

void Transform::SetPosition( const Vector3& newPosition ){
    this->SetPosition( newPosition.x, newPosition.y, newPosition.z );
}

void Transform::SetPosition( float x, float y, float z ){
    this->m_position.x = x;
    this->m_position.y = y;
    this->m_position.z = z;
}


void Transform::SetScale( const Vector3& newScale ){
    this->SetScale( newScale.x, newScale.y, newScale.z );
}

void Transform::SetScale( float x, float y, float z ){
    this->m_scale.x = x;
    this->m_scale.y = y;
    this->m_scale.z = z;
}

void Transform::SetRotation( const Quaternion& newRotation ){
    this->SetRotation( newRotation.x, newRotation.y, newRotation.z, newRotation.w );
}

void Transform::SetRotation( float x, float y, float z, float w ){
    this->m_rotation.x = x;
    this->m_rotation.y = y;
    this->m_rotation.z = z;
    this->m_rotation.w = w;
}

Vector3& Transform::GetPosition(){
    return this->m_position;
}

Vector3& Transform::GetScale(){
    return this->m_scale;
}

Quaternion& Transform::GetRotation(){
    return this->m_rotation;
}
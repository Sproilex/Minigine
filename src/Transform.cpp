#include "Transform.h"
#include <iostream>
#include "GameObject.h"

Transform::Transform( GameObject* owner, Transform* parent ) : Component(owner) {

    this->m_parent = parent;

}

Transform& Transform::GetParent(){
    return *this->m_parent;
}

void Transform::SetParent( Transform* parent ){
    this->m_parent = parent;
}

void Transform::SetPosition( const Vector3& newPosition ){

    this->m_position = newPosition;

}

void Transform::SetPosition( float x, float y, float z ){

    this->m_position.x = x;
    this->m_position.y = y;
    this->m_position.z = z;

}

Vector3& Transform::GetPosition(){

    return this->m_position;

}
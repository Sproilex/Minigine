#include "Transform.h"

Transform::Transform( GameObject* owner, Transform* parent ) : Component(owner) {

    this->m_parent = parent;

}

Transform* Transform::getParent(){
    return this->m_parent;
}
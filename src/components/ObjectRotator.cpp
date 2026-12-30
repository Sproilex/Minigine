#include "ObjectRotator.h"
#include "../Quaternion.h"
#include "../GameObject.h"
#include <iostream>

void ObjectRotator::Update(){

    Quaternion& rot = this->GetGameObject().GetTransform().GetRotation();
    rot.x += m_speed;

}

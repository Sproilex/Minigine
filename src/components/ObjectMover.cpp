#include "ObjectMover.h"
#include "../Vector3.h"
#include "../GameObject.h"
#include <iostream>

void ObjectMover::Update(){

    Vector3 pos = Vector3(this->GetGameObject().GetTransform().GetPosition());

    pos += m_speed;

    this->GetGameObject().GetTransform().SetPosition( pos );

    std::cout << "Object " << this->GetGameObject().GetName() << " moved to X " << pos.x << std::endl;

}

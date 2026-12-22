#include "ObjectMover.h"
#include "../Vector3.h"
#include "../GameObject.h"
#include <iostream>

void ObjectMover::Update(){

    Vector3* pos = this->getGameObject()->getTransform()->GetPosition();

    std::cout << "Moving object " << this->getGameObject()->getName() << " from X " << pos->x << std::endl;
    pos->x += m_speed;

    this->getGameObject()->getTransform()->SetPosition( pos );

    std::cout << "Object " << this->getGameObject()->getName() << " moved to X " << pos->x << std::endl;

}

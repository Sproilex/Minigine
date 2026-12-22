#pragma once

#include "../Component.h"
#include <iostream>

class ObjectMover : public Component{

private:
    float m_speed;

public:
    ObjectMover( GameObject* owner, float speed ): Component(owner), m_speed(speed){}

    void Update() override;

};
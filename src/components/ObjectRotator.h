#pragma once

#include "../Component.h"
#include <iostream>
#include <memory>
#include "../Vector3.h"

class Component;

class ObjectRotator : public Component{

private:
    float m_speed;

public:
    ObjectRotator() = default;
    ObjectRotator( GameObject* owner, float speed ): Component(owner), m_speed(speed){}
    void Update() override;

};
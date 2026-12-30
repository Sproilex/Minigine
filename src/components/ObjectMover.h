#pragma once

#include "../Component.h"
#include <iostream>
#include <memory>
#include "../Vector3.h"

class Component;

class ObjectMover : public Component{

private:
    Vector3 m_speed;

public:
    ObjectMover() = default;
    ObjectMover( GameObject* owner, float speed ): Component(owner), m_speed(speed){}
    ObjectMover( GameObject* owner, const Vector3& speed  ): Component(owner), m_speed(speed){}

    void Update() override;

};
#pragma once

#include "../Component.h"
#include "../GameObject.h"
#include "../GameObjectRef.h"

class ObjectFollower: public Component{

    private:
        GameObjectRef m_target;
        const char* m_targetName;
        float m_speed;

    public:
        ObjectFollower( GameObject* owner, std::string_view targetName, float speed = 1.f ): 
            Component(owner), m_targetName(targetName.data()), m_speed(speed){}

        void Start() override;
        void Update() override;

};
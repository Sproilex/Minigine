#pragma once

#include "../Component.h"

class ObjectLifetime: public Component{

    private:
        float m_timespan;

    public:
        ObjectLifetime() : m_timespan(1.0f){};
        ObjectLifetime( GameObject* owner, float timespan ): Component(owner), m_timespan(timespan){}

        void Update() override;

};
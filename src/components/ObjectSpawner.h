#pragma once

#include "../Component.h"
#include "../GameObject.h"
#include "../GameObjectRef.h"

class ObjectSpawner: public Component{

    private:
        GameObjectRef m_target;
        const char* m_targetName;
        float m_spawnRate;

        float m_counter;

    public:
        ObjectSpawner( GameObject* owner, std::string_view targetName, float spawnRate = 1.f ): 
            Component(owner), m_targetName(targetName.data()), m_spawnRate(spawnRate){}

        void Start() override;
        void Update() override;

};
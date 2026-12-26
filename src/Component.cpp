#include "Component.h"
#include "GameObject.h"
#include <memory>

Component::Component(GameObject* owner) : m_gameobject(owner){
}

GameObject& Component::getGameObject(){
    return *this->m_gameobject;
}
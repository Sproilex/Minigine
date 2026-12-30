#include "Component.h"
#include "GameObject.h"
#include <memory>

Component::Component(GameObject* owner) : m_gameobject(owner){
}

void Component::SetGameObject( GameObject* newOwner ){
    this->m_gameobject = newOwner;
}

GameObject& Component::GetGameObject(){
    return *this->m_gameobject;
}
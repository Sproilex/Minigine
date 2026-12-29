#pragma once

#include "SerializableObject.h"

class Component;
class GameObject;

class SerializableComponent : public SerializableObject<GameObject>{

protected:
    GameObject* m_Target = nullptr;

public:

    bool Deserialize( TokenIterator start, TokenIterator end, GameObject& target){

        m_Target = &target;
        return SerializableObject::Deserialize( start, end, target );

    }

};
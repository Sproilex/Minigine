#pragma once

#include <cstdint>
#include "Utils/InstanceSlot.h"

class GameObject;

class GameObjectRef{

private:
    InstanceSlot* m_cachedSlot;
    std::uint32_t m_generation; 

    bool m_isValid = false;

public:

    GameObjectRef() = default;
    GameObjectRef( InstanceSlot* slot );
    GameObjectRef( std::uint32_t slotIdx );

    GameObject* Get();
    InstanceSlot* GetSlot();

    void AssignSlot( InstanceSlot* slot );

    explicit operator bool();

};
#pragma once

#include "GameObject.h"
#include <vector>
#include <unordered_map>
#include <memory>
#include "Utils/StringHash.h"
#include <string>
#include "Utils/InstanceSlot.h"
#include "GameObjectRef.h"
#include <cstdint>

class Scene{

private:
    std::vector<std::unique_ptr<InstanceSlot>> m_slots;
    std::vector<std::uint32_t> m_freeSlots;
    std::unordered_map<std::string, std::uint32_t, StringHash, std::equal_to<>> m_namedSlots;


private:
    InstanceSlot* GetFreeSlot( std::uint32_t& outIndex );
    InstanceSlot* CreateNewSlot();
    void FreeSlot( InstanceSlot* slot );

public:
    using InstanceIterator = std::vector<std::unique_ptr<InstanceSlot>>::iterator;

    GameObject& createGameObject( const char* name, Transform* parent = nullptr );
    void RegisterGameObject( GameObject* GO );

    void UnRegisterGameObject( const char* GOName );

    GameObjectRef FindGameObjectByName( std::string_view name );

    InstanceSlot* GetSlot( std::uint32_t idx );

    void GetInstances( InstanceIterator& outBegin, InstanceIterator& outEnd );
    
};
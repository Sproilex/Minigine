#include "Scene.h"
#include "Transform.h"

GameObject& Scene::createGameObject( const char* name, Transform* parent){

    GameObject* newGO = new GameObject(this, name, parent );

    GameObject& returnGO = *newGO;
    RegisterGameObject( newGO );

    return returnGO;

}

void Scene::RegisterGameObject( GameObject* GO ){

    std::uint32_t slotIdx;
    InstanceSlot* slot = GetFreeSlot( slotIdx );

    slot->instance = std::unique_ptr<GameObject>( GO );
    m_namedSlots.emplace( GO->GetName(), slotIdx );

    GO->SetSceneOwner( this );
    GO->Awake();

}

//Probably might need a rename to DeleteGameObject also
void Scene::UnRegisterGameObject( const char* GOName ){

    GameObjectRef ref = FindGameObjectByName( GOName );
    auto slot = ref.GetSlot();

    m_namedSlots.extract( GOName );

    FreeSlot( slot );

}

GameObjectRef Scene::FindGameObjectByName( std::string_view name ){

    auto it = m_namedSlots.find( name );

    if( it == m_namedSlots.end() ) return nullptr;

    auto slotIdx = it->second;

    return { slotIdx };

}

InstanceSlot* Scene::GetSlot( std::uint32_t idx ){

    if( idx > m_slots.size() ) return nullptr;
    return m_slots[idx].get();

}

InstanceSlot* Scene::GetFreeSlot( std::uint32_t& outIndex ){

    if( m_freeSlots.size() == 0 ) {
        outIndex = m_slots.size();
        return CreateNewSlot();
    }

    outIndex = m_freeSlots.at( m_freeSlots.size() - 1 );
    m_freeSlots.pop_back();

    return m_slots[outIndex].get();

}

InstanceSlot* Scene::CreateNewSlot(){

    m_slots.emplace_back( std::make_unique<InstanceSlot>() );
    uint32_t idx = m_slots.size() - 1;
    InstanceSlot* slot = m_slots.at( idx ).get();
    slot->m_ownIdx = idx;

    return slot;
    
}

void Scene::FreeSlot( InstanceSlot* slot ){

    slot->generation++;
    slot->instance->Destroy();
    slot->instance.release();   
    m_freeSlots.emplace_back( slot->m_ownIdx ); 

}

void Scene::GetInstances( InstanceIterator& outBegin, InstanceIterator& outEnd ){

    outBegin = m_slots.begin();
    outEnd = m_slots.end();

}
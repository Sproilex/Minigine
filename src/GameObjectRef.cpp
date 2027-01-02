#include "GameObjectRef.h"
#include "Game.h"

GameObjectRef::GameObjectRef( InstanceSlot* slot ){
    AssignSlot( slot );
}

GameObjectRef::GameObjectRef( std::uint32_t slotIdx ){
    
    auto slot = Game::Instance()->GetCurrentScene()->GetSlot( slotIdx );
    if( !slot ) return;

    AssignSlot( slot );

}

GameObject* GameObjectRef::Get(){

    if( !*this ) return nullptr;

    return m_cachedSlot->instance.get();

}

InstanceSlot* GameObjectRef::GetSlot(){
    if( !*this ) return nullptr;

    return m_cachedSlot;
}

GameObjectRef::operator bool() {
    if( !m_isValid || !m_cachedSlot ) return false;

    m_isValid = m_cachedSlot->generation == m_generation;

    return m_isValid;
}

void GameObjectRef::AssignSlot( InstanceSlot* slot ){

    m_generation = slot->generation;
    m_cachedSlot = slot;

    m_isValid = true;

}
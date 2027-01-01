#include "ObjectSpawner.h"
#include "Scene.h"
#include "../Game.h"

void ObjectSpawner::Start(){

    m_target = this->m_gameobject->GetSceneOwner()->FindGameObjectByName( m_targetName );

    m_counter = m_spawnRate;

}

void ObjectSpawner::Update(){

    if( m_target == nullptr ) return;

    m_counter -= Game::Instance()->GetDeltaTime();

    if( m_counter <= 0 ){

        m_counter = m_spawnRate;
        //Do Spawn

    }

}
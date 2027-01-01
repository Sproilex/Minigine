#include "ObjectFollower.h"
#include "Scene.h"
#include "../Game.h"

void ObjectFollower::Start(){

    m_target = this->m_gameobject->GetSceneOwner()->FindGameObjectByName( m_targetName );

}

void ObjectFollower::Update(){

    if( !m_target ) return;

    Vector3& pos = this->GetGameObject().GetTransform().GetPosition();
    Vector3& targetPos = this->GetGameObject().GetTransform().GetPosition();

    pos.PointTo( targetPos );
    pos *= m_speed * Game::Instance()->GetDeltaTime();

}
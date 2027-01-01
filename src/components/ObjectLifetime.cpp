#include "ObjectLifetime.h"
#include "../Game.h"

void ObjectLifetime::Update(){

    m_timespan -= Game::Instance()->GetDeltaTime();

    if( m_timespan <= 0 ){
        this->GetGameObject().Destroy();
    }

}
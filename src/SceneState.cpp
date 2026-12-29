#include "SceneState.h"

#include "GameObject.h"

int SceneState::InsertGameObject( GameObject&& object ){

    this->m_GameObject.push_back( std::move(object) );
    return -1;

}
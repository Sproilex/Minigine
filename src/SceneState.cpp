#include "SceneState.h"

#include "GameObject.h"

GameObject* SceneState::InsertGameObject( GameObject&& object ){

    this->m_GameObject.push_back( std::move(object) );
    return &this->m_GameObject.at( this->m_GameObject.size() - 1 );

}

GameObject* SceneState::GetGameObject( std::size_t at ){

    if( at >= this->m_GameObject.size() ) return nullptr;

    return &this->m_GameObject[ static_cast<int>(at) ];

}
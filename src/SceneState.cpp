#include "SceneState.h"

#include "GameObject.h"
#include "Scene.h"

GameObject* SceneState::InsertGameObject( GameObject&& object ){

    this->m_GameObject.push_back( std::make_unique<GameObject>( std::move(object) ) );
    return this->m_GameObject.at( this->m_GameObject.size() - 1 ).get();

}

bool SceneState::LoadIntoScene( Scene& target ){

    // target.objects = this->m_GameObject; // Avoiding this to avoid double O(n) loop

    for( const auto& ptr : target.Objects ){
        target.RegisterGameObject( ptr.second.get() );
    }

    return true;

}
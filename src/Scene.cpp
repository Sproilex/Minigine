#include "Scene.h"
#include "Transform.h"

GameObject& Scene::createGameObject( const char* name, Transform* parent){

    GameObject* newGO = new GameObject(this, name, parent );

    GameObject& returnGO = *newGO;
    RegisterGameObject( newGO );

    return returnGO;

}

void Scene::RegisterGameObject( GameObject* GO ){

    Objects.emplace(GO->GetName(), std::unique_ptr<GameObject>( GO ));
    GO->SetSceneOwner( this );
    GO->Awake();

}

void Scene::UnRegisterGameObject( const char* GOName ){

    auto GOIdx = Objects.extract( GOName );

    if( GOIdx.empty() ) return;

    auto GO = std::move(GOIdx.mapped());

    GO->Destroy();

    GameObject* GOptr = GO.release();

    delete GOptr;
    

}

GameObject* Scene::FindGameObjectByName( std::string_view name ){

    auto it = Objects.find( name );

    if( it == Objects.end() ) return nullptr;

    return it->second.get();

}
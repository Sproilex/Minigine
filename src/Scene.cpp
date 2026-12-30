#include "Scene.h"
#include "Transform.h"

GameObject& Scene::createGameObject( const char* name, Transform* parent){

    GameObject* newGO = new GameObject(this, name, parent );

    GameObject& returnGO = *newGO;
    RegisterGameObject( newGO );

    return returnGO;

}

void Scene::RegisterGameObject( GameObject* GO ){

    this->objects.push_back( std::make_unique<GameObject> (std::move(GO)));
    GO->SetSceneOwner( this );
    GO->Awake();

}
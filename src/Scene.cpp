#include "Scene.h"
#include "Transform.h"

GameObject& Scene::createGameObject( const char* name, Transform* parent){

    std::unique_ptr<GameObject> newGO = std::make_unique<GameObject>( this, name, parent );

    GameObject& returnGO = *newGO;
    this->objects.push_back( std::move(newGO) );

    return returnGO;

}
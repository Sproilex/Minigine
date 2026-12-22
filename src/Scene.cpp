#include "Scene.h"
#include "Transform.h"

GameObject* Scene::createGameObject( const char* name, Transform* parent){

    this->objects.push_back( std::make_unique<GameObject>( this, name, parent ) );
    return this->objects.back().get();

}
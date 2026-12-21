#include "Scene.h"

GameObject* Scene::createGameObject( const char* name ){

    this->objects.push_back( GameObject( name ) );
    return &this->objects.back();

}
#pragma once

#include "GameObject.h"
#include <vector>
#include <memory>

class Scene{

public:
    std::vector< std::unique_ptr<GameObject> > objects;

public:
    GameObject& createGameObject( const char* name, Transform* parent = nullptr );
    void RegisterGameObject( GameObject* GO );

};
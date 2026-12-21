#pragma once

#include "GameObject.h"
#include <vector>

class Scene{

public:
    std::vector<GameObject> objects;

public:
    GameObject* createGameObject(const char* name);

};
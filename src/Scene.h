#pragma once

#include "GameObject.h"
#include <vector>
#include <unordered_map>
#include <memory>
#include "Utils/StringHash.h"
#include <string>

class Scene{

public: 
    std::unordered_map<std::string, std::unique_ptr<GameObject>, StringHash, std::equal_to<>> Objects;

public:
    GameObject& createGameObject( const char* name, Transform* parent = nullptr );
    void RegisterGameObject( GameObject* GO );

    void UnRegisterGameObject( const char* GOName );

    GameObject* FindGameObjectByName( std::string_view name );
};
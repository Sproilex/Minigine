#pragma once

#include "Component.h"
#include "Transform.h"

#include <vector>
#include "string"

class Scene;

class GameObject{

private:
    Scene* m_sceneOwner;
    std::vector<Component> _components;
    Transform m_transform;
    std::string m_name;

public:
    GameObject( Scene* owner, const char* name = "New Gameobject", Transform* parent = nullptr );

    std::string& getName();

    Transform* getTransform();

    virtual void Start(){

    }

    virtual void Update(){

    }

};
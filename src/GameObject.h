#pragma once

#include "Component.h"
#include "Transform.h"

#include <vector>
#include "string"

class GameObject{

private:
    std::vector<Component> _components;
    Transform m_transform;
    std::string m_name;

public:
    GameObject( const char* name );

    std::string& getName();

    Transform& getTransform();

};
#include "GameObject.h"
#include <iostream>

GameObject::GameObject( const char* name ) : 
    m_name(name)
{

    std::cout << "Gameobject created with name " << name << std::endl;

}
#pragma once

#include <iostream>

class GameObject;

class Component{
    
protected:
    GameObject* m_gameobject = nullptr;

public:

    Component() = default;
    Component( GameObject* owner );

    virtual void Awake(){
        
    }

    virtual void Start(){
    }

    virtual void Update(){
    }

    void SetGameObject( GameObject* newOwner );
    GameObject& GetGameObject();

};
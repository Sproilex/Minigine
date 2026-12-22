#pragma once

class GameObject;

class Component{
    
private:
    GameObject* m_gameobject;

public:

    Component( GameObject* owner ) : m_gameobject(owner){};

    virtual void Start(){
    }

    virtual void Update(){
    }

    GameObject* getGameObject();

};
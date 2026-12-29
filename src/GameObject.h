#pragma once

#include "Transform.h"

#include <vector>
#include "string"
#include <memory>
#include <utility>
#include <type_traits>

class Scene;
class Component;

class GameObject{

private:
    Scene* m_sceneOwner;
    std::vector<std::unique_ptr<Component>> _components;
    Transform m_transform;
    std::string m_name;

public:
    GameObject( const char* name = "New Gameobject");
    GameObject( Scene* owner, const char* name = "New Gameobject", Transform* parent = nullptr );

    std::string& getName();
    void SetName( std::string& name );

    Transform& getTransform();
    void setTransform( Transform& newTransform );

    virtual void Awake();

    virtual void Start();

    virtual void Update();

    template< typename T, typename... Args >
    T& AddComponent(Args&&... args){

        static_assert(std::is_base_of_v<Component, T>, "T must derive from Component class");

        auto component = std::make_unique<T>( this, std::forward<Args>(args)... );

        T& ref = *component;
        _components.push_back( std::move(component) );

        return ref;

    }

};
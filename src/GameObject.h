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
    std::vector<std::unique_ptr<Component>> m_components;
    Transform m_transform;
    std::string m_name; 

    bool m_isInitialized;
    bool m_PendingDestroy;

public:
    GameObject( const char* name = "New Gameobject");
    GameObject( Scene* owner, const char* name = "New Gameobject", Transform* parent = nullptr );

    void SetSceneOwner( Scene* scene );
    Scene* GetSceneOwner(){ return m_sceneOwner; };

    std::string& GetName();
    void SetName( std::string& name );

    Transform& GetTransform();
    void setTransform( Transform& newTransform );

    void Awake();

    void Start();

    void Update();

    template< typename T, typename... Args >
    T& AddComponent(Args&&... args){

        static_assert(std::is_base_of_v<Component, T>, "T must derive from Component class");

        auto component = std::make_unique<T>( this, std::forward<Args>(args)... );

        T& ref = *component;
        m_components.push_back( std::move(component) );

        return ref;

    }

    void Destroy();

};
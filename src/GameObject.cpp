#include "GameObject.h"
#include "Scene.h"
#include <iostream>

GameObject::GameObject( const char* name ) : GameObject( nullptr, name ) {}

GameObject::GameObject( Scene* owner, const char* name, Transform* parent ) :
    m_sceneOwner(owner),m_transform(Transform(this, parent)), m_name(name)
{
    std::cout << "Gameobject created with name " << name << std::endl;
}

Transform& GameObject::GetTransform(){
    return this->m_transform;
}

void GameObject::setTransform( Transform& newTransform ){
    this->m_transform = newTransform;
}

std::string& GameObject::GetName(){
    return this->m_name;
}

void GameObject::SetName( std::string& name ){

    this->m_name.copy( name.data(), name.length() );

}

void GameObject::Awake(){
    for( auto& component : m_components )
            component.get()->Awake();
}

void GameObject::Start(){
    m_isInitialized = true;
    for( auto& component : m_components )
            component.get()->Start();
}

void GameObject::Update(){
    if( !m_isInitialized ) Start();

    for( auto& component : m_components )
            component.get()->Update();
}

void GameObject::SetSceneOwner( Scene* scene ){
    this->m_sceneOwner = scene;
}

void GameObject::Destroy(){

    if( m_PendingDestroy ) return; //Critical to avoid Destroying loop

    m_PendingDestroy = true;
    m_sceneOwner->UnRegisterGameObject( m_name.data() );

}
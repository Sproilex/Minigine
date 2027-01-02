#include "Game.h"
#include <iostream>
#include <memory>
#include "SceneState.h"
#include "SceneDeserializer.h"
#include "./components/ObjectMover.h"

int Game::Init( GameOptions& options ){

    if( !options.ScenePath.empty() ){

        SceneDeserializer deserializer;
        SceneState state;
        deserializer.DeserializeFromFile( options.ScenePath, state );

        state.LoadIntoScene( this->scene );

    }

    return 1;

}


int Game::Start(){

    return 1;

}

int Game::Loop(){

    Scene::InstanceIterator start;
    Scene::InstanceIterator end;
    scene.GetInstances( start, end );

    for( auto i = start; i < end; i++ ){
        i->get()->instance->Update();
    }

    return 0;

}

int Game::Stop(){

    return 1;

}

Scene* Game::GetCurrentScene(){
    return &this->scene;
}
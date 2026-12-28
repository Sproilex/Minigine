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

    }

    return 1;

}


int Game::Start(){

    GameObject& myObj = scene.createGameObject("Testing");
    myObj.AddComponent<ObjectMover>(Vector3{5, 2, 0});

    for( auto& eachGO : scene.objects ){
        eachGO.get()->Start();
    }

    return 1;

}

int Game::Loop(){

    for( auto& eachGO : scene.objects ){
        eachGO.get()->Update();
    }

    return 0;

}

int Game::Stop(){

    return 1;

}
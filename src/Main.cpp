#include <iostream>
#include "Scene.h"

int main(){

    Scene scene;
    GameObject* newOjb = scene.createGameObject("Testing");
    GameObject* newObj2 = scene.createGameObject("Testing2", newOjb->getTransform() );

    std::cout << "Obj with name " << newObj2->getName() << " has as parent " << newObj2->getTransform()->getParent()->getGameObject()->getName() << std::endl;

}
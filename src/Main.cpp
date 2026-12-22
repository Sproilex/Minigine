#include <iostream>
#include "Game.h"

int main(){

    Game game;

    if( game.Init() != 1 ) return -1;

    if( game.Start() != 1 ) return -2;

    int loopResult = 1;
    do{
        loopResult = game.Loop();
    }while(loopResult == 1);

    game.Stop();

}
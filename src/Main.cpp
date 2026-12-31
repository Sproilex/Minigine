#include <iostream> 

#include <optional>
#include "CommandParser.h"
#include "Game.h"

int main( int argC, char* argv[] ){

    auto options = CommandParser::TryParseCommandsToGameOptions(argC, argv);

    if( !options.has_value() ) return -1;

    Game* game = Game::Instance();

    if( game->Init( options.value() ) != 1 ) return -1;

    if( game->Start() != 1 ) return -2;

    int loopResult = 1;
    do{
        loopResult = game->Loop();
    }while(loopResult == 1);

    game->Stop();

}
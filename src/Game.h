#pragma once

#include "Scene.h"

struct GameOptions{

    std::string ScenePath = "";
    int TimeToRun = -1;
    int PrintEverySeconds = 1;
    int Seed = -1;
    bool Headless = false;

};

class Game{

    Scene scene;

public:
    int Init( GameOptions& options );
    int Start(); 
    int Loop();
    int Stop();

};
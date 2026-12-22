#pragma once

#include "Scene.h"

class Game{

    Scene scene;

public:
    int Init();
    int Start(); 
    int Loop();
    int Stop();

};
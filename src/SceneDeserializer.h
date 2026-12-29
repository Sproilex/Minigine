#pragma once

#include <iostream>
#include <string>
#include <vector>
#include "SceneState.h"
#include <optional>
#include <utility>

//object Ball
//  position 0 0
//  component Mover vx=1 vy=0.5

class SceneDeserializer{

public:

    bool DeserializeFromFile( const std::string& filePath, SceneState& outScene );
    static void GetLineData( std::string_view line, std::vector<std::string_view>& out );

};
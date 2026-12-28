#include "SceneDeserializer.h"

#include <fstream>
#include <algorithm>

bool SceneDeserializer::DeserializeFromFile( const std::string& filePath, SceneState& outScene ){

    std::ifstream file( filePath );
    outScene.test = true;

    if( !file ) return false;

    std::string line;
    while( std::getline(file, line) ){

        if( line.size() == 0 || line.at(0) == '#' ) continue; // Ignore comments
        
        std::vector<std::string_view> tokens;
        GetLineData( line, tokens );

        tokens.clear(); //Clear vector but keep reserve memory space

    }

    return true;

}

void SceneDeserializer::GetLineData( std::string_view line, std::vector<std::string_view>& out ){
 
    std::size_t start = 0;
    std::size_t end = 0;

    std::cout << "===" << std::endl;

    while( true){

        end = line.find(' ', start);
        bool isLastToken = end == std::string::npos; 

        if( isLastToken ) end = line.size();

        auto token = line.substr(start, end - start);
        if( token != " " && !token.empty() ) out.push_back( token );
        
        start = end + 1;

        if( isLastToken ) break;

    }

    for( auto eachToken : out ){
        std::cout << "Token: " << eachToken << std::endl;
    }

}

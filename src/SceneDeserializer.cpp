#include "SceneDeserializer.h"

#include "iostream"
#include "GameObject.h"
#include <fstream>
#include <algorithm>
#include <unordered_map>
#include <charconv>
#include "Serialization/SerializableComponentFactory.h"

bool SceneDeserializer::DeserializeFromFile( const std::string& filePath, SceneState& outScene ){

    std::ifstream file( filePath );
    outScene.test = true;

    if( !file ) return false;

    GameObject* currCtx = nullptr;

    std::string line;
    while( std::getline(file, line) ){

        if( line.size() == 0 || line.at(0) == '#' ) continue; // Ignore comments
        
        std::vector<std::string_view> tokens;
        GetLineData( line, tokens );

        if( tokens.size() == 0 ){
            currCtx = nullptr;
            continue;
        }

        auto IDToken = tokens[0];
        if( IDToken == "prefab" || IDToken == "object" ){ //New Block

            const char* GOName = tokens[1].data(); 
            currCtx = outScene.InsertGameObject( std::move( GameObject( GOName ) ) );

        }else if( currCtx != nullptr ){ //Probably an addition to a GO, so only valid if inside a block

            SerializableComponent* serializer = BuildSerializableComponent( IDToken.data() );   
            if( serializer != nullptr ) serializer->Deserialize( tokens.begin() + 1, tokens.end(), *currCtx );

        }

        tokens.clear(); //Clear vector but keep reserve memory space

    }

    file.close();

    return true;

}

void SceneDeserializer::GetLineData( std::string_view line, std::vector<std::string_view>& out ){
 
    std::size_t start = 0;
    std::size_t end = 0;

    while( true){

        end = line.find(' ', start);
        bool isLastToken = end == std::string::npos; 

        if( isLastToken ) end = line.size();

        auto token = line.substr(start, end - start);
        if( token != " " && !token.empty() ) out.push_back( token );
        
        start = end + 1;

        if( isLastToken ) break;

    }
    
}
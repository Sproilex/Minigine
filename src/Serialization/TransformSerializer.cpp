#include "TransformSerializer.h"
#include <charconv>

#include "../GameObject.h"


bool TransformSerializer::SetParam( std::string_view key, std::string_view val ){

    if( key != "x" && key != "y" && key != "z" && key != "w" ) return false;

    float out;
    auto [ptr, ec] = std::from_chars( val.data(), val.data() + val.size(), out);

    if( ec != std::errc{} ) return false;

    if( !isPosSet ){

        if      ( key == "x" ) m_Transform.GetPosition().x = out;
        else if ( key == "y" ) m_Transform.GetPosition().y = out;
        else if ( key == "z" ) m_Transform.GetPosition().z = out;
        else std::cerr << "Unknown position key: " << key << '\n';

        if ( key == "z" ) isPosSet = true;

    }

    return true;


}

bool TransformSerializer::OnDeserializationEnds(){

    m_Target->getTransform().SetPosition( m_Transform.GetPosition() );
    return true;

}
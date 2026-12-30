#include "TransformSerializer.h"
#include <charconv>

#include "../GameObject.h"

bool TransformSerializer::SetParam( std::string_view key, std::string_view val ){

    float out;
    auto [ptr, ec] = std::from_chars( val.data(), val.data() + val.size(), out);

    if( ec != std::errc{} ) return false;

    if      ( key == "px" ) pos.x = out;
    else if ( key == "py" ) pos.y = out;
    else if ( key == "pz" ) pos.z = out;

    else if ( key == "sx" ) scale.x = out;
    else if ( key == "sy" ) scale.y = out;
    else if ( key == "sz" ) scale.z = out;

    else if ( key == "rx" ) rot.x = out;
    else if ( key == "ry" ) rot.y = out;
    else if ( key == "rz" ) rot.z = out;
    else if ( key == "rw" ) rot.z = out;
    else return false;

    return true;


}

bool TransformSerializer::OnDeserializationEnds(){

    m_Target->GetTransform().SetPosition( pos );
    m_Target->GetTransform().SetRotation( rot );
    m_Target->GetTransform().SetScale( scale );
    return true;

}
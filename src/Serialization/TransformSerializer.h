#pragma once

#include "SerializableComponent.h"
#include "../Transform.h"

class TransformSerializer : public SerializableComponent{

private:
    Transform m_Transform;  
    bool isPosSet, isRotSet, isScalSet = false;

public:

    bool SetParam( std::string_view key, std::string_view val ) override;
    bool OnDeserializationEnds() override;

};
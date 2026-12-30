#pragma once

#include "SerializableComponent.h"

#include "../Vector3.h"
#include "../Quaternion.h"

class TransformSerializer : public SerializableComponent{

private:
    Vector3 pos, scale;
    Quaternion rot;

public:

    bool SetParam( std::string_view key, std::string_view val ) override;
    bool OnDeserializationEnds() override;

};
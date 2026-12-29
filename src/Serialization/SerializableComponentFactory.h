#pragma once

#include "SerializableComponent.h"
#include "TransformSerializer.h"
#include <string.h>

SerializableComponent* BuildSerializableComponent( const char* ComponentType ){

    if( strcmp(ComponentType, "transform") ){
        return new TransformSerializer;
    }

    return nullptr;

}
#pragma once

#include <iostream>
#include <optional>
#include <string>
#include <vector>

template<typename T>
class SerializableObject{

public:
    using TokenIterator = std::vector<std::string_view>::iterator;

    bool Deserialize( TokenIterator start, TokenIterator end, T& /*out|context*/ ){

        for( auto it = start; it != end; ++it )
        {
            
            auto paramResult = TrySplitParam( *it );
            if( !paramResult.has_value() ){
                // std::cout << "Param at " << i << " Has no value" << std::endl;
                continue;
            }

            auto param = paramResult.value();
            auto key = param.first;
            auto val = param.second;

            if( !SetParam( key, val ) ) return false;

        }

        return OnDeserializationEnds();

    }

protected:
    virtual bool SetParam( std::string_view key, std::string_view val ) = 0;

    virtual bool OnDeserializationEnds(){
        return true;
    }

    static std::optional< std::pair<std::string_view,std::string_view> > TrySplitParam( std::string_view token ){

        std::size_t idx = token.find("=");

        if( idx == std::string::npos ) return std::nullopt;

        const std::string_view left = token.substr(0, idx);
        const std::string_view right = token.substr( idx + 1, token.size() );

        return std::pair<std::string_view,std::string_view>{ left, right };

    }

};
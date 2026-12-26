#pragma once

#include <iostream>
#include "Game.h"
#include <string>
#include <unordered_map>
#include <charconv>
#include <optional>

using WithValHandler =  bool(*)( GameOptions& options, std::string_view val);
using SingleHandler =  void(*)( GameOptions& options);

bool ParseInt( std::string_view value, int& out ){
    auto [ptr, ec] = std::from_chars(value.data(), value.data() + value.size(), out);
    return ec != std::errc{};
};

class CommandParser{

public:
    static std::optional<GameOptions> TryParseCommandsToGameOptions( int argC, char* argV[] ){

        if( argC == 1 ) return GameOptions();

        const std::unordered_map<std::string_view, WithValHandler> optionsWithVal = {
            {"--print_every", [](GameOptions& options, std::string_view val){ return ParseInt(val, options.PrintEverySeconds); }},
            {"--seconds", [](GameOptions& options, std::string_view val){ return ParseInt(val, options.TimeToRun); }},
            {"--seed", [](GameOptions& options, std::string_view val){ return ParseInt(val, options.Seed); }},
            {"--scene_path", [](GameOptions& options, std::string_view val){ options.ScenePath = val; return true; }}
        };

        const std::unordered_map<std::string_view, SingleHandler> optionsSingle = {
            {"--headless", [](GameOptions& options){ options.Headless = true; }}
        };

        GameOptions finalOptions;

        for( int i = 1; i < argC; i++ ){

            const auto singleIt = optionsSingle.find( argV[i] );

            if( singleIt != optionsSingle.end() ){
                singleIt->second( finalOptions );
                continue;
            }

            const auto it = optionsWithVal.find( argV[i] );

            if( it == optionsWithVal.end() ){
                std::cerr << "Param " << argV[i] << " is not found";
                return std::nullopt;
            }

            const int valIdx = ++i;
            std::cout << valIdx << " " << std::endl;

            if( valIdx >= argC ){
                std::cerr << "Param " << argV[i] << " doesn't have a matching value";
                return std::nullopt;
            }

            if( !it->second( finalOptions, argV[valIdx] ) ){
                std::cerr << "Invalid value " << argV[valIdx] << " for param " << argV[i];
                return std::nullopt;
            }

        }

        return finalOptions;

    }



};
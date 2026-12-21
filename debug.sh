#!/bin/bash

cmake -B "./debug" -G "Unix Makefiles" -DCMAKE_BUILD_TYPE=Debug
cmake --build ./debug
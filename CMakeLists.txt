CMAKE_MINIMUM_REQUIRED( VERSION 4.0 )
project(Minigine LANGUAGES CXX)

set( CMAKE_CXX_STANDARD 20 )
set( CMAKE_CXX_STANDARD_REQUIRED ON )
set( CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wall -Werror -Wextra -pedantic-errors" )

set( source_path "${CMAKE_SOURCE_DIR}/src/" )
file( GLOB source_files "${source_path}/*.cpp" "${source_path}/*.h" "${source_path}/components/*.cpp" "${source_path}/components/*.h")

add_executable( Minigine ${source_files} )
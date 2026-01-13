#include "env_load.h"

#include <fstream>

std::string loadDBPassword( std::string file_path,
                            std::string param )
{
    std::fstream file{ file_path, std::ios::in };

    if( !file.is_open() ) {
        std::runtime_error( "Error while opening a file" );
    }

    std::string line{};
    while( std::getline( file, line ) ) {
        if( line.starts_with( param ) ) {
            size_t pos {line.find_last_of( '=' )};
            if( pos != std::string::npos ) {
                return line.substr( pos + 1 );
            }
        }
    }

    return "";
}

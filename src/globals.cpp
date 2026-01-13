#include "globals.h"

#include <string>

std::string database_password = loadDBPassword( ".env", "DB_PASSWORD" );

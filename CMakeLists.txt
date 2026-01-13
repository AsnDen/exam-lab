cmake_minimum_required(VERSION 3.10)

if(DEFINED ENV{VCPKG_ROOT})
    set(CMAKE_TOOLCHAIN_FILE "$ENV{VCPKG_ROOT}/scripts/buildsystems/vcpkg.cmake" CACHE STRING "")
    set(VCPKG_TARGET_TRIPLET "x64-mingw-dynamic" CACHE STRING "")
endif()

project(shop LANGUAGES CXX)

file(GLOB SOURCES "src/*.cpp")
file(GLOB HEADERS "src/*.h")

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(libpqxx CONFIG REQUIRED)

add_executable(shop ${SOURCES} ${HEADERS})

target_compile_options(shop PRIVATE
    "-fdiagnostics-color=always"
    "-pedantic-errors"
    "-Wall"
    "-Weffc++"
    "-Wextra"
    "-Wconversion"
    "-Wsign-conversion"
    "-Werror"
    $<$<CONFIG:Debug>:-ggdb>
    $<$<CONFIG:Release>:-O2>
    $<$<CONFIG:Release>:-DNDEBUG>
)

target_link_libraries(shop PRIVATE libpqxx::pqxx)
target_include_directories(shop PRIVATE include)

cmake_minimum_required(VERSION 3.15)
project(AC_PS3_Controls LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(CMAKE_SIZEOF_VOID_P EQUAL 8)
    message(WARNING "AC-PS3-Controls must be compiled as a 32-bit (x86) binary for Assassin's Creed. Ensure CMake is configured with -A Win32 or -DCMAKE_GENERATOR_PLATFORM=Win32.")
endif()

include_directories(include)

# AC Brotherhood Plugin
add_library(ACB_PS3Controls SHARED src/ACB_PS3Controls_Plugin.cpp)
set_target_properties(ACB_PS3Controls PROPERTIES
    OUTPUT_NAME "ACB_PS3Controls"
    SUFFIX ".asi"
    PREFIX ""
)
target_link_libraries(ACB_PS3Controls PRIVATE user32)

# AC Revelations Plugin
add_library(ACR_PS3Controls SHARED src/ACR_PS3Controls_Plugin.cpp)
set_target_properties(ACR_PS3Controls PROPERTIES
    OUTPUT_NAME "ACR_PS3Controls"
    SUFFIX ".asi"
    PREFIX ""
)
target_link_libraries(ACR_PS3Controls PRIVATE user32)

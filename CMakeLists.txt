cmake_minimum_required(VERSION 3.15)
project(AC_PS3_Controls LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(include)

if(CMAKE_SIZEOF_VOID_P EQUAL 4)
    # 32-bit targets for Brotherhood and Revelations
    add_library(ACB_PS3Controls SHARED src/ACB_PS3Controls_Plugin.cpp)
    set_target_properties(ACB_PS3Controls PROPERTIES
        OUTPUT_NAME "ACB_PS3Controls"
        SUFFIX ".asi"
        PREFIX ""
    )
    target_link_libraries(ACB_PS3Controls PRIVATE user32)

    add_library(ACR_PS3Controls SHARED src/ACR_PS3Controls_Plugin.cpp)
    set_target_properties(ACR_PS3Controls PROPERTIES
        OUTPUT_NAME "ACR_PS3Controls"
        SUFFIX ".asi"
        PREFIX ""
    )
    target_link_libraries(ACR_PS3Controls PRIVATE user32)
else()
    # 64-bit target for Assassin's Creed III Remastered
    add_library(AC3R_PS3Controls SHARED src/AC3R_PS3Controls_Plugin.cpp)
    set_target_properties(AC3R_PS3Controls PROPERTIES
        OUTPUT_NAME "AC3R_PS3Controls"
        SUFFIX ".asi"
        PREFIX ""
    )
    target_link_libraries(AC3R_PS3Controls PRIVATE user32)
endif()

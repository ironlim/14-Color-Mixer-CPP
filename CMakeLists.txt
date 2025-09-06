cmake_minimum_required(VERSION 3.16)

project(ColorMixerApp LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

add_executable(ColorMixerApp WIN32
    src/main.cpp
    src/ColorMixerApp.h
    src/ColorMixerApp.cpp
    res/app.rc
)

target_link_libraries(ColorMixerApp PRIVATE Qt6::Widgets)

set_target_properties(ColorMixerApp PROPERTIES OUTPUT_NAME "14ColorMixer")

if(MSVC)
    foreach(flag_var CMAKE_CXX_FLAGS CMAKE_CXX_FLAGS_DEBUG CMAKE_CXX_FLAGS_RELEASE)
        if(${flag_var} MATCHES "/MD")
            string(REPLACE "/MD" "/MD" ${flag_var} "${${flag_var}}")
        endif()
    endforeach()
endif()

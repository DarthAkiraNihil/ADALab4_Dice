cmake_minimum_required(VERSION 4.4)
project(ADALab4_Dice)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} -static-libgcc -static-libstdc++ -Wl,--whole-archive -lwinpthread -Wl,--no-whole-archive")


add_executable(ADALab4_Dice research.cpp
        dice.h)

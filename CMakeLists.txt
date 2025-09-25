cmake_minimum_required(VERSION 3.28)
project(LEG_Assembler C)

set(CMAKE_C_STANDARD 11)

include_directories(Assembler/Inc
)#头文件

file(GLOB_RECURSE SOURCES "Assembler/*.*")#源文件


add_executa ble(LEG Assembler main.c ${SOURCES})
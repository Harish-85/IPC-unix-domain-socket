cmake_minimum_required(VERSION 4.4)
project(interprocesscommunication C)

set(CMAKE_C_STANDARD 23)

add_executable(ipcserver server.c)
add_executable(ipcclient client.c)

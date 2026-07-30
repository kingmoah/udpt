cmake_minimum_required(VERSION 3.20)

project(miniquic C)

set(CMAKE_C_STANDARD 11)

include_directories(include)

add_library(miniquic
    src/packet.c
    src/connection.c
    src/stream.c
)

add_executable(client
    client/main.c
)

add_executable(server
    server/main.c
)

target_link_libraries(client miniquic)
target_link_libraries(server miniquic)

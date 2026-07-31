cmake_minimum_required(VERSION 3.20)

project(udpt LANGUAGES C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

add_library(udpt
    src/packet.c
)

target_include_directories(udpt
    PUBLIC
        ${PROJECT_SOURCE_DIR}/include
)

add_executable(client client/main.c)
add_executable(server server/main.c)

target_link_libraries(client PRIVATE udpt)
target_link_libraries(server PRIVATE udpt)

if(WIN32)
    target_link_libraries(client PRIVATE ws2_32)
    target_link_libraries(server PRIVATE ws2_32)
endif()
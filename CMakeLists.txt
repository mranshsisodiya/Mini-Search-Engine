cmake_minimum_required(VERSION 3.26)
project(mini_search_engine C)

set(CMAKE_C_STANDARD 11)

include_directories(include)

add_executable(mini_search_engine
        src/main.c
        src/indexer.c
        src/search.c
        src/ranking.c
)
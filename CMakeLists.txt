cmake_minimum_required(VERSION 3.10)
project(exerc_pthreads C)

set(CMAKE_C_STANDARD 99)

add_executable(exerc_pthreads
    src/main.c
)

find_package(Threads REQUIRED)
target_link_libraries(exerc_pthreads PRIVATE Threads::Threads)

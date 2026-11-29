
cmake_minimum_required(VERSION 3.13)

project(OSProject VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 98)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(Threads REQUIRED)

set(LIB_HDRS
    src/lib/threads.hpp
    src/lib/utils.hpp
    src/lib/my_serial.hpp
    src/lib/definitions.hpp
)

set(LIB_SRCS
    src/lib/threads.cpp
    src/lib/utils.cpp
)

add_executable(main
    src/main.cpp
    ${LIB_HDRS}
    ${LIB_SRCS}
)

add_executable(sim
    src/sim.cpp
    src/lib/my_serial.hpp
    src/lib/utils.hpp
    src/lib/utils.cpp
)

target_link_libraries(main PRIVATE Threads::Threads)
target_link_libraries(sim PRIVATE Threads::Threads)
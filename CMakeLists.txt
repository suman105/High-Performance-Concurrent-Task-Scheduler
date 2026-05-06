cmake_minimum_required(VERSION 3.16)
project(ConcurrentTaskScheduler)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)


add_executable(scheduler
    src/main.cpp
)

include_directories(include)

find_package(Threads REQUIRED)

target_link_libraries(scheduler PRIVATE Threads::Threads)
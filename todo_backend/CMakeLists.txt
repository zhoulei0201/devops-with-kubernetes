cmake_minimum_required(VERSION 3.16)

project(todo_backend LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(PostgreSQL REQUIRED)

find_package(Threads REQUIRED)

add_executable(todo-backend main.cpp)

target_include_directories(todo-backend PRIVATE include)

target_link_libraries(todo-backend PRIVATE
    Threads::Threads
    PostgreSQL::PostgreSQL
)
cmake_minimum_required(VERSION 3.10.0)
project(CppExercises VERSION 0.1.0 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(SOURCES
    StudentsProject.cpp
    Menu.cpp
    Helpers.cpp
)

set(Headers
    Menu.h
    Helpers.h
)

add_executable(CppExercises.exe ${SOURCES} ${Headers})


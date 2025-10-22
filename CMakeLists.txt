#./CMakeLists.txt

cmake_minimum_required(VERSION 3.20)
project(DataTypesAndAlgorithms)


### Setup & Settings ###
set(CMAKE_MODULE_PATH ${PROJECT_SOURCE_DIR}/CMake)
# Set C++ standard
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)


### Testing ###
include(CTest)
enable_testing()
include(FetchContent)
FetchContent_Declare(
        googletest
        GIT_REPOSITORY https://github.com/google/googletest.git
        GIT_TAG origin/main)
FetchContent_MakeAvailable(googletest)
include(GoogleTest)
include(ClangTidy)


### Libraries ###
# Data types
add_subdirectory(datatypes)
# Algorithms

# Tests
add_subdirectory(test)


### Main Executable ###
add_executable(Main main.cpp)
target_link_libraries(Main PRIVATE datatypes)
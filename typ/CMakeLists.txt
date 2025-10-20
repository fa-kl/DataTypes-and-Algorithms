# typ/CMakeLists.txt
file(GLOB TYP_SOURCES src/*.c src/*.cpp)
add_library(typ STATIC ${TYP_SOURCES})
target_include_directories(typ PUBLIC include)
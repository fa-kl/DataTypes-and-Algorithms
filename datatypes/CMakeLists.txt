# datatypes/CMakeLists.txt
file(GLOB DATATYPES_SOURCES src/*.c src/*.cpp)
add_library(datatypes STATIC ${DATATYPES_SOURCES})
target_include_directories(datatypes PUBLIC include)
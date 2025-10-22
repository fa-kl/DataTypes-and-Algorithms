# test/CMakeLists.txt

# link other directories
link_directories(../datatypes)

# test executables
file(GLOB DATATYPES_TESTS datatypes/*.c datatypes/*.cpp)
add_executable(data_types_test ${DATATYPES_TESTS})

# link libraries
target_link_libraries(data_types_test PRIVATE datatypes PRIVATE gtest_main)

# discover tests
gtest_discover_tests(data_types_test)
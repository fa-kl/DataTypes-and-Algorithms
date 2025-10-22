# test/CMakeLists.txt

# link other directories
link_directories(../typ)

# test executables
add_executable(data_types_test typ/list_test.cpp)

# link libraries
target_link_libraries(data_types_test PRIVATE typ PRIVATE gtest_main)

# discover tests
gtest_discover_tests(data_types_test)
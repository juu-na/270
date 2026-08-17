# Add the test executable and link it with the library targets
add_executable(tester_app ./tester.cpp)

# Include the "src" directory to access the source files
target_include_directories(tester_app PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/../src)

# Link the subdirectory targets to the test executable
target_link_libraries(tester_app SrcTarget SrcAppSupportTarget)

# Add the tests to CTest
add_test(NAME MyTest_SayHi COMMAND tester_app 1)
add_test(NAME MyTest_SayBye COMMAND tester_app 2)
add_test(NAME MyTest_Repeat COMMAND tester_app 3)

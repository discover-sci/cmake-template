
message(STATUS ">>> Building test target ran_tests")

# Pull in GoogleTest from vcpkg
find_package(GTest CONFIG REQUIRED)

# Create the test executable
add_executable(ran_tests
        test_antenna.cpp
)

# Link your libraries + GoogleTest
target_link_libraries(ran_tests
        PRIVATE
        ${RANDOMAIN_NAME}        # from domain/
        ${LIBUTILS_NAME}            # if needed
        GTest::gtest
        GTest::gtest_main
)

# Register with CTest
add_test(NAME ran_tests COMMAND ran_tests)
cmake_minimum_required(VERSION 4.0)

# system variables and all targets adhere to them
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin")
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# user VARIABLES
set(RAN_PROJECT_NAME "ranplanner")
set(RANDOMAIN_NAME "randomain")
set(LIBUTILS_NAME "utils")
set(CORE_NAME "core")

project(RANPlanner
        VERSION 0.0.1
        DESCRIPTION "RAN Planning Management Studio"
        LANGUAGES CXX
)

# Create a custom command that generates a detailed build info file
add_custom_command(
        OUTPUT "${CMAKE_BINARY_DIR}/build_info.txt"

        COMMAND ${CMAKE_COMMAND} -E echo "ImageLite Build Information" > "${CMAKE_BINARY_DIR}/build_info.txt"
        COMMAND ${CMAKE_COMMAND} -E echo "CMake Version: ${CMAKE_VERSION}" >> "${CMAKE_BINARY_DIR}/build_info.txt"
        COMMAND ${CMAKE_COMMAND} -E echo "C++ Compiler: ${CMAKE_CXX_COMPILER_ID} ${CMAKE_CXX_COMPILER_VERSION}" >> "${CMAKE_BINARY_DIR}/build_info.txt"
        COMMAND ${CMAKE_COMMAND} -E echo "System: ${CMAKE_SYSTEM_NAME} ${CMAKE_SYSTEM_VERSION}" >> "${CMAKE_BINARY_DIR}/build_info.txt"
        COMMAND ${CMAKE_COMMAND} -E echo "Project Version: ${PROJECT_VERSION}" >> "${CMAKE_BINARY_DIR}/build_info.txt"
        COMMAND ${CMAKE_COMMAND} -E echo "Project Description: ${PROJECT_DESCRIPTION}" >> "${CMAKE_BINARY_DIR}/build_info.txt"

        COMMENT "Creating a detailed build information file build_info.txt. You can find it under build dir."
        VERBATIM
)

# Create a custom target that depends on the build info file
add_custom_target(
        build_info ALL                                  # ALL means, include this target in the default build
        DEPENDS "${CMAKE_BINARY_DIR}/build_info.txt"    # this target depends on existance and freshness of build_info.txt file
                                                        # if it isn't present and fresh, this target will not run
)

# subdir CMakeLists.txt files
add_subdirectory(domain)
add_subdirectory(utils)
add_subdirectory(app)
#add_subdirectory(core)

enable_testing()
add_subdirectory(tests)

add_custom_target(hello
        COMMAND ${CMAKE_COMMAND} -E echo "Hello from a custom target !"
        DEPENDS
        ${LIBUTILS_NAME}
        ${RANDOMAIN_NAME}
        ${RAN_PROJECT_NAME}
        COMMENT "Testing a simple custom target"
)





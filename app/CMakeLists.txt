add_executable(${RAN_PROJECT_NAME}
        src/main.cpp
)

target_link_libraries(${RAN_PROJECT_NAME}
        PRIVATE
        ${RANDOMAIN_NAME}
)

target_compile_features(${RAN_PROJECT_NAME} PRIVATE cxx_std_20)
target_compile_features(${RAN_PROJECT_NAME} PRIVATE
        $<$<CONFIG:Debug>:cxx_std_20>
        $<$<CONFIG:Release>:cxx_std_20>
)

# Create a pre-build command, that must execute before build of the project
add_custom_command(
        TARGET ${RAN_PROJECT_NAME}      # Attach this custom command to the build process of the target named ${RAN_PROJECT_NAME}
        PRE_BUILD                       # Run this custom command before building the specified target.
        COMMAND ${CMAKE_COMMAND} -E copy
        "${CMAKE_SOURCE_DIR}/README.md"
        "${CMAKE_BINARY_DIR}/bin/README.md"
        COMMAND ${CMAKE_COMMAND} -E make_directory "${CMAKE_BINARY_DIR}/temp"
)

# Create a pre-build command, that must execute before build of the project
add_custom_command(
        TARGET ${RAN_PROJECT_NAME}      # Attach this custom command to the build process of the target named ${RAN_PROJECT_NAME}
        PRE_BUILD                       # Run this custom command BEFORE building the specified target.
        COMMAND ${CMAKE_COMMAND} -E copy "${CMAKE_SOURCE_DIR}/README.md" "${CMAKE_BINARY_DIR}/bin/README.md"    # copy a file to a destination
        COMMAND ${CMAKE_COMMAND} -E make_directory "${CMAKE_BINARY_DIR}/temp"   # build a temp dir, and do something about it
)

# Post-build command to clean up
add_custom_command(
        TARGET ${RAN_PROJECT_NAME}      # Attach this custom command to the build process of the target named ${RAN_PROJECT_NAME}
        POST_BUILD                      # Run this custom command AFTER building the specified target.
        COMMAND ${CMAKE_COMMAND} -E echo "Cleaning up..."
        COMMAND ${CMAKE_COMMAND} -E rm -rf "${CMAKE_BINARY_DIR}/temp"
        COMMENT "Post-build cleanup"
)

# Add platform-specific definitions - ONLY for this target
target_compile_definitions(${RAN_PROJECT_NAME} PRIVATE
        $<$<PLATFORM_ID:Windows>:IMAGELITE_WINDOWS>
        $<$<PLATFORM_ID:Linux>:IMAGELITE_LINUX>
        $<$<PLATFORM_ID:Darwin>:IMAGELITE_MACOS>
)
target_compile_options(${RAN_PROJECT_NAME} PRIVATE
        $<$<CXX_COMPILER_ID:GNU>:-Wall -Wextra -Wpedantic -Wconversion -Wshadow>
        $<$<CXX_COMPILER_ID:Clang>:-Wall -Wextra -Wpedantic -Wconversion -Wshadow>
        $<$<CXX_COMPILER_ID:MSVC>:/W4 /WX>
)

# special things to set in compiler for Debug build
target_compile_options(${RAN_PROJECT_NAME} PRIVATE
        $<$<AND:$<CONFIG:Debug>,$<CXX_COMPILER_ID:GNU>>:-Wpedantic;-g>
        $<$<AND:$<CONFIG:Debug>,$<CXX_COMPILER_ID:Clang>>:-Wpedantic;-g>
        $<$<AND:$<CONFIG:Debug>,$<CXX_COMPILER_ID:MSVC>>:/Zi;/Od>
)
# Alternative approach for each flag
#target_compile_options(${RAN_PROJECT_NAME} PRIVATE
#        $<$<AND:$<CONFIG:Debug>,$<CXX_COMPILER_ID:GNU>>:-Wpedantic>
#        $<$<AND:$<CONFIG:Debug>,$<CXX_COMPILER_ID:GNU>>:-g>
#        $<$<AND:$<CONFIG:Debug>,$<CXX_COMPILER_ID:Clang>>:-Wpedantic>
#        $<$<AND:$<CONFIG:Debug>,$<CXX_COMPILER_ID:Clang>>:-g>
#        $<$<AND:$<CONFIG:Debug>,$<CXX_COMPILER_ID:MSVC>>:/Zi>
#        $<$<AND:$<CONFIG:Debug>,$<CXX_COMPILER_ID:MSVC>>:/Od>
#)

# special things to set in compiler for Release build
target_compile_options(${RAN_PROJECT_NAME} PRIVATE
        $<$<AND:$<CONFIG:Release>,$<OR:$<CXX_COMPILER_ID:GNU>,$<CXX_COMPILER_ID:Clang>>>:-O3>
        $<$<AND:$<CONFIG:Release>,$<CXX_COMPILER_ID:MSVC>>:/O2>
)




add_library(${LIBUTILS_NAME} INTERFACE)
target_include_directories(${LIBUTILS_NAME}
        INTERFACE
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)
target_compile_features(${LIBUTILS_NAME} INTERFACE cxx_std_20)
set_target_properties(${LIBUTILS_NAME} PROPERTIES
        CXX_STANDARD_REQUIRED ON
        CXX_EXTENSIONS OFF
)

# Add platform-specific definitions - ONLY for this target
target_compile_definitions(${LIBUTILS_NAME} INTERFACE
        $<$<PLATFORM_ID:Windows>:IMAGELITE_WINDOWS>
        $<$<PLATFORM_ID:Linux>:IMAGELITE_LINUX>
        $<$<PLATFORM_ID:Darwin>:IMAGELITE_MACOS>
)

target_compile_options(${LIBUTILS_NAME} INTERFACE
        $<$<CXX_COMPILER_ID:GNU>:-Wall -Wextra -Wpedantic -Wconversion -Wshadow>
        $<$<CXX_COMPILER_ID:Clang>:-Wall -Wextra -Wpedantic -Wconversion -Wshadow>
        $<$<CXX_COMPILER_ID:MSVC>:/W4 /WX>
)

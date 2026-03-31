find_package(fmt CONFIG REQUIRED)

# Domain library
add_library(${RANDOMAIN_NAME} STATIC
        src/domain/antenna.cpp
        src/domain/baseband.cpp
        src/domain/cell.cpp
        src/domain/location.cpp
        src/domain/sector.cpp

        src/repository/SQLRepo.cpp

)

target_link_libraries(${RANDOMAIN_NAME}
        PRIVATE ${LIBUTILS_NAME}    # If your public headers include anything from Utils, then Utils must be PUBLIC, not PRIVATE.
        PRIVATE fmt::fmt
)


# Public headers (API)
target_include_directories(${RANDOMAIN_NAME}
        PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)


# The target-level requirement simply reinforces the global setting in root CMakeLists.txt file: set(CMAKE_CXX_STANDARD 20)
# Anything linking against RanDomain, will also have to support cxx_std_20 standard
target_compile_features(${RANDOMAIN_NAME} PUBLIC cxx_std_20)
set_target_properties(${RANDOMAIN_NAME} PROPERTIES
        CXX_STANDARD_REQUIRED ON
        CXX_EXTENSIONS OFF
)

# Setup the compiler configs
#target_compile_options(${RANDOMAIN_NAME} PRIVATE
#        $<$<OR:$<CXX_COMPILER_ID:GNU>,$<CXX_COMPILER_ID:Clang>>:-Wall;-Wextra;-Wpedantic>  $<$<CXX_COMPILER_ID:MSVC>:/W4>
#)
#or
target_compile_options(${RANDOMAIN_NAME} PRIVATE
        $<$<CXX_COMPILER_ID:GNU>:-Wall -Wextra -Wpedantic -Wconversion -Wshadow>
        $<$<CXX_COMPILER_ID:Clang>:-Wall -Wextra -Wpedantic -Wconversion -Wshadow>
        $<$<CXX_COMPILER_ID:MSVC>:/W4 /WX>
)

# special things to set in compiler, depending on final version of SW (is it Debug, Release, Release with Debug, Minimalist,...)
target_compile_options(${RANDOMAIN_NAME} PRIVATE
        $<$<AND:$<CONFIG:Debug>,$<CXX_COMPILER_ID:GNU>>:-Wpedantic;-g>
        $<$<AND:$<CONFIG:Debug>,$<CXX_COMPILER_ID:Clang>>:-Wpedantic;-g>
        $<$<AND:$<CONFIG:Debug>,$<CXX_COMPILER_ID:MSVC>>:/Zi;/Od>
)
# Alternative approach for each flag
#target_compile_options(${RANDOMAIN_NAME} PRIVATE
#        $<$<AND:$<CONFIG:Debug>,$<CXX_COMPILER_ID:GNU>>:-Wpedantic>
#        $<$<AND:$<CONFIG:Debug>,$<CXX_COMPILER_ID:GNU>>:-g>
#        $<$<AND:$<CONFIG:Debug>,$<CXX_COMPILER_ID:Clang>>:-Wpedantic>
#        $<$<AND:$<CONFIG:Debug>,$<CXX_COMPILER_ID:Clang>>:-g>
#        $<$<AND:$<CONFIG:Debug>,$<CXX_COMPILER_ID:MSVC>>:/Zi>
#        $<$<AND:$<CONFIG:Debug>,$<CXX_COMPILER_ID:MSVC>>:/Od>
#)



# Add platform-specific definitions - ONLY for this target
target_compile_definitions(${RANDOMAIN_NAME} PRIVATE
        $<$<PLATFORM_ID:Windows>:IMAGELITE_WINDOWS>
        $<$<PLATFORM_ID:Linux>:IMAGELITE_LINUX>
        $<$<PLATFORM_ID:Darwin>:IMAGELITE_MACOS>
)


# special things to set in compiler for Release build
target_compile_options(${RANDOMAIN_NAME} PRIVATE
        $<$<AND:$<CONFIG:Release>,$<OR:$<CXX_COMPILER_ID:GNU>,$<CXX_COMPILER_ID:Clang>>>:-O3>
        $<$<AND:$<CONFIG:Release>,$<CXX_COMPILER_ID:MSVC>>:/O2>
)


target_compile_definitions(${RANDOMAIN_NAME} PRIVATE
        $<$<CONFIG:Debug>:DEBUG_DEFINED>
        $<$<CONFIG:Debug>:DEBUG_LOGGING_DEFINED>
        $<$<OR:$<CONFIG:Release>,$<CONFIG:RelWithDebInfo>>:RELEASE_DEFINED>
)


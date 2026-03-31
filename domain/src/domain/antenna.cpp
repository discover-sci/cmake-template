//
// Created by jperme on 3/28/26.
//

#include <iostream>
#include <ostream>
#include <fmt/core.h>


/* if you wanted to include this same header in one of your public API headers, you would have to go PUBLIC here
 * in CMakeLists.txt under domain subdir. But here, it works, because PRIVATE include dirs apply when
 * compiling the target’s own .cpp files. However PRIVATE include dirs do NOT apply when another target
 * includes your headers API headers in this case.
target_link_libraries(${RANDOMAIN_NAME}
        PUBLIC
        ${LIBUTILS_NAME}
)*/

#include "Math/math.hpp"

namespace domain {

    int testFunction(int a, int b) {
        return a + b;
    }





    void antennaFunction() {

#ifdef IMAGELITE_WINDOWS
        std::cout << "Antenna function called on Windows." << std::endl;
#elif defined(IMAGELITE_LINUX)
        std::cout << "Antenna function called on Linux." << std::endl;
#elif defined(IMAGELITE_MACOS)
        std::cout << "Antenna function called on MACOS." << std::endl;
        // macos-specific code
#endif

#if defined(DEBUG_DEFINED)
        std::cout << "Antenna DEBUG function called on Linux." << std::endl;
#endif

#ifdef DEBUG_LOGGING_DEFINED
        std::cout << "Antenna LOGGING added in DEBUG." << std::endl;
#endif

#ifdef RELEASE_DEFINED
        std::cout << "Antenna RELEASE version." << std::endl;
#endif

        // header only function used
        calculate(1,2);
        fmt::print("Antenna {} at ({}, {}) coordinates\n", "my antenna", 12, 13);
    }

}
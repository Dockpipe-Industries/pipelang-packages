cmake_minimum_required(VERSION 3.21.1)
project(PipeLangPackages LANGUAGES CXX)

add_executable(package-boundary tooling/PackageBoundary.cpp)
target_compile_features(package-boundary PRIVATE cxx_std_20)
set_target_properties(package-boundary PROPERTIES CXX_EXTENSIONS OFF)
if(MSVC)
    target_compile_options(package-boundary PRIVATE /W4 /WX)
else()
    target_compile_options(package-boundary PRIVATE -Wall -Wextra -Wpedantic -Werror)
endif()

enable_testing()
add_test(NAME package-layout COMMAND package-boundary "${CMAKE_CURRENT_SOURCE_DIR}/packages")
add_test(NAME boundary-regressions COMMAND "${CMAKE_COMMAND}"
    "-DCHECKER=$<TARGET_FILE:package-boundary>" -P "${CMAKE_CURRENT_SOURCE_DIR}/tests/Boundary.cmake")

cmake_minimum_required(VERSION 3.20)
project(VoidDAW VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Core library
add_library(void_daw_core
    src/engine/Mixer.cpp
    src/dsp/NoiseGate.cpp
    src/dsp/Distortion.cpp
    src/host/PluginHost.cpp
)

target_include_directories(void_daw_core PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/src
)

# Tests
enable_testing()
add_executable(void_daw_tests
    tests/test_dsp.cpp
)

target_link_libraries(void_daw_tests PRIVATE void_daw_core)

add_test(NAME DSPTests COMMAND void_daw_tests)

# Optional: future main application
add_executable(void_daw_app
    src/main.cpp
)

target_link_libraries(void_daw_app PRIVATE void_daw_core)

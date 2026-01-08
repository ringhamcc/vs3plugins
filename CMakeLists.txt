cmake_minimum_required(VERSION 3.22)

project(VST3Plugins VERSION 1.0.0)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Add JUCE
add_subdirectory(external/JUCE)

# Plugin formats to build
set(FORMATS VST3)

# Add plugins subdirectory
add_subdirectory(plugins)

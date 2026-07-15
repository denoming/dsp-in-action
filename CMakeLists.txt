cmake_minimum_required(VERSION 3.28)

project(dsp-in-action
    LANGUAGES CXX
    VERSION 1.0.0
    DESCRIPTION "Plain binary application"
)

include(cmake/ProjectOptions.cmake)
include(cmake/ProjectConfigs.cmake)

add_subdirectory(src)

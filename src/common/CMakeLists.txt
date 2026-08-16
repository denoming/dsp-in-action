add_library(Common STATIC "")
add_library(DSP::Common ALIAS Common)

target_sources(Common
    PRIVATE src/Signals.cpp
)

target_include_directories(Common
    PUBLIC "${CMAKE_CURRENT_LIST_DIR}/include"
)

target_compile_features(Common PRIVATE cxx_std_20)
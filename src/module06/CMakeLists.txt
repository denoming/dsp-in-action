add_executable(Module06 "")
add_executable(DSP::Module06 ALIAS Module06)

set_target_properties(Module06
    PROPERTIES OUTPUT_NAME module06
)

target_sources(Module06
    PRIVATE module06.cpp
)

target_link_libraries(Module06
    PRIVATE Common
)

target_compile_features(Module06 PRIVATE cxx_std_20)
add_executable(Module05 "")
add_executable(DSP::Module05 ALIAS Module05)

set_target_properties(Module05
    PROPERTIES OUTPUT_NAME module05
)

target_sources(Module05
    PRIVATE module05.cpp
)

target_link_libraries(Module05
    PRIVATE Common
)

target_compile_features(Module05 PRIVATE cxx_std_20)
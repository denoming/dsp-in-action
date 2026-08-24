add_executable(Module07 "")
add_executable(DSP::Module07 ALIAS Module07)

set_target_properties(Module07
    PROPERTIES OUTPUT_NAME module07
)

target_sources(Module07
    PRIVATE module07.cpp
)

target_link_libraries(Module07
    PRIVATE Common
)

target_compile_features(Module07 PRIVATE cxx_std_20)
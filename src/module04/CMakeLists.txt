add_executable(Module04 "")
add_executable(DSP::Module04 ALIAS Module04)

set_target_properties(Module04
    PROPERTIES OUTPUT_NAME module04
)

target_sources(Module04
    PRIVATE module04.cpp
)

target_link_libraries(Module04
    PRIVATE Common
            gsl::gsl-lite-v1
)

target_compile_features(Module04 PRIVATE cxx_std_20)
include(GNUInstallDirs)

add_executable(Module03 "")
add_executable(DSP::Module03 ALIAS Module03)

set_target_properties(Module03
    PROPERTIES OUTPUT_NAME module03
)

target_sources(Module03
    PRIVATE module03.cpp
)

target_link_libraries(Module03
    PRIVATE Common
            gsl::gsl-lite-v1
)

target_compile_features(Module03 PRIVATE cxx_std_20)
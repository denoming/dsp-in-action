include(GNUInstallDirs)

set(TARGET Module01)

add_executable(Module01 "")
add_executable(DSP::Module01 ALIAS Module01)

set_target_properties(Module01
    PROPERTIES OUTPUT_NAME module01
)

target_sources(Module01
    PRIVATE module01.cpp
)

target_link_libraries(Module01
    PRIVATE Common
)

target_compile_features(Module01 PRIVATE cxx_std_20)
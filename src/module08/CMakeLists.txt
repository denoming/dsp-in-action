add_executable(Module08 "")
add_executable(DSP::Module08 ALIAS Module08)

set_target_properties(Module08
    PROPERTIES OUTPUT_NAME module08
)

target_sources(Module08
    PRIVATE module08.cpp
)

target_link_libraries(Module08
    PRIVATE Common
)

target_compile_features(Module08 PRIVATE cxx_std_20)
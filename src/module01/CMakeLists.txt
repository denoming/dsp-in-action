include(GNUInstallDirs)

set(TARGET Module01)

add_executable(${TARGET} "")
add_executable(DSP::Module01 ALIAS ${TARGET})

set_target_properties(${TARGET}
        PROPERTIES
        OUTPUT_NAME module01
)

target_sources(${TARGET}
        PRIVATE
        module01.cpp
)

target_compile_features(${TARGET} PRIVATE cxx_std_20)
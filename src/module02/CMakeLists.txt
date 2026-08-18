include(GNUInstallDirs)

set(TARGET Module02)

add_executable(Module02 "")
add_executable(DSP::Module02 ALIAS Module02)

set_target_properties(Module02
    PROPERTIES OUTPUT_NAME module02
)

target_sources(Module02
    PRIVATE module02.cpp
)

target_link_libraries(Module02
    PRIVATE Common
            gsl::gsl-lite-v1
            OpenGL::GL
            glfw
            imgui::imgui
            implot::implot
)

target_compile_features(Module02 PRIVATE cxx_std_20)
add_library(Common STATIC "")
add_library(DSP::Common ALIAS Common)

target_sources(Common
    PRIVATE src/Signals.cpp
            src/Plot.cpp
)

target_include_directories(Common
    PUBLIC "${CMAKE_CURRENT_LIST_DIR}/include"
)

target_link_libraries(Common
    PRIVATE OpenGL::GL
            glfw
    PUBLIC  imgui::imgui
            implot::implot
)

target_compile_features(Common PRIVATE cxx_std_20)
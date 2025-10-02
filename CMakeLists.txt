cmake_minimum_required(VERSION 3.30)
project(62588)

set(CMAKE_CXX_STANDARD 23)

# define the location of the header files
include_directories("libraries/imgui/backends"
        "libraries/imgui"
        "libraries/sdl/include"
        "libraries/portaudio/include"
)

add_executable(62588 main.cpp
        src/ui/MainWindow.cpp
        src/synth/AudioGenerator.cpp
        src/synth/Enveloppe.cpp
        src/synth/Filtre.cpp
        src/synth/Delay.cpp
        ./libraries/imgui/imgui.cpp
        ./libraries/imgui/imgui_demo.cpp
        ./libraries/imgui/imgui_draw.cpp
        ./libraries/imgui/imgui_widgets.cpp
        ./libraries/imgui/imgui_tables.cpp
        ./libraries/imgui/backends/imgui_impl_sdl3.cpp
        ./libraries/imgui/backends/imgui_impl_sdlrenderer3.cpp
        include/synth/SynthParameters.h
        src/synth/Oscillateur.cpp
        include/synth/Oscillateur.h
        src/synth/SynthParameters.cpp
        src/synth/Enveloppe.cpp
        include/synth/Enveloppe.h
        src/synth/Filtre.cpp
        include/synth/Filtre.h
        src/synth/Delay.cpp
        include/synth/Delay.h)

target_include_directories(62588 PRIVATE include)

if (APPLE)
    set(CMAKE_INSTALL_RPATH
            "${CMAKE_SOURCE_DIR}/../libraries/sdl/lib/macos/SDL3.framework")
    target_link_libraries(62588 PRIVATE
            "${CMAKE_SOURCE_DIR}/libraries/sdl/lib/macos/SDL3.framework"

            "-framework CoreFoundation"
            "-framework AudioToolbox"
            "-framework CoreAudio"
            "-framework Carbon"
            "${CMAKE_SOURCE_DIR}/libraries/portaudio/lib/macos/libportaudio.a"
    )
elseif (WIN32)
    target_link_libraries(62588 PRIVATE
            "${CMAKE_SOURCE_DIR}/libraries/sdl/lib/win32/sdl3.dll"
            "${CMAKE_SOURCE_DIR}/libraries/portaudio/lib/win32/portaudio_x64.dll"
    )
    # post-build command to copy the DLLs
    add_custom_command(TARGET 62588 POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
            "${CMAKE_CURRENT_SOURCE_DIR}/libraries/sdl/lib/win32/sdl3.dll"
            "$<TARGET_FILE_DIR:62588>"
            "${CMAKE_CURRENT_SOURCE_DIR}/libraries/portaudio/lib/win32/portaudio_x64.dll"
            "$<TARGET_FILE_DIR:62588>"
    )
elseif (UNIX)
    target_link_libraries(62588 PRIVATE
            "-ldl"
            "${CMAKE_SOURCE_DIR}/libraries/sdl/lib/linux-x86_64/libSDL3.a"
            "${CMAKE_SOURCE_DIR}/libraries/portaudio/lib/linux-x86_64/libportaudio.a"
            "-ljack"
    )
endif ()


cmake_minimum_required(VERSION 3.16)
project(EmbeddedLinuxTerminal_M5 VERSION 1.0 LANGUAGES C)
set(CMAKE_C_STANDARD 17)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)
option(M5_BUILD_DESKTOP "Build SDL2 desktop simulator" ON)
option(M5_BUILD_PI "Build Raspberry Pi application" OFF)

set(M5_SOURCES
    core/app.c
    core/key_repeat.c
    graphics/framebuffer.c
    graphics/graphics.c
    graphics/font.c
    apps/menu.c
    apps/system_monitor.c
    apps/clock_app.c
    apps/stopwatch.c
    apps/countdown.c
    apps/admin.c
    apps/snake.c
)
if(M5_BUILD_DESKTOP)
    find_package(PkgConfig REQUIRED)
    pkg_check_modules(SDL2 REQUIRED IMPORTED_TARGET sdl2)
    add_executable(m5_desktop ${M5_SOURCES} platform/desktop/desktop_main.c)
    target_compile_definitions(m5_desktop PRIVATE M5_DESKTOP=1)
    target_link_libraries(m5_desktop PRIVATE PkgConfig::SDL2)
    target_compile_options(m5_desktop PRIVATE -Wall -Wextra -Wpedantic)
endif()
if(M5_BUILD_PI)
    add_executable(m5_pi ${M5_SOURCES} platform/pi/pi_main.c platform/pi/pi_display.c platform/pi/pi_input.c)
    target_compile_definitions(m5_pi PRIVATE M5_PI=1 _POSIX_C_SOURCE=200809L)
    target_compile_options(m5_pi PRIVATE -Wall -Wextra -Wpedantic)
endif()

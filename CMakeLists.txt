cmake_minimum_required(VERSION 3.16)
project(pong)

set(CMAKE_POLICY_VERSION_MINIMUM 3.5)

# Tell SFML to use system FreeType instead of fetching its own

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(SFML_USE_SYSTEM_DEPS ON)

include(FetchContent)
FetchContent_Declare(
    SFML
    GIT_REPOSITORY https://github.com/SFML/SFML.git
    GIT_TAG        3.0.0
)
FetchContent_MakeAvailable(SFML)

add_executable(pong MACOSX_BUNDLE src/pong.cpp src/Bat.cpp)

target_link_libraries(pong PRIVATE
    SFML::Graphics
    SFML::Window
    SFML::System
    "-framework Cocoa"
)

set_target_properties(pong PROPERTIES
    MACOSX_BUNDLE TRUE
    BUILD_RPATH "${CMAKE_BINARY_DIR}/_deps/sfml-build/lib"
)

add_custom_command(TARGET pong POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E echo
        "Copying font to: $<TARGET_FILE_DIR:pong>/fonts/DS-DIGIT.ttf"
    COMMAND ${CMAKE_COMMAND} -E make_directory
        $<TARGET_FILE_DIR:pong>/fonts
    COMMAND ${CMAKE_COMMAND} -E copy
        ${CMAKE_SOURCE_DIR}/src/fonts/DS-DIGIT.ttf
        $<TARGET_FILE_DIR:pong>/fonts/DS-DIGIT.ttf
    COMMAND ${CMAKE_COMMAND} -E echo
        "Font copy complete."
)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)



































































































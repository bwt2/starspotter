cmake_minimum_required(VERSION 3.16)
project(index)

# set the output directory for built objects.
# This makes sure that the dynamic library goes into the build directory automatically.
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/$<CONFIGURATION>")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/$<CONFIGURATION>")

# This assumes the SDL source is available in vendored/SDL
add_subdirectory(vendored/SDL EXCLUDE_FROM_ALL)

# This assumes the SDL_image source is available in vendored/SDL_image
add_subdirectory(vendored/SDL_image EXCLUDE_FROM_ALL)

# This assumes the SDL_mixer source is available in vendored/SDL_mixer
add_subdirectory(vendored/SDL_mixer EXCLUDE_FROM_ALL)

# on Web targets, we need CMake to generate a HTML webpage.
if(EMSCRIPTEN)
  set(CMAKE_EXECUTABLE_SUFFIX ".html" CACHE INTERNAL "")
endif()

# Create your game executable target as usual
add_executable(index WIN32 src/main.cpp 
src/core/l_texture.cpp
src/core/l_timer.cpp
src/core/l_button.cpp
src/utils/state.cpp
src/game_states/index_state.cpp
src/game_states/main_state.cpp
src/game_states/exit_state.cpp)

if(EMSCRIPTEN)
  target_link_options(index PRIVATE
    "SHELL:--preload-file ${CMAKE_CURRENT_SOURCE_DIR}/src/assets@/src/assets"
  )
endif()

target_include_directories(index PRIVATE
  "${CMAKE_CURRENT_SOURCE_DIR}/src"
)

# Everything compiled into `index` will use C++20.
target_compile_features(index PRIVATE cxx_std_20)

# Link to the actual SDL3 library.
target_link_libraries(index PRIVATE SDL3_mixer::SDL3_mixer SDL3_image::SDL3_image SDL3::SDL3)

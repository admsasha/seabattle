cmake_minimum_required(VERSION 3.10)

project(main)

# SDL sources are in a subfolder named "SDL"
add_subdirectory(../../../third_party/SDL build-SDL-seabattle)

# Compilation of companion libraries
set(SDLIMAGE_VENDORED ON)
set(SDLIMAGE_AVIF OFF)
set(SDLIMAGE_WEBP OFF)
set(SDLIMAGE_TIFF OFF)
set(SDLIMAGE_TIF OFF)
add_subdirectory(../../../third_party/SDL_image build-image-seabattle EXCLUDE_FROM_ALL)

add_subdirectory(../../../third_party/SDL_ttf build-ttf-seabattle)

# SDL_mixer (used for playing audio)
set(SDLMIXER_MIDI_NATIVE OFF)     # disable formats we don't use to make the build faster and smaller. Also some of these don't work on all platforms so you'll need to do some experimentation.
set(SDLMIXER_GME OFF)
set(SDLMIXER_WAVPACK OFF)
set(SDLMIXER_MOD OFF)
set(SDLMIXER_OPUS OFF)
set(SDLMIXER_VENDORED ON)   # tell SDL_mixer to build its own dependencies
add_subdirectory(../../../third_party/SDL_mixer build-mixer-seabattle EXCLUDE_FROM_ALL)

# sources
add_subdirectory(../../../source build-seabattle)
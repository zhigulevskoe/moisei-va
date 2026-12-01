cmake_minimum_required(VERSION 4.5)
project(moisei-va)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(SRC src/main.cpp
        include/miniaudio/miniaudio.c
	include/tinyjson/TinyJSON.cpp
)

include(FetchContent)

#FetchContent_Declare(
#  TinyJSON
#  GIT_REPOSITORY https://github.com/FFMG/TinyJSON.git
#  GIT_TAG v0.2.8
#)
#FetchContent_MakeAvailable(TinyJSON)

# Adding vosk-api as a dependency
set(VOSK_VERSION 0.3.45)
FetchContent_Declare(
	vosk_api
	URL https://github.com/alphacep/vosk-api/releases/download/v0.3.45/vosk-linux-x86_64-${VOSK_VERSION}.zip
)
FetchContent_MakeAvailable(vosk_api)
add_library(vosk SHARED IMPORTED)
set_target_properties(vosk PROPERTIES
			   INTERFACE_INCLUDE_DIRECTORIES "${vosk_api_SOURCE_DIR}"
			   IMPORTED_LOCATION "${vosk_api_SOURCE_DIR}/libvosk.so"
			   IMPORTED_SONAME "libvosk.so")

add_executable(${PROJECT_NAME} ${SRC})

target_include_directories(${PROJECT_NAME} PRIVATE include/miniaudio include/tinyjson)
target_link_libraries(${PROJECT_NAME} PRIVATE vosk pthread dl m)


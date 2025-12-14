cmake_minimum_required(VERSION 3.10)
project(CGame)

set(CMAKE_CXX_STANDARD 11)

# Find necessary packages
find_package(OpenGL REQUIRED)
find_package(GLUT REQUIRED)

# Assimp
set(ASSIMP_ROOT_DIR /opt/homebrew/opt/assimp)
find_path(ASSIMP_INCLUDE_DIRS NAMES assimp/scene.h HINTS ${ASSIMP_ROOT_DIR}/include)
find_library(ASSIMP_LIBRARIES NAMES assimp HINTS ${ASSIMP_ROOT_DIR}/lib)

# DevIL
find_path(IL_INCLUDE_DIR NAMES IL/il.h)
find_library(IL_LIBRARIES NAMES IL)
find_library(ILU_LIBRARIES NAMES ILU)
find_library(ILUT_LIBRARIES NAMES ILUT)

if (NOT ASSIMP_INCLUDE_DIRS OR NOT ASSIMP_LIBRARIES)
    message(FATAL_ERROR "Assimp not found! Please run 'brew install assimp'")
endif()

if (NOT IL_INCLUDE_DIR OR NOT IL_LIBRARIES)
    message(FATAL_ERROR "DevIL not found! Please run 'brew install devil'")
endif()

include_directories(
    ${OPENGL_INCLUDE_DIR}
    ${GLUT_INCLUDE_DIR}
    ${ASSIMP_INCLUDE_DIRS}
    ${IL_INCLUDE_DIR}
    src/include
    src
)

file(GLOB SOURCES "src/*.cpp" "src/*.c")
# Exclude temporary/backup files starting with .
list(FILTER SOURCES EXCLUDE REGEX "/\\.")

add_executable(CGame ${SOURCES})

target_link_libraries(CGame
    ${OPENGL_LIBRARIES}
    ${GLUT_LIBRARIES}
    ${ASSIMP_LIBRARIES}
    ${IL_LIBRARIES}
    ${ILU_LIBRARIES}
    ${ILUT_LIBRARIES}
)

# Suppress deprecated warnings for GLUT on macOS
if(APPLE)
    target_compile_definitions(CGame PRIVATE GL_SILENCE_DEPRECATION)
endif()

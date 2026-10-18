cmake_minimum_required(VERSION 3.25)

project(SCARASIM
    VERSION 1.0
    LANGUAGES CXX
)

# Project root
set(PROJECT_ROOT "${CMAKE_CURRENT_SOURCE_DIR}")

set(RAYLIB_DIR "${PROJECT_ROOT}/libs/raylib-6.0_win64_msvc16")

# Define source and header files.
include(source_groups.cmake)

# Create executable.
add_executable(${PROJECT_NAME}
    ${PROJECT_SOURCES}
    ${PROJECT_HEADERS}
)

target_compile_features(${PROJECT_NAME} PRIVATE cxx_std_17)

# Set Visual Studio debugger working directory
set_property(TARGET ${PROJECT_NAME}
    PROPERTY VS_DEBUGGER_WORKING_DIRECTORY
    "$<TARGET_FILE_DIR:${PROJECT_NAME}>"
)

# Header search path.
target_include_directories(${PROJECT_NAME} PRIVATE
	${PROJECT_ROOT}/src
	"${RAYLIB_DIR}/include"
)

target_link_directories(${PROJECT_NAME} PRIVATE "${RAYLIB_DIR}/lib")

# Link raylib alongside Windows native graphics dependencies
target_link_libraries(${PROJECT_NAME} PRIVATE 
    raylib 
    winmm 
    gdi32 
    opengl32
)

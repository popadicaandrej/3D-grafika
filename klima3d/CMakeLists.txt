cmake_minimum_required(VERSION 3.10)
project(AC_Simulation_3D)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Find required packages
# Prefer config packages (vcpkg), but allow non-config discovery if user installed deps elsewhere.
find_package(glfw3 CONFIG QUIET)
if(NOT glfw3_FOUND)
    find_package(glfw3 REQUIRED)
endif()
find_package(OpenGL REQUIRED)

# Prefer vcpkg-provided GLAD if available, otherwise fall back to local glad.c.
# This makes the project buildable on Windows without manually generating glad.c.
option(ACSIM_USE_VCPKG_GLAD "Use vcpkg GLAD package if available" ON)
set(ACSIM_GLAD_MODE "AUTO" CACHE STRING "GLAD mode: AUTO, VCPKG, LOCAL")
set_property(CACHE ACSIM_GLAD_MODE PROPERTY STRINGS AUTO VCPKG LOCAL)

# Include directories
include_directories(
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${OPENGL_INCLUDE_DIRS}
)

# Source files (glad.c is optional; see GLAD selection logic below)
set(SOURCES
    main.cpp
)

# Header files (for IDE organization)
set(HEADERS
    Camera.h
    Shader.h
    Mesh.h
    ACUnit.h
    Bowl.h
    Droplet.h
    Models.h
    StudentOverlay.h
)

# Create executable
add_executable(${PROJECT_NAME} ${SOURCES} ${HEADERS})

# -----------------------
# GLAD selection & linking
# -----------------------
set(_acsim_want_vcpkg_glad FALSE)
set(_acsim_want_local_glad FALSE)

if(ACSIM_GLAD_MODE STREQUAL "VCPKG")
    set(_acsim_want_vcpkg_glad TRUE)
elseif(ACSIM_GLAD_MODE STREQUAL "LOCAL")
    set(_acsim_want_local_glad TRUE)
else() # AUTO
    if(ACSIM_USE_VCPKG_GLAD)
        set(_acsim_want_vcpkg_glad TRUE)
    endif()
endif()

if(_acsim_want_vcpkg_glad)
    find_package(glad CONFIG QUIET)
    if(glad_FOUND)
        message(STATUS "GLAD: using vcpkg package (glad::glad)")
        target_link_libraries(${PROJECT_NAME} PRIVATE glad::glad)
    else()
        message(STATUS "GLAD: vcpkg package not found; trying local glad.c fallback")
        set(_acsim_want_local_glad TRUE)
    endif()
endif()

if(_acsim_want_local_glad)
    if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/glad.c")
        message(STATUS "GLAD: using local glad.c in project root")
        target_sources(${PROJECT_NAME} PRIVATE glad.c)
        target_include_directories(${PROJECT_NAME} PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
    else()
        message(FATAL_ERROR "GLAD not found. Either install it via vcpkg (recommended) or place glad.c + glad/ + KHR/ in the project root.")
    endif()
endif()

# Link libraries
target_link_libraries(${PROJECT_NAME} PRIVATE
    glfw
    ${OPENGL_LIBRARIES}
    ${CMAKE_DL_LIBS}  # For dynamic linking (needed by GLAD on some platforms)
)

# Platform-specific settings
if(UNIX AND NOT APPLE)
    target_link_libraries(${PROJECT_NAME} pthread)
endif()

# Copy shaders to build directory (optional - only if using external shader files)
# configure_file(${CMAKE_CURRENT_SOURCE_DIR}/shader.vert ${CMAKE_CURRENT_BINARY_DIR}/shader.vert COPYONLY)
# configure_file(${CMAKE_CURRENT_SOURCE_DIR}/shader.frag ${CMAKE_CURRENT_BINARY_DIR}/shader.frag COPYONLY)

# Set output directory
set_target_properties(${PROJECT_NAME} PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin
)

add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
    ${CMAKE_CURRENT_SOURCE_DIR}/assets
    $<TARGET_FILE_DIR:${PROJECT_NAME}>/assets
)

# Print build information
message(STATUS "Build type: ${CMAKE_BUILD_TYPE}")
message(STATUS "C++ compiler: ${CMAKE_CXX_COMPILER}")
message(STATUS "C++ flags: ${CMAKE_CXX_FLAGS}")


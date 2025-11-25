cmake_minimum_required(VERSION 3.15)
project(DirectX11Engine)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Set output directories
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)

# DirectX11 paths (adjust if needed)
set(DIRECTX_ROOT "C:/Program Files (x86)/Windows Kits/10")
set(DIRECTX_INCLUDE_DIR "${DIRECTX_ROOT}/Include")
set(DIRECTX_LIB_DIR "${DIRECTX_ROOT}/Lib")

# Find the latest Windows SDK version
file(GLOB SDK_VERSIONS "${DIRECTX_INCLUDE_DIR}/*")
list(SORT SDK_VERSIONS)
list(REVERSE SDK_VERSIONS)
list(GET SDK_VERSIONS 0 LATEST_SDK)
get_filename_component(LATEST_SDK_VERSION ${LATEST_SDK} NAME)

set(DIRECTX_INCLUDE_DIR "${DIRECTX_INCLUDE_DIR}/${LATEST_SDK_VERSION}/um")
set(DIRECTX_LIB_DIR "${DIRECTX_LIB_DIR}/${LATEST_SDK_VERSION}/um/x64")

# Include directories
include_directories(
    ${DIRECTX_INCLUDE_DIR}
    ${CMAKE_SOURCE_DIR}
)

# Engine Core Sources
set(ENGINE_CORE_SOURCES
    Engine/Core/Window.cpp
    Engine/Core/Renderer.cpp
    Engine/Core/Input.cpp
    Engine/Core/Game.cpp
    Engine/Core/Camera.cpp
    Engine/Core/ResourceManager.cpp
    Engine/Core/GameObject.cpp
    Engine/Core/Scene.cpp
    Engine/Core/Profiler.cpp
)

# Engine Graphics Sources
set(ENGINE_GRAPHICS_SOURCES
    Engine/Graphics/Shader.cpp
    Engine/Graphics/Mesh.cpp
    Engine/Graphics/ConstantBuffer.cpp
    Engine/Graphics/Texture.cpp
    Engine/Graphics/Model.cpp
    Engine/Graphics/ImGuiManager.cpp
    Engine/Graphics/Light.cpp
    Engine/Graphics/ParticleSystem.cpp
    Engine/Graphics/PostProcess.cpp
    Engine/Graphics/ShaderEditor.cpp
)

# Engine Physics Sources
set(ENGINE_PHYSICS_SOURCES
    Engine/Physics/PhysicsWorld.cpp
)

# Engine Audio Sources
set(ENGINE_AUDIO_SOURCES
    Engine/Audio/AudioSystem.cpp
)

# Example Sources
set(EXAMPLE_SOURCES
    Examples/ExampleGame.cpp
)

# Engine Animation Sources
set(ENGINE_ANIMATION_SOURCES
    Engine/Animation/Animation.cpp
)

# All sources
set(ALL_SOURCES
    main.cpp
    ${ENGINE_CORE_SOURCES}
    ${ENGINE_GRAPHICS_SOURCES}
    ${ENGINE_PHYSICS_SOURCES}
    ${ENGINE_AUDIO_SOURCES}
    ${ENGINE_ANIMATION_SOURCES}
    ${EXAMPLE_SOURCES}
)

# Create executable
add_executable(${PROJECT_NAME} ${ALL_SOURCES})

# Find vcpkg and set up toolchain
if(NOT DEFINED CMAKE_TOOLCHAIN_FILE)
    if(EXISTS "C:/vcpkg/scripts/buildsystems/vcpkg.cmake")
        set(CMAKE_TOOLCHAIN_FILE "C:/vcpkg/scripts/buildsystems/vcpkg.cmake" CACHE STRING "")
        message(STATUS "Using vcpkg toolchain: C:/vcpkg/scripts/buildsystems/vcpkg.cmake")
    elseif(EXISTS "C:/tools/vcpkg/scripts/buildsystems/vcpkg.cmake")
        set(CMAKE_TOOLCHAIN_FILE "C:/tools/vcpkg/scripts/buildsystems/vcpkg.cmake" CACHE STRING "")
        message(STATUS "Using vcpkg toolchain: C:/tools/vcpkg/scripts/buildsystems/vcpkg.cmake")
    elseif(DEFINED ENV{VCPKG_ROOT} AND EXISTS "$ENV{VCPKG_ROOT}/scripts/buildsystems/vcpkg.cmake")
        set(CMAKE_TOOLCHAIN_FILE "$ENV{VCPKG_ROOT}/scripts/buildsystems/vcpkg.cmake" CACHE STRING "")
        message(STATUS "Using vcpkg toolchain: $ENV{VCPKG_ROOT}/scripts/buildsystems/vcpkg.cmake")
    endif()
endif()

# Determine vcpkg root for manual search fallback
if(DEFINED ENV{VCPKG_ROOT})
    set(VCPKG_ROOT "$ENV{VCPKG_ROOT}")
elseif(EXISTS "C:/vcpkg")
    set(VCPKG_ROOT "C:/vcpkg")
elseif(EXISTS "C:/tools/vcpkg")
    set(VCPKG_ROOT "C:/tools/vcpkg")
elseif(EXISTS "$ENV{USERPROFILE}/vcpkg")
    set(VCPKG_ROOT "$ENV{USERPROFILE}/vcpkg")
endif()

# Find ImGui
find_package(imgui CONFIG QUIET)
if(NOT imgui_FOUND)
    find_package(imgui QUIET)
endif()

# Find Assimp
find_package(assimp CONFIG QUIET)
if(NOT assimp_FOUND)
    find_package(assimp QUIET)
endif()

if(NOT assimp_FOUND)
    # Try to find assimp manually
    set(ASSIMP_ROOT_DIR "" CACHE PATH "Assimp root directory")
    if(ASSIMP_ROOT_DIR)
        set(ASSIMP_INCLUDE_DIRS "${ASSIMP_ROOT_DIR}/include")
        set(ASSIMP_LIBRARY_DIRS "${ASSIMP_ROOT_DIR}/lib")
        find_library(ASSIMP_LIBRARY
            NAMES assimp assimp-vc143-mt assimp-vc142-mt assimp-vc141-mt
            PATHS ${ASSIMP_LIBRARY_DIRS}
        )
    else()
        # Try common installation paths including vcpkg
        set(SEARCH_PATHS_INCLUDE
            "C:/Program Files/Assimp/include"
            "C:/assimp/include"
        )
        set(SEARCH_PATHS_LIB
            "C:/Program Files/Assimp/lib"
            "C:/assimp/lib"
        )
        
        if(VCPKG_ROOT)
            list(APPEND SEARCH_PATHS_INCLUDE
                "${VCPKG_ROOT}/installed/x64-windows/include"
                "${VCPKG_ROOT}/installed/x86-windows/include"
            )
            list(APPEND SEARCH_PATHS_LIB
                "${VCPKG_ROOT}/installed/x64-windows/lib"
                "${VCPKG_ROOT}/installed/x86-windows/lib"
            )
        endif()
        
        if(DEFINED ENV{VCPKG_ROOT})
            list(APPEND SEARCH_PATHS_INCLUDE
                "$ENV{VCPKG_ROOT}/installed/x64-windows/include"
                "$ENV{VCPKG_ROOT}/installed/x86-windows/include"
            )
            list(APPEND SEARCH_PATHS_LIB
                "$ENV{VCPKG_ROOT}/installed/x64-windows/lib"
                "$ENV{VCPKG_ROOT}/installed/x86-windows/lib"
            )
        endif()
        
        find_path(ASSIMP_INCLUDE_DIRS
            NAMES assimp/Importer.hpp
            PATHS ${SEARCH_PATHS_INCLUDE}
        )
        find_library(ASSIMP_LIBRARY
            NAMES assimp assimp-vc143-mt assimp-vc142-mt assimp-vc141-mt
            PATHS ${SEARCH_PATHS_LIB}
        )
    endif()
endif()

if(assimp_FOUND)
    # Use modern CMake target if available
    if(TARGET assimp::assimp)
        target_link_libraries(${PROJECT_NAME} PRIVATE assimp::assimp)
        message(STATUS "Found Assimp via CMake target: assimp::assimp")
        add_definitions(-DASSIMP_ENABLED)
    else()
        # Fallback to manual linking
        include_directories(${ASSIMP_INCLUDE_DIRS})
        if(ASSIMP_LIBRARY_DIRS)
            target_link_directories(${PROJECT_NAME} PRIVATE ${ASSIMP_LIBRARY_DIRS})
        endif()
        if(ASSIMP_LIBRARY)
            target_link_libraries(${PROJECT_NAME} PRIVATE ${ASSIMP_LIBRARY})
            message(STATUS "Found Assimp: ${ASSIMP_LIBRARY}")
        endif()
        if(ASSIMP_INCLUDE_DIRS)
            message(STATUS "Assimp Include: ${ASSIMP_INCLUDE_DIRS}")
        endif()
        add_definitions(-DASSIMP_ENABLED)
    endif()
elseif(ASSIMP_INCLUDE_DIRS AND ASSIMP_LIBRARY)
    include_directories(${ASSIMP_INCLUDE_DIRS})
    target_link_directories(${PROJECT_NAME} PRIVATE ${ASSIMP_LIBRARY_DIRS})
    message(STATUS "Found Assimp: ${ASSIMP_LIBRARY}")
    message(STATUS "Assimp Include: ${ASSIMP_INCLUDE_DIRS}")
    add_definitions(-DASSIMP_ENABLED)
else()
    message(WARNING "Assimp not found. Model loading will not work. Please install Assimp or set ASSIMP_ROOT_DIR.")
    message(WARNING "You can install Assimp using: vcpkg install assimp:x64-windows")
    message(WARNING "Or run: install_assimp.bat")
    add_definitions(-DASSIMP_DISABLED)
endif()

# Link libraries
target_link_libraries(${PROJECT_NAME} PRIVATE
    d3d11
    dxgi
    d3dcompiler
    winmm
    shell32  # For drag and drop
)

# Link ImGui if found
if(imgui_FOUND)
    if(TARGET imgui::imgui)
        target_link_libraries(${PROJECT_NAME} PRIVATE imgui::imgui)
        message(STATUS "Found ImGui via CMake target")
    else()
        # Try to find ImGui manually
        find_path(IMGUI_INCLUDE_DIR
            NAMES imgui.h
            PATHS
                "${VCPKG_ROOT}/installed/x64-windows/include"
                "${VCPKG_ROOT}/installed/x86-windows/include"
        )
        if(IMGUI_INCLUDE_DIR)
            include_directories(${IMGUI_INCLUDE_DIR})
            message(STATUS "Found ImGui include: ${IMGUI_INCLUDE_DIR}")
        endif()
    endif()
    add_definitions(-DIMGUI_ENABLED)
else()
    message(WARNING "ImGui not found. GUI features will be disabled.")
    message(WARNING "Install with: vcpkg install imgui:x64-windows")
    add_definitions(-DIMGUI_DISABLED)
endif()

# Assimp linking is handled above

# Additional linker directories
target_link_directories(${PROJECT_NAME} PRIVATE ${DIRECTX_LIB_DIR})

# Copy shader files to output directory
file(COPY Engine/Shaders DESTINATION ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/Engine)

# Windows-specific settings
if(WIN32)
    set_target_properties(${PROJECT_NAME} PROPERTIES
        WIN32_EXECUTABLE TRUE
    )
endif()


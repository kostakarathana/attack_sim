cmake_minimum_required(VERSION 3.20)
project(AttackSim VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Build type
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release)
endif()

# Compiler flags
set(CMAKE_CXX_FLAGS_DEBUG "-g -O0 -DDEBUG")
set(CMAKE_CXX_FLAGS_RELEASE "-O2 -DNDEBUG")

if(CMAKE_CXX_COMPILER_ID MATCHES "Clang|GNU")
    add_compile_options(-Wall -Wextra -Wpedantic -Wno-unused-parameter)
endif()

# =============================================================================
# Dependencies
# =============================================================================

include(FetchContent)

# Box2D 2.4.1
FetchContent_Declare(
    box2d
    GIT_REPOSITORY https://github.com/erincatto/box2d.git
    GIT_TAG v2.4.1
)
set(BOX2D_BUILD_UNIT_TESTS OFF CACHE BOOL "" FORCE)
set(BOX2D_BUILD_TESTBED OFF CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(box2d)

# SDL2
find_package(SDL2 REQUIRED)

# SDL2_ttf
find_package(PkgConfig QUIET)
if(PkgConfig_FOUND)
    pkg_check_modules(SDL2_TTF IMPORTED_TARGET SDL2_ttf)
    pkg_check_modules(SDL2_GFX IMPORTED_TARGET SDL2_gfx)
endif()

if(NOT SDL2_TTF_FOUND)
    find_library(SDL2_TTF_LIBRARIES NAMES SDL2_ttf)
    find_path(SDL2_TTF_INCLUDE_DIRS NAMES SDL2/SDL_ttf.h SDL_ttf.h)
endif()

if(NOT SDL2_GFX_FOUND)
    find_library(SDL2_GFX_LIBRARIES NAMES SDL2_gfx)
    find_path(SDL2_GFX_INCLUDE_DIRS NAMES SDL2/SDL2_gfxPrimitives.h SDL2_gfxPrimitives.h)
endif()

# =============================================================================
# Source files
# =============================================================================

set(CORE_SOURCES
    src/core/Application.cpp
    src/core/Window.cpp
    src/core/Timer.cpp
    src/core/InputManager.cpp
    src/core/EventBus.cpp
)

set(MATH_SOURCES
    # Header-only
)

set(PHYSICS_SOURCES
    src/physics/PhysicsWorld.cpp
    src/physics/CollisionListener.cpp
    src/physics/PhysicsDebugDraw.cpp
)

set(RAGDOLL_SOURCES
    src/ragdoll/BodyPart.cpp
    src/ragdoll/Ragdoll.cpp
    src/ragdoll/RagdollFactory.cpp
    src/ragdoll/AnatomyConfig.cpp
)

set(DAMAGE_SOURCES
    src/damage/Injury.cpp
    src/damage/BodyPartHealth.cpp
    src/damage/DamageSystem.cpp
    src/damage/DamageCalculator.cpp
)

set(GORE_SOURCES
    src/gore/BloodSystem.cpp
    src/gore/BloodPool.cpp
    src/gore/BloodSplatter.cpp
    src/gore/WoundRenderer.cpp
)

set(PARTICLES_SOURCES
    src/particles/ParticlePool.cpp
    src/particles/ParticleEmitter.cpp
    src/particles/ParticleSystem.cpp
    src/particles/BloodEmitter.cpp
)

set(RENDERING_SOURCES
    src/rendering/Renderer.cpp
    src/rendering/Camera.cpp
    src/rendering/ShapeDrawer.cpp
    src/rendering/RagdollRenderer.cpp
    src/rendering/RoomRenderer.cpp
    src/rendering/ParticleRenderer.cpp
    src/rendering/HumanRenderer.cpp
)

set(INTERACTION_SOURCES
    src/interaction/DragController.cpp
    src/interaction/MouseJointManager.cpp
)

set(UI_SOURCES
    src/ui/UIManager.cpp
    src/ui/DamagePanel.cpp
    src/ui/BodyDiagram.cpp
    src/ui/TextRenderer.cpp
)

set(ROOM_SOURCES
    src/room/Room.cpp
    src/room/Surface.cpp
)

set(SCENE_SOURCES
    src/scene/GameScene.cpp
)

set(AI_SOURCES
    src/ai/BehaviorSystem.cpp
)

set(ALL_SOURCES
    src/main.cpp
    ${CORE_SOURCES}
    ${PHYSICS_SOURCES}
    ${RAGDOLL_SOURCES}
    ${DAMAGE_SOURCES}
    ${GORE_SOURCES}
    ${PARTICLES_SOURCES}
    ${RENDERING_SOURCES}
    ${INTERACTION_SOURCES}
    ${UI_SOURCES}
    ${ROOM_SOURCES}
    ${SCENE_SOURCES}
    ${AI_SOURCES}
)

# =============================================================================
# Executable
# =============================================================================

add_executable(${PROJECT_NAME} ${ALL_SOURCES})

target_include_directories(${PROJECT_NAME} PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/src
    ${SDL2_INCLUDE_DIRS}
)

if(SDL2_TTF_INCLUDE_DIRS)
    target_include_directories(${PROJECT_NAME} PRIVATE ${SDL2_TTF_INCLUDE_DIRS})
endif()

if(SDL2_GFX_INCLUDE_DIRS)
    target_include_directories(${PROJECT_NAME} PRIVATE ${SDL2_GFX_INCLUDE_DIRS})
endif()

# Link libraries
target_link_libraries(${PROJECT_NAME} PRIVATE
    box2d
    ${SDL2_LIBRARIES}
)

if(TARGET PkgConfig::SDL2_TTF)
    target_link_libraries(${PROJECT_NAME} PRIVATE PkgConfig::SDL2_TTF)
elseif(SDL2_TTF_LIBRARIES)
    target_link_libraries(${PROJECT_NAME} PRIVATE ${SDL2_TTF_LIBRARIES})
else()
    target_link_libraries(${PROJECT_NAME} PRIVATE SDL2_ttf)
endif()

if(TARGET PkgConfig::SDL2_GFX)
    target_link_libraries(${PROJECT_NAME} PRIVATE PkgConfig::SDL2_GFX)
elseif(SDL2_GFX_LIBRARIES)
    target_link_libraries(${PROJECT_NAME} PRIVATE ${SDL2_GFX_LIBRARIES})
else()
    target_link_libraries(${PROJECT_NAME} PRIVATE SDL2_gfx)
endif()

# macOS framework
if(APPLE)
    target_link_libraries(${PROJECT_NAME} PRIVATE "-framework Cocoa")
endif()

# =============================================================================
# Install
# =============================================================================

install(TARGETS ${PROJECT_NAME} RUNTIME DESTINATION bin)
install(DIRECTORY assets/ DESTINATION share/${PROJECT_NAME}/assets)

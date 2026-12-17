cmake_minimum_required(VERSION 3.21)
project(CastleBuilder LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# ---- Project layout ---------------------------------------------------------
set(CLIENT_SOURCE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/client source")
set(EXE_OUTPUT_DIR    "${CMAKE_CURRENT_SOURCE_DIR}/bin")

# Put the .exe in <project>/bin (also for multi-config generators, which
# would otherwise add a Debug/ or Release/ subfolder).
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${EXE_OUTPUT_DIR}")
foreach(CFG DEBUG RELEASE RELWITHDEBINFO MINSIZEREL)
    set(CMAKE_RUNTIME_OUTPUT_DIRECTORY_${CFG} "${EXE_OUTPUT_DIR}")
endforeach()

# ---- Dependencies (installed by vcpkg, see vcpkg.json) ----------------------
find_package(SDL2 CONFIG REQUIRED)
find_package(SDL2_image CONFIG REQUIRED)
find_package(SDL2_ttf CONFIG REQUIRED)
find_package(pugixml CONFIG REQUIRED)

# ---- Sources: every .cpp/.h inside "client source" is picked up automatically
file(GLOB_RECURSE CLIENT_SOURCES CONFIGURE_DEPENDS
    "${CLIENT_SOURCE_DIR}/*.cpp")
	
# Debug: show all discovered source files
message(STATUS "CastleBuilder source files:")
foreach(SOURCE_FILE ${CLIENT_SOURCES})
    message(STATUS "  ${SOURCE_FILE}")
endforeach()

add_executable(CastleBuilder ${CLIENT_SOURCES} "client source/Hud/FriendSlot.cpp")
target_include_directories(CastleBuilder PRIVATE "${CLIENT_SOURCE_DIR}")

target_link_libraries(CastleBuilder PRIVATE
    $<TARGET_NAME_IF_EXISTS:SDL2::SDL2main>
    $<IF:$<TARGET_EXISTS:SDL2::SDL2>,SDL2::SDL2,SDL2::SDL2-static>
    $<IF:$<TARGET_EXISTS:SDL2_image::SDL2_image>,SDL2_image::SDL2_image,SDL2_image::SDL2_image-static>
    $<IF:$<TARGET_EXISTS:SDL2_ttf::SDL2_ttf>,SDL2_ttf::SDL2_ttf,SDL2_ttf::SDL2_ttf-static>
    pugixml::pugixml)

if (MSVC)
    target_compile_options(CastleBuilder PRIVATE /W4)
endif()

# ---- Copy assets next to the executable ----------------------

add_custom_target(CopyAssets ALL
    COMMAND ${CMAKE_COMMAND} -E copy_directory
            "${CMAKE_CURRENT_SOURCE_DIR}/img"
            "$<TARGET_FILE_DIR:CastleBuilder>/img"

    COMMAND ${CMAKE_COMMAND} -E copy_directory
            "${CMAKE_CURRENT_SOURCE_DIR}/config"
            "$<TARGET_FILE_DIR:CastleBuilder>/config"

    COMMENT "Copying config files..."
)

add_dependencies(CastleBuilder CopyAssets)
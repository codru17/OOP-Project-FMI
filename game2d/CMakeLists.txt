cmake_minimum_required(VERSION 3.24)

project(game2d LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include(FetchContent)
set(BUILD_SHARED_LIBS OFF CACHE BOOL "" FORCE)
set(SFML_BUILD_NETWORK OFF CACHE BOOL "" FORCE)
FetchContent_Declare(SFML
    GIT_REPOSITORY https://github.com/SFML/SFML.git
    GIT_TAG 3.0.2
    GIT_SHALLOW ON
    EXCLUDE_FROM_ALL
    SYSTEM)
FetchContent_MakeAvailable(SFML)

file(GLOB_RECURSE SOURCES CONFIGURE_DEPENDS ${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp)

file(GLOB_RECURSE HEADERS CONFIGURE_DEPENDS ${CMAKE_CURRENT_SOURCE_DIR}/include/*.h)

add_executable(game2d ${SOURCES} ${HEADERS})

target_include_directories(game2d PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include)

target_link_libraries(game2d PRIVATE SFML::Graphics SFML::Window SFML::System SFML::Audio)

if(MSVC)
    target_compile_options(game2d PRIVATE /W4)
else()
    target_compile_options(game2d PRIVATE -Wall -Wextra -Wpedantic)
    if(MINGW)
        target_link_options(game2d PRIVATE -static-libgcc -static-libstdc++)
    endif()
endif()

add_custom_target(copy_assets ALL
    COMMAND ${CMAKE_COMMAND} -E copy_directory
            ${CMAKE_CURRENT_SOURCE_DIR}/assets $<TARGET_FILE_DIR:game2d>/assets
    COMMENT "Copying assets/ next to the executable")
add_dependencies(game2d copy_assets)

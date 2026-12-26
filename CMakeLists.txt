cmake_minimum_required(VERSION 3.18)
project(SplatModTemplate LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Override with -DSPLATMOD_LOCAL_SDK_DIR=/path/to/SplatPortEngine to test against a local SDK.
set(SPLATMOD_LOCAL_SDK_DIR "" CACHE PATH "Optional local SplatPortEngine directory instead of fetching from GitHub")
set(SPLATMOD_REPO_URL "https://github.com/PC-PORTERS/SplatPC-Splatoon-Native-PC-Port.git" CACHE STRING "Official SplatPC repository URL")
set(SPLATMOD_REPO_TAG "main" CACHE STRING "Git tag or branch to fetch the Mod SDK from")
set(SPLATMOD_OUTPUT_DIR "${CMAKE_BINARY_DIR}/mods" CACHE PATH "Output directory for the compiled mod binary")

if(SPLATMOD_LOCAL_SDK_DIR)
    add_subdirectory("${SPLATMOD_LOCAL_SDK_DIR}/ModSdk" "${CMAKE_BINARY_DIR}/SplatPortModSdk")
else()
    include(FetchContent)
    FetchContent_Declare(
        SplatPortModSdkRepo
        GIT_REPOSITORY "${SPLATMOD_REPO_URL}"
        GIT_TAG "${SPLATMOD_REPO_TAG}"
        GIT_SHALLOW TRUE
        SOURCE_SUBDIR "SplatPortEngine/ModSdk"
    )
    FetchContent_MakeAvailable(SplatPortModSdkRepo)
endif()

file(GLOB_RECURSE Sources CONFIGURE_DEPENDS "src/*.cpp")

add_library(${PROJECT_NAME} MODULE ${Sources})

target_link_libraries(${PROJECT_NAME}
    PRIVATE
        SplatPortModSdk
)
target_include_directories(${PROJECT_NAME}
    PRIVATE
        "${CMAKE_CURRENT_SOURCE_DIR}/include"
)

if(MSVC)
    target_compile_options(${PROJECT_NAME} PRIVATE /W4 /utf-8)
else()
    target_compile_options(${PROJECT_NAME} PRIVATE -Wall -Wextra -fvisibility=hidden)
endif()

set_target_properties(${PROJECT_NAME} PROPERTIES
    PREFIX ""
    OUTPUT_NAME "${PROJECT_NAME}"
    LIBRARY_OUTPUT_DIRECTORY "${SPLATMOD_OUTPUT_DIR}"
    RUNTIME_OUTPUT_DIRECTORY "${SPLATMOD_OUTPUT_DIR}"
)

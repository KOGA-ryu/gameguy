cmake_minimum_required(VERSION 3.20)

project(gameguy LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(gameguy_core
    src/chunk/ChunkBinary.cpp
    src/chunk/ChunkBuilder.cpp
    src/chunk/ChunkGeometry.cpp
    src/chunk/ChunkPreview.cpp
    src/chunk/ChunkRecipe.cpp
    src/chunk/ChunkValidator.cpp
)

target_include_directories(gameguy_core
    PUBLIC
        "${CMAKE_CURRENT_SOURCE_DIR}/include"
)

target_compile_features(gameguy_core PUBLIC cxx_std_20)

if(MSVC)
    target_compile_options(gameguy_core PRIVATE /W4)
else()
    target_compile_options(gameguy_core PRIVATE -Wall -Wextra -Wpedantic)
endif()

enable_testing()

function(add_gameguy_test target source)
    add_executable(${target} ${source})
    target_link_libraries(${target} PRIVATE gameguy_core)
    add_test(NAME ${target} COMMAND ${target})
endfunction()

add_gameguy_test(gameguy_chunk_validator_spec_tests tests/chunk/ChunkValidatorSpecTests.cpp)
add_gameguy_test(gameguy_chunk_validator_terrain_tests tests/chunk/ChunkValidatorTerrainTests.cpp)
add_gameguy_test(gameguy_chunk_validator_blueprint_tests tests/chunk/ChunkValidatorBlueprintTests.cpp)
add_gameguy_test(gameguy_chunk_binary_roundtrip_tests tests/chunk/ChunkBinaryRoundTripTests.cpp)
add_gameguy_test(gameguy_chunk_geometry_tests tests/chunk/ChunkGeometryTests.cpp)
add_gameguy_test(gameguy_chunk_builder_tests tests/chunk/ChunkBuilderTests.cpp)
add_gameguy_test(gameguy_chunk_recipe_tests tests/chunk/ChunkRecipeTests.cpp)

add_executable(gameguy_chunk_make_blank tools/chunk_make_blank/main.cpp)
target_link_libraries(gameguy_chunk_make_blank PRIVATE gameguy_core)

add_executable(gameguy_chunk_make_recipe_demo tools/chunk_make_recipe_demo/main.cpp)
target_link_libraries(gameguy_chunk_make_recipe_demo PRIVATE gameguy_core)

add_executable(gameguy_chunk_compare tools/chunk_compare/main.cpp)
target_link_libraries(gameguy_chunk_compare PRIVATE gameguy_core)

add_executable(gameguy_chunk_preview tools/chunk_preview/main.cpp)
target_link_libraries(gameguy_chunk_preview PRIVATE gameguy_core)

add_executable(gameguy_chunk_validate tools/chunk_validate/main.cpp)
target_link_libraries(gameguy_chunk_validate PRIVATE gameguy_core)

add_executable(gameguy_chunk_inspect tools/chunk_inspect/main.cpp)
target_link_libraries(gameguy_chunk_inspect PRIVATE gameguy_core)

#include "gameguy/chunk/ChunkBinary.hpp"
#include "gameguy/chunk/ChunkGeometry.hpp"
#include "gameguy/chunk/ChunkRecipe.hpp"

#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <exception>
#include <filesystem>
#include <iostream>

namespace {

std::size_t countNonZero(const std::array<std::uint8_t, gameguy::chunk::kChunkCellCount>& values) {
    return static_cast<std::size_t>(std::count_if(values.begin(), values.end(), [](std::uint8_t value) {
        return value != 0;
    }));
}

void ensureParentDirectory(const std::filesystem::path& path) {
    const std::filesystem::path parent = path.parent_path();
    if (!parent.empty()) {
        std::filesystem::create_directories(parent);
    }
}

gameguy::chunk::ChunkRecipe makeDemoRecipe(const gameguy::chunk::ChunkSpec& spec) {
    return gameguy::chunk::ChunkRecipe{
        .ops = {
            gameguy::chunk::ChunkRecipeOp{
                .type = gameguy::chunk::ChunkRecipeOp::Type::FillHeight,
                .fillHeight = gameguy::chunk::FillHeightOp{
                    .heightM = spec.zMin,
                },
            },
            gameguy::chunk::ChunkRecipeOp{
                .type = gameguy::chunk::ChunkRecipeOp::Type::SetHeightDisc,
                .setHeightDisc = gameguy::chunk::SetHeightDiscOp{
                    .centerM = gameguy::chunk::Vec2{0.0f, 0.0f},
                    .radiusM = 4.0f,
                    .heightM = 2.0f,
                },
            },
            gameguy::chunk::ChunkRecipeOp{
                .type = gameguy::chunk::ChunkRecipeOp::Type::FlattenRect,
                .flattenRect = gameguy::chunk::FlattenRectOp{
                    .centerM = gameguy::chunk::Vec2{0.0f, 0.0f},
                    .sizeM = gameguy::chunk::Vec2{4.0f, 3.0f},
                    .heightM = 1.5f,
                },
            },
            gameguy::chunk::ChunkRecipeOp{
                .type = gameguy::chunk::ChunkRecipeOp::Type::CutHeightDisc,
                .cutHeightDisc = gameguy::chunk::CutHeightDiscOp{
                    .centerM = gameguy::chunk::Vec2{2.5f, -1.5f},
                    .radiusM = 2.0f,
                    .depthM = 0.5f,
                },
            },
        },
    };
}

void printSuccessSummary(const std::filesystem::path& outputPath, const gameguy::chunk::ChunkTerrain& terrain) {
    const auto [minHeight, maxHeight] = std::minmax_element(terrain.heightM.begin(), terrain.heightM.end());

    std::cout << "wrote recipe demo terrain: " << outputPath << '\n';
    std::cout << "height min: " << *minHeight << '\n';
    std::cout << "height max: " << *maxHeight << '\n';
    std::cout << "walkable cells: " << countNonZero(terrain.walkableMask) << '\n';
    std::cout << "slope cells: " << countNonZero(terrain.slopeMask) << '\n';
    std::cout << "fall edge cells: " << countNonZero(terrain.fallEdgeMask) << '\n';
}

} // namespace

int main(int argc, char** argv) {
    if (argc != 2) {
        std::cerr << "usage: gameguy_chunk_make_recipe_demo <output_terrain.bin>\n";
        return 2;
    }

    try {
        const std::filesystem::path outputPath = argv[1];
        const gameguy::chunk::ChunkSpec spec;
        const gameguy::chunk::ChunkRecipe recipe = makeDemoRecipe(spec);
        const gameguy::chunk::ChunkRecipeResult result = gameguy::chunk::ChunkRecipeExecutor::execute(spec, recipe);

        if (!result.ok()) {
            std::cerr << result.report.toText();
            return 1;
        }

        ensureParentDirectory(outputPath);
        gameguy::chunk::ChunkBinaryWriter::writeTerrain(outputPath, result.terrain);
        printSuccessSummary(outputPath, result.terrain);
        return 0;
    } catch (const std::exception& error) {
        std::cerr << "FAIL: " << error.what() << '\n';
        return 1;
    }
}

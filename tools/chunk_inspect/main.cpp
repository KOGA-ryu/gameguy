#include "gameguy/chunk/ChunkBinary.hpp"
#include "gameguy/chunk/ChunkTypes.hpp"

#include <algorithm>
#include <cstddef>
#include <exception>
#include <filesystem>
#include <iostream>
#include <string>

namespace {

std::size_t countNonZero(const std::array<std::uint8_t, gameguy::chunk::kChunkCellCount>& values) {
    return static_cast<std::size_t>(std::count_if(values.begin(), values.end(), [](std::uint8_t value) {
        return value != 0;
    }));
}

void printTerrainSummary(const gameguy::chunk::ChunkTerrain& terrain) {
    const auto [minHeight, maxHeight] = std::minmax_element(terrain.heightM.begin(), terrain.heightM.end());

    std::cout << "height min/max: " << *minHeight << " / " << *maxHeight << '\n';
    std::cout << "walkable cells: " << countNonZero(terrain.walkableMask) << '\n';
    std::cout << "slope cells: " << countNonZero(terrain.slopeMask) << '\n';
    std::cout << "fall edge cells: " << countNonZero(terrain.fallEdgeMask) << '\n';
}

void inspectRuntime(const std::filesystem::path& path) {
    const gameguy::chunk::RuntimeChunk chunk = gameguy::chunk::ChunkBinaryReader::readRuntimeChunk(path);

    std::cout << "chunk: " << path << '\n';
    std::cout << "type: runtime\n";
    std::cout << "bounds x=[" << chunk.spec.xMin << ", " << chunk.spec.xMax << "]"
              << " y=[" << chunk.spec.yMin << ", " << chunk.spec.yMax << "]"
              << " z=[" << chunk.spec.zMin << ", " << chunk.spec.zMax << "]\n";
    std::cout << "grid: " << chunk.spec.width << "x" << chunk.spec.height
              << " cellSizeM=" << chunk.spec.cellSizeM
              << " hexRadiusM=" << chunk.spec.hexRadiusM
              << " verticalStepM=" << chunk.spec.verticalStepM << '\n';
    printTerrainSummary(chunk.terrain);
    std::cout << "objects: " << chunk.blueprintObjects.size() << '\n';
}

void inspectTerrain(const std::filesystem::path& path) {
    const gameguy::chunk::ChunkTerrain terrain = gameguy::chunk::ChunkBinaryReader::readTerrain(path);

    std::cout << "chunk: " << path << '\n';
    std::cout << "type: terrain\n";
    std::cout << "grid: " << gameguy::chunk::kChunkTerrainWidth << "x" << gameguy::chunk::kChunkTerrainHeight << '\n';
    printTerrainSummary(terrain);
}

} // namespace

int main(int argc, char** argv) {
    if (argc != 2) {
        std::cerr << "usage: gameguy_chunk_inspect <chunk_runtime.bin|terrain.bin>\n";
        return 2;
    }

    try {
        const std::filesystem::path path = argv[1];
        try {
            inspectRuntime(path);
        } catch (const std::exception& runtimeError) {
            try {
                inspectTerrain(path);
            } catch (const std::exception& terrainError) {
                throw std::runtime_error(
                    "file is neither a valid runtime chunk nor terrain file\nruntime read: " +
                    std::string{runtimeError.what()} + "\nterrain read: " + terrainError.what());
            }
        }
        return 0;
    } catch (const std::exception& error) {
        std::cerr << "FAIL: " << error.what() << '\n';
        return 1;
    }
}

#include "gameguy/chunk/ChunkBinary.hpp"
#include "gameguy/chunk/ChunkTypes.hpp"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <exception>
#include <filesystem>
#include <iostream>
#include <vector>

namespace {

struct TerrainSummary {
    float minHeightM = 0.0f;
    float maxHeightM = 0.0f;
    double averageHeightM = 0.0;
    std::size_t walkableCells = 0;
    std::size_t slopeCells = 0;
    std::size_t fallEdgeCells = 0;
};

struct TerrainDiff {
    std::size_t changedHeightCells = 0;
    float maxAbsHeightDeltaM = 0.0f;
    std::size_t changedSurfaceCells = 0;
    std::size_t changedWalkableCells = 0;
    std::size_t changedSlopeCells = 0;
    std::size_t changedFallEdgeCells = 0;
};

struct LoadedTerrain {
    std::filesystem::path path;
    gameguy::chunk::ChunkTerrain terrain;
    TerrainSummary summary;
};

std::size_t countNonZero(const std::array<std::uint8_t, gameguy::chunk::kChunkCellCount>& values) {
    return static_cast<std::size_t>(std::count_if(values.begin(), values.end(), [](std::uint8_t value) {
        return value != 0;
    }));
}

TerrainSummary summarizeTerrain(const gameguy::chunk::ChunkTerrain& terrain) {
    const auto [minHeight, maxHeight] = std::minmax_element(terrain.heightM.begin(), terrain.heightM.end());

    double heightSum = 0.0;
    for (float heightM : terrain.heightM) {
        heightSum += static_cast<double>(heightM);
    }

    return TerrainSummary{
        .minHeightM = *minHeight,
        .maxHeightM = *maxHeight,
        .averageHeightM = heightSum / static_cast<double>(gameguy::chunk::kChunkCellCount),
        .walkableCells = countNonZero(terrain.walkableMask),
        .slopeCells = countNonZero(terrain.slopeMask),
        .fallEdgeCells = countNonZero(terrain.fallEdgeMask),
    };
}

TerrainDiff compareTerrain(const gameguy::chunk::ChunkTerrain& baseline,
                           const gameguy::chunk::ChunkTerrain& candidate) {
    TerrainDiff diff;

    for (std::size_t index = 0; index < gameguy::chunk::kChunkCellCount; ++index) {
        const float heightDeltaM = std::fabs(candidate.heightM[index] - baseline.heightM[index]);
        if (heightDeltaM != 0.0f) {
            ++diff.changedHeightCells;
            diff.maxAbsHeightDeltaM = std::max(diff.maxAbsHeightDeltaM, heightDeltaM);
        }

        if (candidate.surfaceId[index] != baseline.surfaceId[index]) {
            ++diff.changedSurfaceCells;
        }
        if (candidate.walkableMask[index] != baseline.walkableMask[index]) {
            ++diff.changedWalkableCells;
        }
        if (candidate.slopeMask[index] != baseline.slopeMask[index]) {
            ++diff.changedSlopeCells;
        }
        if (candidate.fallEdgeMask[index] != baseline.fallEdgeMask[index]) {
            ++diff.changedFallEdgeCells;
        }
    }

    return diff;
}

void printSummary(const LoadedTerrain& loaded, std::size_t index) {
    std::cout << "terrain[" << index << "]\n";
    std::cout << "  path: " << loaded.path << '\n';
    std::cout << "  min_height_m: " << loaded.summary.minHeightM << '\n';
    std::cout << "  max_height_m: " << loaded.summary.maxHeightM << '\n';
    std::cout << "  average_height_m: " << loaded.summary.averageHeightM << '\n';
    std::cout << "  walkable_cells: " << loaded.summary.walkableCells << '\n';
    std::cout << "  slope_cells: " << loaded.summary.slopeCells << '\n';
    std::cout << "  fall_edge_cells: " << loaded.summary.fallEdgeCells << '\n';
}

void printDiff(const TerrainDiff& diff) {
    std::cout << "  compared_to: terrain[0]\n";
    std::cout << "  changed_height_cells: " << diff.changedHeightCells << '\n';
    std::cout << "  max_abs_height_delta_m: " << diff.maxAbsHeightDeltaM << '\n';
    std::cout << "  changed_surface_cells: " << diff.changedSurfaceCells << '\n';
    std::cout << "  changed_walkable_cells: " << diff.changedWalkableCells << '\n';
    std::cout << "  changed_slope_cells: " << diff.changedSlopeCells << '\n';
    std::cout << "  changed_fall_edge_cells: " << diff.changedFallEdgeCells << '\n';
}

LoadedTerrain loadTerrain(const std::filesystem::path& path) {
    gameguy::chunk::ChunkTerrain terrain = gameguy::chunk::ChunkBinaryReader::readTerrain(path);
    return LoadedTerrain{
        .path = path,
        .terrain = terrain,
        .summary = summarizeTerrain(terrain),
    };
}

} // namespace

int main(int argc, char** argv) {
    if (argc < 2) {
        std::cerr << "usage: gameguy_chunk_compare <terrain_a.bin> <terrain_b.bin> [terrain_c.bin ...]\n";
        return 2;
    }

    try {
        std::vector<LoadedTerrain> terrains;
        terrains.reserve(static_cast<std::size_t>(argc - 1));

        for (int i = 1; i < argc; ++i) {
            terrains.push_back(loadTerrain(std::filesystem::path{argv[i]}));
        }

        for (std::size_t index = 0; index < terrains.size(); ++index) {
            printSummary(terrains[index], index);
            if (index != 0) {
                printDiff(compareTerrain(terrains[0].terrain, terrains[index].terrain));
            }
        }

        return 0;
    } catch (const std::exception& error) {
        std::cerr << "FAIL: " << error.what() << '\n';
        return 1;
    }
}

#include "gameguy/chunk/ChunkPreview.hpp"

#include <ostream>

namespace gameguy::chunk {
namespace {

[[nodiscard]] char heightChar(float heightM) {
    if (heightM <= 0.0f) {
        return '.';
    }
    if (heightM <= 0.5f) {
        return ',';
    }
    if (heightM <= 1.0f) {
        return '-';
    }
    if (heightM <= 1.5f) {
        return '+';
    }
    if (heightM <= 2.0f) {
        return '^';
    }

    return 'A';
}

[[nodiscard]] char maskChar(const ChunkTerrain& terrain, std::size_t index) {
    if (terrain.fallEdgeMask[index] != 0U) {
        return '#';
    }
    if (terrain.slopeMask[index] != 0U) {
        return 's';
    }
    if (terrain.walkableMask[index] != 0U) {
        return '.';
    }

    return '?';
}

} // namespace

void writeHeightPreview(std::ostream& out, const ChunkTerrain& terrain) {
    for (std::uint32_t y = 0; y < kChunkTerrainHeight; ++y) {
        for (std::uint32_t x = 0; x < kChunkTerrainWidth; ++x) {
            out << heightChar(terrain.heightM[cellIndex(x, y)]);
        }
        out << '\n';
    }

    out << "legend height: . <=0.0, , <=0.5, - <=1.0, + <=1.5, ^ <=2.0, A >2.0\n";
}

void writeMasksPreview(std::ostream& out, const ChunkTerrain& terrain) {
    for (std::uint32_t y = 0; y < kChunkTerrainHeight; ++y) {
        for (std::uint32_t x = 0; x < kChunkTerrainWidth; ++x) {
            out << maskChar(terrain, cellIndex(x, y));
        }
        out << '\n';
    }

    out << "legend masks: # fall edge, s slope, . walkable, ? blocked/unknown\n";
}

void writePreview(std::ostream& out, const ChunkTerrain& terrain, ChunkPreviewMode mode) {
    switch (mode) {
    case ChunkPreviewMode::Height:
        writeHeightPreview(out, terrain);
        break;
    case ChunkPreviewMode::Masks:
        writeMasksPreview(out, terrain);
        break;
    }
}

} // namespace gameguy::chunk

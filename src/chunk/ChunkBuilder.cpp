#include "gameguy/chunk/ChunkBuilder.hpp"

#include "gameguy/chunk/ChunkGeometry.hpp"

#include <algorithm>
#include <array>
#include <cassert>
#include <cmath>

namespace gameguy::chunk {
namespace {

[[nodiscard]] float cellCenterX(const ChunkSpec& spec, std::uint32_t x) {
    return spec.xMin + ((static_cast<float>(x) + 0.5f) * spec.cellSizeM);
}

[[nodiscard]] float cellCenterY(const ChunkSpec& spec, std::uint32_t y) {
    return spec.yMin + ((static_cast<float>(y) + 0.5f) * spec.cellSizeM);
}

[[nodiscard]] bool insideDisc(const ChunkSpec& spec, std::uint32_t x, std::uint32_t y,
                              const Vec2& centerM, float radiusM) {
    const float dx = cellCenterX(spec, x) - centerM.x;
    const float dy = cellCenterY(spec, y) - centerM.y;
    return (dx * dx) + (dy * dy) <= radiusM * radiusM;
}

[[nodiscard]] bool insideRect(const ChunkSpec& spec, std::uint32_t x, std::uint32_t y, const FlattenRectOp& op) {
    const float halfX = op.sizeM.x * 0.5f;
    const float halfY = op.sizeM.y * 0.5f;
    const float cx = cellCenterX(spec, x);
    const float cy = cellCenterY(spec, y);
    return cx >= op.centerM.x - halfX &&
        cx <= op.centerM.x + halfX &&
        cy >= op.centerM.y - halfY &&
        cy <= op.centerM.y + halfY;
}

[[nodiscard]] std::uint8_t maskValue(bool value) {
    return value ? std::uint8_t{1} : std::uint8_t{0};
}

[[nodiscard]] bool finite(float value) {
    return std::isfinite(value);
}

[[nodiscard]] bool finiteVec2(const Vec2& value) {
    return finite(value.x) && finite(value.y);
}

[[nodiscard]] bool heightWithinSpec(const ChunkSpec& spec, float heightM) {
    return finite(heightM) && heightM >= spec.zMin && heightM <= spec.zMax;
}

} // namespace

ChunkTerrain ChunkBuilder::makeBlankTerrain(const ChunkSpec& spec) {
    ChunkTerrain terrain;
    terrain.surfaceId.fill(static_cast<std::uint8_t>(SurfaceType::Ground));
    fillHeight(spec, terrain, spec.zMin);
    return terrain;
}

void ChunkBuilder::fillHeightRaw(const ChunkSpec& spec, ChunkTerrain& terrain, float heightM) {
    assert(heightWithinSpec(spec, heightM));
    terrain.heightM.fill(heightM);
}

void ChunkBuilder::setHeightDiscRaw(const ChunkSpec& spec, ChunkTerrain& terrain, const SetHeightDiscOp& op) {
    assert(finiteVec2(op.centerM));
    assert(finite(op.radiusM) && op.radiusM > 0.0f);
    assert(heightWithinSpec(spec, op.heightM));

    for (std::uint32_t y = 0; y < kChunkTerrainHeight; ++y) {
        for (std::uint32_t x = 0; x < kChunkTerrainWidth; ++x) {
            if (insideDisc(spec, x, y, op.centerM, op.radiusM)) {
                terrain.heightM[geometry::cellIndexFor(x, y)] = op.heightM;
            }
        }
    }
}

void ChunkBuilder::flattenRectRaw(const ChunkSpec& spec, ChunkTerrain& terrain, const FlattenRectOp& op) {
    assert(finiteVec2(op.centerM));
    assert(finiteVec2(op.sizeM) && op.sizeM.x > 0.0f && op.sizeM.y > 0.0f);
    assert(heightWithinSpec(spec, op.heightM));

    for (std::uint32_t y = 0; y < kChunkTerrainHeight; ++y) {
        for (std::uint32_t x = 0; x < kChunkTerrainWidth; ++x) {
            if (insideRect(spec, x, y, op)) {
                terrain.heightM[geometry::cellIndexFor(x, y)] = op.heightM;
            }
        }
    }
}

void ChunkBuilder::cutHeightDiscRaw(const ChunkSpec& spec, ChunkTerrain& terrain, const CutHeightDiscOp& op) {
    assert(finiteVec2(op.centerM));
    assert(finite(op.radiusM) && op.radiusM > 0.0f);
    assert(finite(op.depthM) && op.depthM > 0.0f);

    for (std::uint32_t y = 0; y < kChunkTerrainHeight; ++y) {
        for (std::uint32_t x = 0; x < kChunkTerrainWidth; ++x) {
            if (insideDisc(spec, x, y, op.centerM, op.radiusM)) {
                float& heightM = terrain.heightM[geometry::cellIndexFor(x, y)];
                heightM = std::max(spec.zMin, heightM - op.depthM);
            }
        }
    }
}

void ChunkBuilder::fillHeight(const ChunkSpec& spec, ChunkTerrain& terrain, float heightM) {
    fillHeightRaw(spec, terrain, heightM);
    deriveMasks(spec, terrain);
}

void ChunkBuilder::setHeightDisc(const ChunkSpec& spec, ChunkTerrain& terrain, const SetHeightDiscOp& op) {
    setHeightDiscRaw(spec, terrain, op);
    deriveMasks(spec, terrain);
}

void ChunkBuilder::flattenRect(const ChunkSpec& spec, ChunkTerrain& terrain, const FlattenRectOp& op) {
    flattenRectRaw(spec, terrain, op);
    deriveMasks(spec, terrain);
}

void ChunkBuilder::cutHeightDisc(const ChunkSpec& spec, ChunkTerrain& terrain, const CutHeightDiscOp& op) {
    cutHeightDiscRaw(spec, terrain, op);
    deriveMasks(spec, terrain);
}

void ChunkBuilder::deriveMasks(const ChunkSpec& spec, ChunkTerrain& terrain) {
    std::array<std::uint8_t, kChunkCellCount> walkable{};
    std::array<std::uint8_t, kChunkCellCount> slope{};
    std::array<std::uint8_t, kChunkCellCount> fallEdge{};

    for (std::uint32_t y = 0; y < kChunkTerrainHeight; ++y) {
        for (std::uint32_t x = 0; x < kChunkTerrainWidth; ++x) {
            const std::size_t index = geometry::cellIndexFor(x, y);
            const float maxDelta = geometry::maxNeighborHeightDelta(terrain, x, y);
            walkable[index] = maskValue(maxDelta <= spec.walkableDeltaMaxM);
            slope[index] = maskValue(maxDelta > spec.walkableDeltaMaxM && maxDelta <= spec.slopeDeltaMaxM);
            fallEdge[index] = maskValue(maxDelta >= spec.fallThresholdM);
        }
    }

    terrain.walkableMask = walkable;
    terrain.slopeMask = slope;
    terrain.fallEdgeMask = fallEdge;
}

} // namespace gameguy::chunk

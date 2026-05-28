#pragma once

#include "gameguy/chunk/ChunkTypes.hpp"

#include <array>
#include <cstddef>
#include <cstdint>

namespace gameguy::chunk::geometry {

struct CellCoord {
    std::int32_t x = 0;
    std::int32_t y = 0;

    friend constexpr bool operator==(const CellCoord&, const CellCoord&) = default;
};

struct CellNeighbor {
    CellCoord coord{};
    bool valid = false;

    friend constexpr bool operator==(const CellNeighbor&, const CellNeighbor&) = default;
};

struct FootprintAabb {
    float xMin = 0.0f;
    float xMax = 0.0f;
    float yMin = 0.0f;
    float yMax = 0.0f;
    float zMin = 0.0f;
    float zMax = 0.0f;
};

[[nodiscard]] bool cellInBounds(std::int32_t x, std::int32_t y);
[[nodiscard]] std::size_t cellIndexFor(std::uint32_t x, std::uint32_t y);
[[nodiscard]] std::array<CellNeighbor, 6> oddRNeighborCells(std::uint32_t x, std::uint32_t y);
[[nodiscard]] float maxNeighborHeightDelta(const ChunkTerrain& terrain, std::uint32_t x, std::uint32_t y);

[[nodiscard]] float normalizeRotationDeg(float rotationDeg);
[[nodiscard]] bool worldPositionInsideChunkBounds(const ChunkSpec& spec, const Vec3& position);
[[nodiscard]] FootprintAabb conservativeFootprintAabb(const Vec3& position, const Vec3& sizeM, float rotationDeg);
[[nodiscard]] FootprintAabb conservativeFootprintAabb(const BlueprintObject& object);
[[nodiscard]] bool footprintAabbInsideChunkBounds(const ChunkSpec& spec, const FootprintAabb& footprint);
[[nodiscard]] bool conservativeFootprintInsideChunkBounds(const ChunkSpec& spec, const BlueprintObject& object);

} // namespace gameguy::chunk::geometry

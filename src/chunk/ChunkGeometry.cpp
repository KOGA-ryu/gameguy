#include "gameguy/chunk/ChunkGeometry.hpp"

#include <algorithm>
#include <array>
#include <cmath>
#include <numbers>
#include <stdexcept>

namespace gameguy::chunk::geometry {
namespace {

constexpr std::array<CellCoord, 6> kEvenRowOffsets{{
    {-1, 0},
    {1, 0},
    {0, -1},
    {-1, -1},
    {0, 1},
    {-1, 1},
}};

constexpr std::array<CellCoord, 6> kOddRowOffsets{{
    {-1, 0},
    {1, 0},
    {1, -1},
    {0, -1},
    {1, 1},
    {0, 1},
}};

[[nodiscard]] const std::array<CellCoord, 6>& oddROffsetsForRow(std::uint32_t y) {
    return (y % 2U) == 0U ? kEvenRowOffsets : kOddRowOffsets;
}

} // namespace

bool cellInBounds(std::int32_t x, std::int32_t y) {
    return x >= 0 && y >= 0 &&
        x < static_cast<std::int32_t>(kChunkTerrainWidth) &&
        y < static_cast<std::int32_t>(kChunkTerrainHeight);
}

std::size_t cellIndexFor(std::uint32_t x, std::uint32_t y) {
    if (x >= kChunkTerrainWidth || y >= kChunkTerrainHeight) {
        throw std::out_of_range{"chunk cell is outside fixed 32x32 terrain bounds"};
    }

    return cellIndex(x, y);
}

std::array<CellNeighbor, 6> oddRNeighborCells(std::uint32_t x, std::uint32_t y) {
    if (x >= kChunkTerrainWidth || y >= kChunkTerrainHeight) {
        throw std::out_of_range{"cannot get odd-r neighbors for out-of-bounds cell"};
    }

    std::array<CellNeighbor, 6> neighbors{};
    const std::array<CellCoord, 6>& offsets = oddROffsetsForRow(y);
    for (std::size_t i = 0; i < offsets.size(); ++i) {
        const CellCoord coord{
            static_cast<std::int32_t>(x) + offsets[i].x,
            static_cast<std::int32_t>(y) + offsets[i].y,
        };
        neighbors[i] = CellNeighbor{coord, cellInBounds(coord.x, coord.y)};
    }

    return neighbors;
}

float maxNeighborHeightDelta(const ChunkTerrain& terrain, std::uint32_t x, std::uint32_t y) {
    const float height = terrain.heightM[cellIndexFor(x, y)];
    float maxDelta = 0.0f;

    for (const CellNeighbor& neighbor : oddRNeighborCells(x, y)) {
        if (!neighbor.valid) {
            continue;
        }

        const float neighborHeight = terrain.heightM[cellIndexFor(
            static_cast<std::uint32_t>(neighbor.coord.x),
            static_cast<std::uint32_t>(neighbor.coord.y))];
        maxDelta = std::max(maxDelta, std::fabs(height - neighborHeight));
    }

    return maxDelta;
}

float normalizeRotationDeg(float rotationDeg) {
    if (!std::isfinite(rotationDeg)) {
        return rotationDeg;
    }

    float normalized = std::fmod(rotationDeg, 360.0f);
    if (normalized < 0.0f) {
        normalized += 360.0f;
    }

    return normalized;
}

bool worldPositionInsideChunkBounds(const ChunkSpec& spec, const Vec3& position) {
    return position.x >= spec.xMin && position.x <= spec.xMax &&
        position.y >= spec.yMin && position.y <= spec.yMax &&
        position.z >= spec.zMin && position.z <= spec.zMax;
}

FootprintAabb conservativeFootprintAabb(const Vec3& position, const Vec3& sizeM, float rotationDeg) {
    constexpr float kPi = std::numbers::pi_v<float>;
    const float rotationRad = normalizeRotationDeg(rotationDeg) * kPi / 180.0f;
    const float absCos = std::fabs(std::cos(rotationRad));
    const float absSin = std::fabs(std::sin(rotationRad));
    const float halfX = sizeM.x * 0.5f;
    const float halfY = sizeM.y * 0.5f;
    const float halfZ = sizeM.z * 0.5f;
    const float rotatedHalfX = (absCos * halfX) + (absSin * halfY);
    const float rotatedHalfY = (absSin * halfX) + (absCos * halfY);

    return FootprintAabb{
        .xMin = position.x - rotatedHalfX,
        .xMax = position.x + rotatedHalfX,
        .yMin = position.y - rotatedHalfY,
        .yMax = position.y + rotatedHalfY,
        .zMin = position.z - halfZ,
        .zMax = position.z + halfZ,
    };
}

FootprintAabb conservativeFootprintAabb(const BlueprintObject& object) {
    return conservativeFootprintAabb(object.positionM, object.sizeM, object.rotationDeg);
}

bool footprintAabbInsideChunkBounds(const ChunkSpec& spec, const FootprintAabb& footprint) {
    return footprint.xMin >= spec.xMin &&
        footprint.xMax <= spec.xMax &&
        footprint.yMin >= spec.yMin &&
        footprint.yMax <= spec.yMax &&
        footprint.zMin >= spec.zMin &&
        footprint.zMax <= spec.zMax;
}

bool conservativeFootprintInsideChunkBounds(const ChunkSpec& spec, const BlueprintObject& object) {
    return footprintAabbInsideChunkBounds(spec, conservativeFootprintAabb(object));
}

} // namespace gameguy::chunk::geometry

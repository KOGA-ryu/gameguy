#pragma once

#include "gameguy/chunk/ChunkTypes.hpp"
#include "gameguy/chunk/ChunkValidator.hpp"

#include <array>
#include <cstdint>
#include <stdexcept>
#include <string>
#include <string_view>
#include <vector>

namespace gameguy::chunk::test {

inline constexpr std::uint32_t kCenterX = 16;
inline constexpr std::uint32_t kCenterY = 16;

inline void require(bool condition, const std::string& message) {
    if (!condition) {
        throw std::runtime_error(message);
    }
}

inline void requireInvalid(const ValidationReport& report, std::string_view expectedText) {
    require(!report.ok(), "validation unexpectedly passed");
    const std::string text = report.toText();
    require(text.find(expectedText) != std::string::npos, "validation text did not contain expected issue");
}

template <typename Fn>
void expectThrows(Fn&& fn, const std::string& message) {
    try {
        fn();
    } catch (const std::exception&) {
        return;
    }

    throw std::runtime_error("expected exception: " + message);
}

inline ChunkTerrain makeFlatTerrain() {
    ChunkTerrain terrain;
    terrain.heightM.fill(0.0f);
    terrain.surfaceId.fill(static_cast<std::uint8_t>(SurfaceType::Ground));
    terrain.walkableMask.fill(1U);
    terrain.slopeMask.fill(0U);
    terrain.fallEdgeMask.fill(0U);
    return terrain;
}

inline std::vector<BlueprintObject> makeObjects() {
    return {
        BlueprintObject{
            .id = 1,
            .type = BlueprintObjectType::Wall,
            .positionM = Vec3{-4.0f, 0.0f, 1.0f},
            .sizeM = Vec3{4.0f, 0.5f, 2.0f},
            .rotationDeg = 90.0f,
            .assetId = 1001,
            .anchorId = kNoAnchorId,
        },
        BlueprintObject{
            .id = 2,
            .type = BlueprintObjectType::Walkway,
            .positionM = Vec3{2.0f, 2.0f, 0.5f},
            .sizeM = Vec3{3.0f, 1.0f, 0.25f},
            .rotationDeg = 0.0f,
            .assetId = 1002,
            .anchorId = 1,
        },
    };
}

inline std::array<std::size_t, 7> centerAndNeighbors() {
    return {
        cellIndex(kCenterX, kCenterY),
        cellIndex(kCenterX - 1, kCenterY),
        cellIndex(kCenterX + 1, kCenterY),
        cellIndex(kCenterX, kCenterY - 1),
        cellIndex(kCenterX - 1, kCenterY - 1),
        cellIndex(kCenterX, kCenterY + 1),
        cellIndex(kCenterX - 1, kCenterY + 1),
    };
}

inline ChunkTerrain makeDeltaTerrain(const ChunkSpec& spec, float deltaM) {
    ChunkTerrain terrain = makeFlatTerrain();
    terrain.heightM[cellIndex(kCenterX, kCenterY)] = deltaM;

    const std::uint8_t walkable = deltaM <= spec.walkableDeltaMaxM ? 1U : 0U;
    const std::uint8_t slope = deltaM > spec.walkableDeltaMaxM && deltaM <= spec.slopeDeltaMaxM ? 1U : 0U;
    const std::uint8_t fall = deltaM >= spec.fallThresholdM ? 1U : 0U;

    for (std::size_t index : centerAndNeighbors()) {
        terrain.walkableMask[index] = walkable;
        terrain.slopeMask[index] = slope;
        terrain.fallEdgeMask[index] = fall;
    }

    return terrain;
}

} // namespace gameguy::chunk::test

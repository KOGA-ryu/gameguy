#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <vector>

namespace gameguy::chunk {

inline constexpr std::uint32_t kChunkTerrainWidth = 32;
inline constexpr std::uint32_t kChunkTerrainHeight = 32;
inline constexpr std::size_t kChunkCellCount =
    static_cast<std::size_t>(kChunkTerrainWidth) * static_cast<std::size_t>(kChunkTerrainHeight);
inline constexpr std::uint32_t kMaxBlueprintObjectsPerChunk = 4096;

static_assert(kChunkCellCount == 1024);

struct ChunkSpec {
    float xMin = -16.0f;
    float xMax = 16.0f;
    float yMin = -16.0f;
    float yMax = 16.0f;
    float zMin = 0.0f;
    float zMax = 8.0f;

    float cellSizeM = 1.0f;
    float hexRadiusM = 1.0f;
    float verticalStepM = 0.5f;

    std::uint32_t width = kChunkTerrainWidth;
    std::uint32_t height = kChunkTerrainHeight;

    float walkableDeltaMaxM = 0.5f;
    float slopeDeltaMaxM = 1.0f;
    float fallThresholdM = 1.0f;

    friend constexpr bool operator==(const ChunkSpec&, const ChunkSpec&) = default;
};

struct ChunkTerrain {
    std::array<float, kChunkCellCount> heightM{};
    std::array<std::uint8_t, kChunkCellCount> surfaceId{};
    std::array<std::uint8_t, kChunkCellCount> walkableMask{};
    std::array<std::uint8_t, kChunkCellCount> slopeMask{};
    std::array<std::uint8_t, kChunkCellCount> fallEdgeMask{};

    friend constexpr bool operator==(const ChunkTerrain&, const ChunkTerrain&) = default;
};

enum class SurfaceType : std::uint8_t {
    Unset = 0,
    Ground = 1,
    Stone = 2,
    Dirt = 3,
    Grass = 4,
    Sand = 5,
    Wood = 6,
    Metal = 7,
    Water = 8
};

inline constexpr std::uint8_t kSurfaceTypeMax = static_cast<std::uint8_t>(SurfaceType::Water);

enum class BlueprintObjectType : std::uint16_t {
    Wall = 0,
    Floor = 1,
    Door = 2,
    Window = 3,
    Walkway = 4,
    Tree = 5,
    Boulder = 6
};

inline constexpr std::uint16_t kBlueprintObjectTypeMax =
    static_cast<std::uint16_t>(BlueprintObjectType::Boulder);
inline constexpr std::uint32_t kNoAnchorId = 0;

struct Vec3 {
    float x = 0.0f;
    float y = 0.0f;
    float z = 0.0f;

    friend constexpr bool operator==(const Vec3&, const Vec3&) = default;
};

struct BlueprintObject {
    std::uint32_t id = 0;
    BlueprintObjectType type = BlueprintObjectType::Wall;
    Vec3 positionM{};
    Vec3 sizeM{1.0f, 1.0f, 1.0f};
    float rotationDeg = 0.0f;
    std::uint32_t assetId = 0;
    std::uint32_t anchorId = 0;

    friend constexpr bool operator==(const BlueprintObject&, const BlueprintObject&) = default;
};

struct RuntimeChunk {
    ChunkSpec spec{};
    ChunkTerrain terrain{};
    std::vector<BlueprintObject> blueprintObjects{};

    friend bool operator==(const RuntimeChunk&, const RuntimeChunk&) = default;
};

inline constexpr std::size_t cellIndex(std::uint32_t x, std::uint32_t y) {
    return static_cast<std::size_t>(y) * kChunkTerrainWidth + static_cast<std::size_t>(x);
}

} // namespace gameguy::chunk

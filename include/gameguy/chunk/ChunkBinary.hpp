#pragma once

#include "gameguy/chunk/ChunkTypes.hpp"

#include <filesystem>
#include <span>
#include <stdexcept>
#include <vector>

namespace gameguy::chunk {

class ChunkBinaryError : public std::runtime_error {
public:
    using std::runtime_error::runtime_error;
};

class ChunkBinaryWriter {
public:
    static constexpr std::uint32_t kFormatVersion = 1;

    static void writeTerrain(const std::filesystem::path& path, const ChunkTerrain& terrain);
    static void writeBlueprint(const std::filesystem::path& path, std::span<const BlueprintObject> objects);
    static void writeRuntimeChunk(
        const std::filesystem::path& path,
        const ChunkSpec& spec,
        const ChunkTerrain& terrain,
        std::span<const BlueprintObject> objects);
    static void writeValidatedRuntimeChunk(
        const std::filesystem::path& path,
        const ChunkSpec& spec,
        const ChunkTerrain& terrain,
        std::span<const BlueprintObject> objects);
};

class ChunkBinaryReader {
public:
    static ChunkTerrain readTerrain(const std::filesystem::path& path);
    static std::vector<BlueprintObject> readBlueprint(const std::filesystem::path& path);
    static RuntimeChunk readRuntimeChunk(const std::filesystem::path& path);
};

} // namespace gameguy::chunk

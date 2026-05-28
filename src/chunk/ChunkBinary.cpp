#include "gameguy/chunk/ChunkBinary.hpp"
#include "gameguy/chunk/ChunkValidator.hpp"

#include <array>
#include <bit>
#include <fstream>
#include <string>
#include <vector>

namespace gameguy::chunk {
namespace {

using Magic = std::array<char, 8>;

constexpr Magic kTerrainMagic{'G', 'G', 'T', 'E', 'R', 'R', 'N', '1'};
constexpr Magic kBlueprintMagic{'G', 'G', 'B', 'L', 'U', 'E', 'P', '1'};
constexpr Magic kRuntimeMagic{'G', 'G', 'R', 'U', 'N', 'C', 'H', '1'};

[[nodiscard]] std::string pathString(const std::filesystem::path& path) {
    return path.string();
}

void requireOpen(const std::ios& stream, const std::filesystem::path& path) {
    if (!stream) {
        throw ChunkBinaryError("failed to open binary chunk file: " + pathString(path));
    }
}

void requireStream(const std::ios& stream, const std::filesystem::path& path) {
    if (!stream) {
        throw ChunkBinaryError("binary chunk I/O failed: " + pathString(path));
    }
}

void writeU8(std::ostream& out, std::uint8_t value, const std::filesystem::path& path) {
    out.put(static_cast<char>(value));
    requireStream(out, path);
}

void writeU16LE(std::ostream& out, std::uint16_t value, const std::filesystem::path& path) {
    writeU8(out, static_cast<std::uint8_t>(value & 0xFFU), path);
    writeU8(out, static_cast<std::uint8_t>((value >> 8U) & 0xFFU), path);
}

void writeU32LE(std::ostream& out, std::uint32_t value, const std::filesystem::path& path) {
    writeU8(out, static_cast<std::uint8_t>(value & 0xFFU), path);
    writeU8(out, static_cast<std::uint8_t>((value >> 8U) & 0xFFU), path);
    writeU8(out, static_cast<std::uint8_t>((value >> 16U) & 0xFFU), path);
    writeU8(out, static_cast<std::uint8_t>((value >> 24U) & 0xFFU), path);
}

void writeF32LE(std::ostream& out, float value, const std::filesystem::path& path) {
    writeU32LE(out, std::bit_cast<std::uint32_t>(value), path);
}

std::uint8_t readU8(std::istream& in, const std::filesystem::path& path) {
    const int value = in.get();
    if (value == std::char_traits<char>::eof()) {
        throw ChunkBinaryError("unexpected end of binary chunk file: " + pathString(path));
    }
    return static_cast<std::uint8_t>(value);
}

std::uint16_t readU16LE(std::istream& in, const std::filesystem::path& path) {
    const std::uint16_t b0 = readU8(in, path);
    const std::uint16_t b1 = readU8(in, path);
    return static_cast<std::uint16_t>(b0 | static_cast<std::uint16_t>(b1 << 8U));
}

std::uint32_t readU32LE(std::istream& in, const std::filesystem::path& path) {
    const std::uint32_t b0 = readU8(in, path);
    const std::uint32_t b1 = readU8(in, path);
    const std::uint32_t b2 = readU8(in, path);
    const std::uint32_t b3 = readU8(in, path);
    return b0 | (b1 << 8U) | (b2 << 16U) | (b3 << 24U);
}

float readF32LE(std::istream& in, const std::filesystem::path& path) {
    return std::bit_cast<float>(readU32LE(in, path));
}

void writeMagic(std::ostream& out, const Magic& magic, const std::filesystem::path& path) {
    out.write(magic.data(), static_cast<std::streamsize>(magic.size()));
    requireStream(out, path);
}

void readMagic(std::istream& in, const Magic& expected, const std::filesystem::path& path) {
    Magic actual{};
    in.read(actual.data(), static_cast<std::streamsize>(actual.size()));
    requireStream(in, path);
    if (actual != expected) {
        throw ChunkBinaryError("unexpected binary chunk magic: " + pathString(path));
    }
}

void writeHeader(std::ostream& out, const Magic& magic, const std::filesystem::path& path) {
    writeMagic(out, magic, path);
    writeU32LE(out, ChunkBinaryWriter::kFormatVersion, path);
}

void readHeader(std::istream& in, const Magic& magic, const std::filesystem::path& path) {
    readMagic(in, magic, path);
    const std::uint32_t version = readU32LE(in, path);
    if (version != ChunkBinaryWriter::kFormatVersion) {
        throw ChunkBinaryError("unsupported binary chunk version: " + pathString(path));
    }
}

void writeVec3(std::ostream& out, const Vec3& value, const std::filesystem::path& path) {
    writeF32LE(out, value.x, path);
    writeF32LE(out, value.y, path);
    writeF32LE(out, value.z, path);
}

Vec3 readVec3(std::istream& in, const std::filesystem::path& path) {
    return Vec3{
        readF32LE(in, path),
        readF32LE(in, path),
        readF32LE(in, path),
    };
}

void writeSpec(std::ostream& out, const ChunkSpec& spec, const std::filesystem::path& path) {
    writeF32LE(out, spec.xMin, path);
    writeF32LE(out, spec.xMax, path);
    writeF32LE(out, spec.yMin, path);
    writeF32LE(out, spec.yMax, path);
    writeF32LE(out, spec.zMin, path);
    writeF32LE(out, spec.zMax, path);
    writeF32LE(out, spec.cellSizeM, path);
    writeF32LE(out, spec.hexRadiusM, path);
    writeF32LE(out, spec.verticalStepM, path);
    writeU32LE(out, spec.width, path);
    writeU32LE(out, spec.height, path);
    writeF32LE(out, spec.walkableDeltaMaxM, path);
    writeF32LE(out, spec.slopeDeltaMaxM, path);
    writeF32LE(out, spec.fallThresholdM, path);
}

ChunkSpec readSpec(std::istream& in, const std::filesystem::path& path) {
    ChunkSpec spec;
    spec.xMin = readF32LE(in, path);
    spec.xMax = readF32LE(in, path);
    spec.yMin = readF32LE(in, path);
    spec.yMax = readF32LE(in, path);
    spec.zMin = readF32LE(in, path);
    spec.zMax = readF32LE(in, path);
    spec.cellSizeM = readF32LE(in, path);
    spec.hexRadiusM = readF32LE(in, path);
    spec.verticalStepM = readF32LE(in, path);
    spec.width = readU32LE(in, path);
    spec.height = readU32LE(in, path);
    spec.walkableDeltaMaxM = readF32LE(in, path);
    spec.slopeDeltaMaxM = readF32LE(in, path);
    spec.fallThresholdM = readF32LE(in, path);
    return spec;
}

void writeTerrainPayload(std::ostream& out, const ChunkTerrain& terrain, const std::filesystem::path& path) {
    for (float height : terrain.heightM) {
        writeF32LE(out, height, path);
    }
    for (std::uint8_t surfaceId : terrain.surfaceId) {
        writeU8(out, surfaceId, path);
    }
    for (std::uint8_t walkable : terrain.walkableMask) {
        writeU8(out, walkable, path);
    }
    for (std::uint8_t slope : terrain.slopeMask) {
        writeU8(out, slope, path);
    }
    for (std::uint8_t fallEdge : terrain.fallEdgeMask) {
        writeU8(out, fallEdge, path);
    }
}

ChunkTerrain readTerrainPayload(std::istream& in, const std::filesystem::path& path) {
    ChunkTerrain terrain;
    for (float& height : terrain.heightM) {
        height = readF32LE(in, path);
    }
    for (std::uint8_t& surfaceId : terrain.surfaceId) {
        surfaceId = readU8(in, path);
    }
    for (std::uint8_t& walkable : terrain.walkableMask) {
        walkable = readU8(in, path);
    }
    for (std::uint8_t& slope : terrain.slopeMask) {
        slope = readU8(in, path);
    }
    for (std::uint8_t& fallEdge : terrain.fallEdgeMask) {
        fallEdge = readU8(in, path);
    }
    return terrain;
}

void writeObject(std::ostream& out, const BlueprintObject& object, const std::filesystem::path& path) {
    writeU32LE(out, object.id, path);
    writeU16LE(out, static_cast<std::uint16_t>(object.type), path);
    writeVec3(out, object.positionM, path);
    writeVec3(out, object.sizeM, path);
    writeF32LE(out, object.rotationDeg, path);
    writeU32LE(out, object.assetId, path);
    writeU32LE(out, object.anchorId, path);
}

BlueprintObject readObject(std::istream& in, const std::filesystem::path& path) {
    BlueprintObject object;
    object.id = readU32LE(in, path);
    object.type = static_cast<BlueprintObjectType>(readU16LE(in, path));
    object.positionM = readVec3(in, path);
    object.sizeM = readVec3(in, path);
    object.rotationDeg = readF32LE(in, path);
    object.assetId = readU32LE(in, path);
    object.anchorId = readU32LE(in, path);
    return object;
}

void writeObjectVector(std::ostream& out, std::span<const BlueprintObject> objects,
                       const std::filesystem::path& path) {
    if (objects.size() > kMaxBlueprintObjectsPerChunk) {
        throw ChunkBinaryError("too many blueprint objects for binary chunk file: " + pathString(path));
    }

    writeU32LE(out, static_cast<std::uint32_t>(objects.size()), path);
    for (const BlueprintObject& object : objects) {
        writeObject(out, object, path);
    }
}

std::vector<BlueprintObject> readObjectVector(std::istream& in, const std::filesystem::path& path) {
    const std::uint32_t objectCount = readU32LE(in, path);
    if (objectCount > kMaxBlueprintObjectsPerChunk) {
        throw ChunkBinaryError("blueprint object count exceeds per-chunk cap: " + pathString(path));
    }

    std::vector<BlueprintObject> objects;
    objects.reserve(objectCount);
    for (std::uint32_t i = 0; i < objectCount; ++i) {
        objects.push_back(readObject(in, path));
    }
    return objects;
}

void ensureNoTrailingBytes(std::istream& in, const std::filesystem::path& path) {
    const int value = in.get();
    if (value != std::char_traits<char>::eof()) {
        throw ChunkBinaryError("unexpected trailing bytes in binary chunk file: " + pathString(path));
    }
}

void requireFixedTerrainSpec(const ChunkSpec& spec, const std::filesystem::path& path) {
    if (spec.width != kChunkTerrainWidth || spec.height != kChunkTerrainHeight) {
        throw ChunkBinaryError("runtime chunk spec dimensions do not match fixed ChunkTerrain arrays: " +
                               pathString(path));
    }
}

void requireValidRuntimeChunk(
    const ChunkSpec& spec,
    const ChunkTerrain& terrain,
    std::span<const BlueprintObject> objects,
    const std::filesystem::path& path) {
    const ValidationReport report = ChunkValidator::validateChunk(
        spec,
        terrain,
        std::vector<BlueprintObject>{objects.begin(), objects.end()});
    if (!report.ok()) {
        throw ChunkBinaryError("invalid runtime chunk for binary export: " + pathString(path) + "\n" + report.toText());
    }
}

} // namespace

void ChunkBinaryWriter::writeTerrain(const std::filesystem::path& path, const ChunkTerrain& terrain) {
    std::ofstream out(path, std::ios::binary);
    requireOpen(out, path);

    writeHeader(out, kTerrainMagic, path);
    writeU32LE(out, kChunkTerrainWidth, path);
    writeU32LE(out, kChunkTerrainHeight, path);
    writeTerrainPayload(out, terrain, path);
}

void ChunkBinaryWriter::writeBlueprint(const std::filesystem::path& path, std::span<const BlueprintObject> objects) {
    std::ofstream out(path, std::ios::binary);
    requireOpen(out, path);

    writeHeader(out, kBlueprintMagic, path);
    writeObjectVector(out, objects, path);
}

void ChunkBinaryWriter::writeRuntimeChunk(
    const std::filesystem::path& path,
    const ChunkSpec& spec,
    const ChunkTerrain& terrain,
    std::span<const BlueprintObject> objects) {
    requireFixedTerrainSpec(spec, path);

    std::ofstream out(path, std::ios::binary);
    requireOpen(out, path);

    writeHeader(out, kRuntimeMagic, path);
    writeSpec(out, spec, path);
    writeTerrainPayload(out, terrain, path);
    writeObjectVector(out, objects, path);
}

void ChunkBinaryWriter::writeValidatedRuntimeChunk(
    const std::filesystem::path& path,
    const ChunkSpec& spec,
    const ChunkTerrain& terrain,
    std::span<const BlueprintObject> objects) {
    requireValidRuntimeChunk(spec, terrain, objects, path);
    writeRuntimeChunk(path, spec, terrain, objects);
}

ChunkTerrain ChunkBinaryReader::readTerrain(const std::filesystem::path& path) {
    std::ifstream in(path, std::ios::binary);
    requireOpen(in, path);

    readHeader(in, kTerrainMagic, path);
    const std::uint32_t width = readU32LE(in, path);
    const std::uint32_t height = readU32LE(in, path);
    if (width != kChunkTerrainWidth || height != kChunkTerrainHeight) {
        throw ChunkBinaryError("terrain dimensions do not match fixed ChunkTerrain arrays: " + pathString(path));
    }

    ChunkTerrain terrain = readTerrainPayload(in, path);
    ensureNoTrailingBytes(in, path);
    return terrain;
}

std::vector<BlueprintObject> ChunkBinaryReader::readBlueprint(const std::filesystem::path& path) {
    std::ifstream in(path, std::ios::binary);
    requireOpen(in, path);

    readHeader(in, kBlueprintMagic, path);
    std::vector<BlueprintObject> objects = readObjectVector(in, path);
    ensureNoTrailingBytes(in, path);
    return objects;
}

RuntimeChunk ChunkBinaryReader::readRuntimeChunk(const std::filesystem::path& path) {
    std::ifstream in(path, std::ios::binary);
    requireOpen(in, path);

    readHeader(in, kRuntimeMagic, path);
    RuntimeChunk chunk;
    chunk.spec = readSpec(in, path);
    requireFixedTerrainSpec(chunk.spec, path);
    chunk.terrain = readTerrainPayload(in, path);
    chunk.blueprintObjects = readObjectVector(in, path);
    ensureNoTrailingBytes(in, path);
    return chunk;
}

} // namespace gameguy::chunk

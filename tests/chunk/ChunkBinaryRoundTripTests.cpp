#include "ChunkTestFixtures.hpp"

#include "gameguy/chunk/ChunkBinary.hpp"

#include <cstdint>
#include <exception>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <string_view>
#include <vector>

namespace {

using namespace gameguy::chunk;
using namespace gameguy::chunk::test;

void writeU8(std::ofstream& out, std::uint8_t value) {
    out.put(static_cast<char>(value));
}

void writeU32LE(std::ofstream& out, std::uint32_t value) {
    writeU8(out, static_cast<std::uint8_t>(value & 0xFFU));
    writeU8(out, static_cast<std::uint8_t>((value >> 8U) & 0xFFU));
    writeU8(out, static_cast<std::uint8_t>((value >> 16U) & 0xFFU));
    writeU8(out, static_cast<std::uint8_t>((value >> 24U) & 0xFFU));
}

void writeMagic(std::ofstream& out, std::string_view magic) {
    require(magic.size() == 8, "test magic must be 8 bytes");
    out.write(magic.data(), static_cast<std::streamsize>(magic.size()));
}

void writeHeader(std::ofstream& out, std::string_view magic, std::uint32_t version) {
    writeMagic(out, magic);
    writeU32LE(out, version);
}

void writeTerrainHeader(const std::filesystem::path& path, std::string_view magic, std::uint32_t version,
                        std::uint32_t width, std::uint32_t height) {
    std::ofstream out(path, std::ios::binary);
    writeHeader(out, magic, version);
    writeU32LE(out, width);
    writeU32LE(out, height);
}

void writeBlueprintCountFile(const std::filesystem::path& path, std::uint32_t count) {
    std::ofstream out(path, std::ios::binary);
    writeHeader(out, "GGBLUEP1", ChunkBinaryWriter::kFormatVersion);
    writeU32LE(out, count);
}

void appendByte(const std::filesystem::path& path) {
    std::ofstream out(path, std::ios::binary | std::ios::app);
    writeU8(out, 0x7FU);
}

void testRoundTrip(const std::filesystem::path& root) {
    const ChunkSpec spec;
    const ChunkTerrain terrain = makeFlatTerrain();
    const std::vector<BlueprintObject> objects = makeObjects();

    const std::filesystem::path terrainPath = root / "terrain.bin";
    const std::filesystem::path blueprintPath = root / "blueprint.bin";
    const std::filesystem::path runtimePath = root / "chunk_runtime.bin";

    ChunkBinaryWriter::writeTerrain(terrainPath, terrain);
    ChunkBinaryWriter::writeBlueprint(blueprintPath, objects);
    ChunkBinaryWriter::writeValidatedRuntimeChunk(runtimePath, spec, terrain, objects);

    require(ChunkBinaryReader::readTerrain(terrainPath) == terrain, "terrain round trip changed data");
    require(ChunkBinaryReader::readBlueprint(blueprintPath) == objects, "blueprint round trip changed data");

    const RuntimeChunk runtime = ChunkBinaryReader::readRuntimeChunk(runtimePath);
    require(runtime.spec == spec, "runtime spec round trip changed data");
    require(runtime.terrain == terrain, "runtime terrain round trip changed data");
    require(runtime.blueprintObjects == objects, "runtime blueprint round trip changed data");
}

void testMalformedFiles(const std::filesystem::path& root) {
    const std::filesystem::path badMagicPath = root / "bad_magic.bin";
    writeTerrainHeader(badMagicPath, "BADTERR1", ChunkBinaryWriter::kFormatVersion, kChunkTerrainWidth,
                       kChunkTerrainHeight);
    expectThrows([&] { ChunkBinaryReader::readTerrain(badMagicPath); }, "bad terrain magic");

    const std::filesystem::path badVersionPath = root / "bad_version.bin";
    writeTerrainHeader(badVersionPath, "GGTERRN1", ChunkBinaryWriter::kFormatVersion + 1, kChunkTerrainWidth,
                       kChunkTerrainHeight);
    expectThrows([&] { ChunkBinaryReader::readTerrain(badVersionPath); }, "bad terrain version");

    const std::filesystem::path wrongDimensionsPath = root / "wrong_dimensions.bin";
    writeTerrainHeader(wrongDimensionsPath, "GGTERRN1", ChunkBinaryWriter::kFormatVersion, kChunkTerrainWidth - 1,
                       kChunkTerrainHeight);
    expectThrows([&] { ChunkBinaryReader::readTerrain(wrongDimensionsPath); }, "wrong terrain dimensions");

    const std::filesystem::path trailingPath = root / "trailing.bin";
    ChunkBinaryWriter::writeTerrain(trailingPath, makeFlatTerrain());
    appendByte(trailingPath);
    expectThrows([&] { ChunkBinaryReader::readTerrain(trailingPath); }, "trailing terrain byte");
}

void testObjectCountCaps(const std::filesystem::path& root) {
    const std::filesystem::path objectCountPath = root / "too_many_objects.bin";
    writeBlueprintCountFile(objectCountPath, kMaxBlueprintObjectsPerChunk + 1);
    expectThrows([&] { ChunkBinaryReader::readBlueprint(objectCountPath); }, "blueprint object count cap");

    std::vector<BlueprintObject> tooManyObjects(kMaxBlueprintObjectsPerChunk + 1);
    expectThrows([&] { ChunkBinaryWriter::writeBlueprint(root / "too_many_written.bin", tooManyObjects); },
                 "blueprint writer object count cap");
}

void testValidatedWriterRejectsBadRuntime(const std::filesystem::path& root) {
    ChunkTerrain terrain = makeFlatTerrain();
    terrain.surfaceId[0] = static_cast<std::uint8_t>(SurfaceType::Unset);

    expectThrows(
        [&] { ChunkBinaryWriter::writeValidatedRuntimeChunk(root / "bad_runtime.bin", ChunkSpec{}, terrain, makeObjects()); },
        "validated runtime writer");
}

} // namespace

int main() {
    try {
        const std::filesystem::path root =
            std::filesystem::temp_directory_path() / "gameguy_chunk_binary_roundtrip_test";
        std::filesystem::remove_all(root);
        std::filesystem::create_directories(root);

        testRoundTrip(root);
        testMalformedFiles(root);
        testObjectCountCaps(root);
        testValidatedWriterRejectsBadRuntime(root);

        std::filesystem::remove_all(root);
        return 0;
    } catch (const std::exception& error) {
        std::cerr << "FAIL: " << error.what() << '\n';
        return 1;
    }
}

#include "gameguy/chunk/ChunkBinary.hpp"
#include "gameguy/chunk/ChunkValidator.hpp"

#include <exception>
#include <filesystem>
#include <iostream>
#include <string>

namespace {

int validateRuntime(const std::filesystem::path& path) {
    const gameguy::chunk::RuntimeChunk chunk = gameguy::chunk::ChunkBinaryReader::readRuntimeChunk(path);
    const gameguy::chunk::ValidationReport report =
        gameguy::chunk::ChunkValidator::validateChunk(chunk.spec, chunk.terrain, chunk.blueprintObjects);

    std::cout << report.toText();
    return report.ok() ? 0 : 1;
}

int validateTerrain(const std::filesystem::path& path) {
    const gameguy::chunk::ChunkTerrain terrain = gameguy::chunk::ChunkBinaryReader::readTerrain(path);
    const gameguy::chunk::ValidationReport report =
        gameguy::chunk::ChunkValidator::validateTerrain(gameguy::chunk::ChunkSpec{}, terrain);

    std::cout << report.toText();
    return report.ok() ? 0 : 1;
}

} // namespace

int main(int argc, char** argv) {
    if (argc != 2) {
        std::cerr << "usage: gameguy_chunk_validate <chunk_runtime.bin|terrain.bin>\n";
        return 2;
    }

    try {
        const std::filesystem::path path = argv[1];
        try {
            return validateRuntime(path);
        } catch (const std::exception& runtimeError) {
            try {
                return validateTerrain(path);
            } catch (const std::exception& terrainError) {
                throw std::runtime_error(
                    "file is neither a valid runtime chunk nor terrain file\nruntime read: " +
                    std::string{runtimeError.what()} + "\nterrain read: " + terrainError.what());
            }
        }
    } catch (const std::exception& error) {
        std::cerr << "FAIL: " << error.what() << '\n';
        return 1;
    }
}

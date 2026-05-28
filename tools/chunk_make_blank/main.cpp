#include "gameguy/chunk/ChunkBinary.hpp"
#include "gameguy/chunk/ChunkTypes.hpp"

#include <cstdint>
#include <exception>
#include <filesystem>
#include <iostream>

namespace {

gameguy::chunk::ChunkTerrain makeBlankTerrain() {
    gameguy::chunk::ChunkTerrain terrain;
    terrain.heightM.fill(0.0f);
    terrain.surfaceId.fill(static_cast<std::uint8_t>(gameguy::chunk::SurfaceType::Ground));
    terrain.walkableMask.fill(1U);
    terrain.slopeMask.fill(0U);
    terrain.fallEdgeMask.fill(0U);
    return terrain;
}

void ensureParentDirectory(const std::filesystem::path& path) {
    const std::filesystem::path parent = path.parent_path();
    if (!parent.empty()) {
        std::filesystem::create_directories(parent);
    }
}

} // namespace

int main(int argc, char** argv) {
    try {
        const std::filesystem::path outputPath = argc > 1 ? std::filesystem::path{argv[1]} : "terrain.bin";
        ensureParentDirectory(outputPath);

        gameguy::chunk::ChunkBinaryWriter::writeTerrain(outputPath, makeBlankTerrain());
        std::cout << "wrote blank terrain: " << outputPath << '\n';
        return 0;
    } catch (const std::exception& error) {
        std::cerr << "FAIL: " << error.what() << '\n';
        return 1;
    }
}

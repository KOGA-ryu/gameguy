#include "gameguy/chunk/ChunkBinary.hpp"
#include "gameguy/chunk/ChunkPreview.hpp"

#include <exception>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string_view>

namespace {

void printUsage(std::ostream& out) {
    out << "usage: gameguy_chunk_preview <terrain.bin> [mode] [output_preview.txt]\n";
    out << "modes: height, masks\n";
}

void ensureParentDirectory(const std::filesystem::path& path) {
    const std::filesystem::path parent = path.parent_path();
    if (!parent.empty()) {
        std::filesystem::create_directories(parent);
    }
}

bool parseMode(std::string_view value, gameguy::chunk::ChunkPreviewMode& mode) {
    if (value == "height") {
        mode = gameguy::chunk::ChunkPreviewMode::Height;
        return true;
    }

    if (value == "masks") {
        mode = gameguy::chunk::ChunkPreviewMode::Masks;
        return true;
    }

    return false;
}

} // namespace

int main(int argc, char** argv) {
    if (argc < 2 || argc > 4) {
        printUsage(std::cerr);
        return 2;
    }

    gameguy::chunk::ChunkPreviewMode mode = gameguy::chunk::ChunkPreviewMode::Height;
    if (argc >= 3 && !parseMode(argv[2], mode)) {
        std::cerr << "unknown mode: " << argv[2] << '\n';
        printUsage(std::cerr);
        return 2;
    }

    try {
        const gameguy::chunk::ChunkTerrain terrain =
            gameguy::chunk::ChunkBinaryReader::readTerrain(std::filesystem::path{argv[1]});

        if (argc == 4) {
            const std::filesystem::path outputPath = argv[3];
            ensureParentDirectory(outputPath);

            std::ofstream out(outputPath);
            if (!out) {
                throw std::runtime_error("failed to open preview output file: " + outputPath.string());
            }

            gameguy::chunk::writePreview(out, terrain, mode);
            if (!out) {
                throw std::runtime_error("failed to write preview output file: " + outputPath.string());
            }
        } else {
            gameguy::chunk::writePreview(std::cout, terrain, mode);
        }

        return 0;
    } catch (const std::exception& error) {
        std::cerr << "FAIL: " << error.what() << '\n';
        return 1;
    }
}

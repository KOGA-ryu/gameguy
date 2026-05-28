#include "gameguy/chunk/ChunkBinary.hpp"
#include "gameguy/chunk/ChunkTypes.hpp"

#include <cstddef>
#include <exception>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <ostream>
#include <stdexcept>
#include <string_view>

namespace {

enum class PreviewMode {
    Height,
    Masks
};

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

bool parseMode(std::string_view value, PreviewMode& mode) {
    if (value == "height") {
        mode = PreviewMode::Height;
        return true;
    }

    if (value == "masks") {
        mode = PreviewMode::Masks;
        return true;
    }

    return false;
}

char heightChar(float heightM) {
    if (heightM <= 0.0f) {
        return '.';
    }
    if (heightM <= 0.5f) {
        return ',';
    }
    if (heightM <= 1.0f) {
        return '-';
    }
    if (heightM <= 1.5f) {
        return '+';
    }
    if (heightM <= 2.0f) {
        return '^';
    }

    return 'A';
}

char maskChar(const gameguy::chunk::ChunkTerrain& terrain, std::size_t index) {
    if (terrain.fallEdgeMask[index] != 0U) {
        return '#';
    }
    if (terrain.slopeMask[index] != 0U) {
        return 's';
    }
    if (terrain.walkableMask[index] != 0U) {
        return '.';
    }

    return '?';
}

void printHeightPreview(std::ostream& out, const gameguy::chunk::ChunkTerrain& terrain) {
    for (std::uint32_t y = 0; y < gameguy::chunk::kChunkTerrainHeight; ++y) {
        for (std::uint32_t x = 0; x < gameguy::chunk::kChunkTerrainWidth; ++x) {
            out << heightChar(terrain.heightM[gameguy::chunk::cellIndex(x, y)]);
        }
        out << '\n';
    }

    out << "legend height: . <=0.0, , <=0.5, - <=1.0, + <=1.5, ^ <=2.0, A >2.0\n";
}

void printMasksPreview(std::ostream& out, const gameguy::chunk::ChunkTerrain& terrain) {
    for (std::uint32_t y = 0; y < gameguy::chunk::kChunkTerrainHeight; ++y) {
        for (std::uint32_t x = 0; x < gameguy::chunk::kChunkTerrainWidth; ++x) {
            out << maskChar(terrain, gameguy::chunk::cellIndex(x, y));
        }
        out << '\n';
    }

    out << "legend masks: # fall edge, s slope, . walkable, ? blocked/unknown\n";
}

void printPreview(std::ostream& out, const gameguy::chunk::ChunkTerrain& terrain, PreviewMode mode) {
    switch (mode) {
    case PreviewMode::Height:
        printHeightPreview(out, terrain);
        break;
    case PreviewMode::Masks:
        printMasksPreview(out, terrain);
        break;
    }
}

} // namespace

int main(int argc, char** argv) {
    if (argc < 2 || argc > 4) {
        printUsage(std::cerr);
        return 2;
    }

    PreviewMode mode = PreviewMode::Height;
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

            printPreview(out, terrain, mode);
            if (!out) {
                throw std::runtime_error("failed to write preview output file: " + outputPath.string());
            }
        } else {
            printPreview(std::cout, terrain, mode);
        }

        return 0;
    } catch (const std::exception& error) {
        std::cerr << "FAIL: " << error.what() << '\n';
        return 1;
    }
}

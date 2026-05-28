#include "gameguy/chunk/ChunkBinary.hpp"
#include "gameguy/chunk/ChunkPreview.hpp"
#include "gameguy/chunk/ChunkRecipe.hpp"

#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <exception>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <ostream>
#include <stdexcept>
#include <string>
#include <string_view>

namespace {

struct TerrainSummary {
    float minHeightM = 0.0f;
    float maxHeightM = 0.0f;
    std::size_t walkableCells = 0;
    std::size_t slopeCells = 0;
    std::size_t fallEdgeCells = 0;
};

std::size_t countNonZero(const std::array<std::uint8_t, gameguy::chunk::kChunkCellCount>& values) {
    return static_cast<std::size_t>(std::count_if(values.begin(), values.end(), [](std::uint8_t value) {
        return value != 0;
    }));
}

gameguy::chunk::ChunkRecipeOp fillHeight(float heightM) {
    return gameguy::chunk::ChunkRecipeOp{
        .type = gameguy::chunk::ChunkRecipeOp::Type::FillHeight,
        .fillHeight = gameguy::chunk::FillHeightOp{
            .heightM = heightM,
        },
    };
}

gameguy::chunk::ChunkRecipeOp setHeightDisc(gameguy::chunk::Vec2 centerM, float radiusM, float heightM) {
    return gameguy::chunk::ChunkRecipeOp{
        .type = gameguy::chunk::ChunkRecipeOp::Type::SetHeightDisc,
        .setHeightDisc = gameguy::chunk::SetHeightDiscOp{
            .centerM = centerM,
            .radiusM = radiusM,
            .heightM = heightM,
        },
    };
}

gameguy::chunk::ChunkRecipeOp flattenRect(gameguy::chunk::Vec2 centerM, gameguy::chunk::Vec2 sizeM, float heightM) {
    return gameguy::chunk::ChunkRecipeOp{
        .type = gameguy::chunk::ChunkRecipeOp::Type::FlattenRect,
        .flattenRect = gameguy::chunk::FlattenRectOp{
            .centerM = centerM,
            .sizeM = sizeM,
            .heightM = heightM,
        },
    };
}

gameguy::chunk::ChunkRecipeOp cutHeightDisc(gameguy::chunk::Vec2 centerM, float radiusM, float depthM) {
    return gameguy::chunk::ChunkRecipeOp{
        .type = gameguy::chunk::ChunkRecipeOp::Type::CutHeightDisc,
        .cutHeightDisc = gameguy::chunk::CutHeightDiscOp{
            .centerM = centerM,
            .radiusM = radiusM,
            .depthM = depthM,
        },
    };
}

bool makeRecipeByName(std::string_view recipeName, const gameguy::chunk::ChunkSpec& spec,
                      gameguy::chunk::ChunkRecipe& recipe) {
    if (recipeName == "flat") {
        recipe = gameguy::chunk::ChunkRecipe{
            .ops = {
                fillHeight(spec.zMin),
            },
        };
        return true;
    }

    if (recipeName == "plateau") {
        recipe = gameguy::chunk::ChunkRecipe{
            .ops = {
                fillHeight(spec.zMin),
                setHeightDisc(gameguy::chunk::Vec2{0.0f, 0.0f}, 4.0f, 2.0f),
            },
        };
        return true;
    }

    if (recipeName == "pit") {
        recipe = gameguy::chunk::ChunkRecipe{
            .ops = {
                fillHeight(2.0f),
                cutHeightDisc(gameguy::chunk::Vec2{0.0f, 0.0f}, 4.0f, 1.5f),
            },
        };
        return true;
    }

    if (recipeName == "plot_pad") {
        recipe = gameguy::chunk::ChunkRecipe{
            .ops = {
                fillHeight(spec.zMin),
                flattenRect(gameguy::chunk::Vec2{0.0f, 0.0f}, gameguy::chunk::Vec2{6.0f, 4.0f}, 1.0f),
            },
        };
        return true;
    }

    if (recipeName == "ravine_basic") {
        recipe = gameguy::chunk::ChunkRecipe{
            .ops = {
                fillHeight(2.0f),
                cutHeightDisc(gameguy::chunk::Vec2{-5.0f, -5.0f}, 2.0f, 1.5f),
                cutHeightDisc(gameguy::chunk::Vec2{-3.0f, -3.0f}, 2.0f, 1.5f),
                cutHeightDisc(gameguy::chunk::Vec2{-1.0f, -1.0f}, 2.0f, 1.5f),
                cutHeightDisc(gameguy::chunk::Vec2{1.0f, 1.0f}, 2.0f, 1.5f),
                cutHeightDisc(gameguy::chunk::Vec2{3.0f, 3.0f}, 2.0f, 1.5f),
                cutHeightDisc(gameguy::chunk::Vec2{5.0f, 5.0f}, 2.0f, 1.5f),
            },
        };
        return true;
    }

    return false;
}

TerrainSummary summarizeTerrain(const gameguy::chunk::ChunkTerrain& terrain) {
    const auto [minHeight, maxHeight] = std::minmax_element(terrain.heightM.begin(), terrain.heightM.end());

    return TerrainSummary{
        .minHeightM = *minHeight,
        .maxHeightM = *maxHeight,
        .walkableCells = countNonZero(terrain.walkableMask),
        .slopeCells = countNonZero(terrain.slopeMask),
        .fallEdgeCells = countNonZero(terrain.fallEdgeMask),
    };
}

void printUsage(std::ostream& out) {
    out << "usage: gameguy_chunk_make_recipe_demo <recipe_name> <output_dir>\n";
    out << "recipe names: flat, plateau, pit, plot_pad, ravine_basic\n";
}

void printSuccessSummary(std::string_view recipeName, const std::filesystem::path& outputDir,
                         const std::filesystem::path& terrainPath, const std::filesystem::path& receiptPath,
                         const std::filesystem::path& heightPreviewPath,
                         const std::filesystem::path& masksPreviewPath, const TerrainSummary& summary) {
    std::cout << "recipe: " << recipeName << '\n';
    std::cout << "output dir: " << outputDir << '\n';
    std::cout << "terrain: " << terrainPath << '\n';
    std::cout << "receipt: " << receiptPath << '\n';
    std::cout << "height preview: " << heightPreviewPath << '\n';
    std::cout << "masks preview: " << masksPreviewPath << '\n';
    std::cout << "height min: " << summary.minHeightM << '\n';
    std::cout << "height max: " << summary.maxHeightM << '\n';
    std::cout << "walkable cells: " << summary.walkableCells << '\n';
    std::cout << "slope cells: " << summary.slopeCells << '\n';
    std::cout << "fall edge cells: " << summary.fallEdgeCells << '\n';
}

void writeJsonString(std::ostream& out, std::string_view value) {
    constexpr char kHex[] = "0123456789abcdef";

    out << '"';
    for (unsigned char ch : value) {
        switch (ch) {
        case '"':
            out << "\\\"";
            break;
        case '\\':
            out << "\\\\";
            break;
        case '\b':
            out << "\\b";
            break;
        case '\f':
            out << "\\f";
            break;
        case '\n':
            out << "\\n";
            break;
        case '\r':
            out << "\\r";
            break;
        case '\t':
            out << "\\t";
            break;
        default:
            if (ch < 0x20U) {
                out << "\\u00" << kHex[(ch >> 4U) & 0x0FU] << kHex[ch & 0x0FU];
            } else {
                out << static_cast<char>(ch);
            }
            break;
        }
    }
    out << '"';
}

const char* recipeOpTypeName(gameguy::chunk::ChunkRecipeOp::Type type) {
    switch (type) {
    case gameguy::chunk::ChunkRecipeOp::Type::FillHeight:
        return "FillHeight";
    case gameguy::chunk::ChunkRecipeOp::Type::SetHeightDisc:
        return "SetHeightDisc";
    case gameguy::chunk::ChunkRecipeOp::Type::FlattenRect:
        return "FlattenRect";
    case gameguy::chunk::ChunkRecipeOp::Type::CutHeightDisc:
        return "CutHeightDisc";
    default:
        return "Unsupported";
    }
}

void writeVec2Json(std::ostream& out, const gameguy::chunk::Vec2& value) {
    out << "{\"x\":" << value.x << ",\"y\":" << value.y << '}';
}

void writeRecipeOpJson(std::ostream& out, const gameguy::chunk::ChunkRecipeOp& op, std::size_t index) {
    out << "      {\n";
    out << "        \"index\": " << index << ",\n";
    out << "        \"type\": ";
    writeJsonString(out, recipeOpTypeName(op.type));

    switch (op.type) {
    case gameguy::chunk::ChunkRecipeOp::Type::FillHeight:
        out << ",\n        \"height_m\": " << op.fillHeight.heightM << '\n';
        break;
    case gameguy::chunk::ChunkRecipeOp::Type::SetHeightDisc:
        out << ",\n        \"center_m\": ";
        writeVec2Json(out, op.setHeightDisc.centerM);
        out << ",\n        \"radius_m\": " << op.setHeightDisc.radiusM;
        out << ",\n        \"height_m\": " << op.setHeightDisc.heightM << '\n';
        break;
    case gameguy::chunk::ChunkRecipeOp::Type::FlattenRect:
        out << ",\n        \"center_m\": ";
        writeVec2Json(out, op.flattenRect.centerM);
        out << ",\n        \"size_m\": ";
        writeVec2Json(out, op.flattenRect.sizeM);
        out << ",\n        \"height_m\": " << op.flattenRect.heightM << '\n';
        break;
    case gameguy::chunk::ChunkRecipeOp::Type::CutHeightDisc:
        out << ",\n        \"center_m\": ";
        writeVec2Json(out, op.cutHeightDisc.centerM);
        out << ",\n        \"radius_m\": " << op.cutHeightDisc.radiusM;
        out << ",\n        \"depth_m\": " << op.cutHeightDisc.depthM << '\n';
        break;
    default:
        out << '\n';
        break;
    }

    out << "      }";
}

void writeRecipeOpsJson(std::ostream& out, const gameguy::chunk::ChunkRecipe& recipe) {
    out << "    \"ops\": [\n";
    for (std::size_t index = 0; index < recipe.ops.size(); ++index) {
        writeRecipeOpJson(out, recipe.ops[index], index);
        if (index + 1U < recipe.ops.size()) {
            out << ',';
        }
        out << '\n';
    }
    out << "    ]\n";
}

void writeReceipt(
    const std::filesystem::path& receiptPath,
    const std::filesystem::path& terrainPath,
    const std::filesystem::path& heightPreviewPath,
    const std::filesystem::path& masksPreviewPath,
    std::string_view recipeName,
    const gameguy::chunk::ChunkSpec& spec,
    const gameguy::chunk::ChunkRecipe& recipe,
    const TerrainSummary& summary,
    bool validationPassed) {
    std::ofstream out(receiptPath);
    if (!out) {
        throw std::runtime_error("failed to open receipt file: " + receiptPath.string());
    }

    out << "{\n";
    out << "  \"receipt_type\": \"chunk_recipe_trace_v0\",\n";
    out << "  \"format_version\": 1,\n";
    out << "  \"chunk_spec\": {\n";
    out << "    \"width\": " << spec.width << ",\n";
    out << "    \"height\": " << spec.height << ",\n";
    out << "    \"x_min\": " << spec.xMin << ",\n";
    out << "    \"x_max\": " << spec.xMax << ",\n";
    out << "    \"y_min\": " << spec.yMin << ",\n";
    out << "    \"y_max\": " << spec.yMax << ",\n";
    out << "    \"z_min\": " << spec.zMin << ",\n";
    out << "    \"z_max\": " << spec.zMax << ",\n";
    out << "    \"cell_size_m\": " << spec.cellSizeM << ",\n";
    out << "    \"hex_radius_m\": " << spec.hexRadiusM << ",\n";
    out << "    \"vertical_step_m\": " << spec.verticalStepM << ",\n";
    out << "    \"walkable_delta_max_m\": " << spec.walkableDeltaMaxM << ",\n";
    out << "    \"slope_delta_max_m\": " << spec.slopeDeltaMaxM << ",\n";
    out << "    \"fall_threshold_m\": " << spec.fallThresholdM << '\n';
    out << "  },\n";
    out << "  \"recipe\": {\n";
    out << "    \"recipe_name\": ";
    writeJsonString(out, recipeName);
    out << ",\n";
    out << "    \"op_count\": " << recipe.ops.size() << ",\n";
    writeRecipeOpsJson(out, recipe);
    out << "  },\n";
    out << "  \"result\": {\n";
    out << "    \"validation\": ";
    writeJsonString(out, validationPassed ? "PASS" : "FAIL");
    out << ",\n";
    out << "    \"min_height_m\": " << summary.minHeightM << ",\n";
    out << "    \"max_height_m\": " << summary.maxHeightM << ",\n";
    out << "    \"walkable_cells\": " << summary.walkableCells << ",\n";
    out << "    \"slope_cells\": " << summary.slopeCells << ",\n";
    out << "    \"fall_edge_cells\": " << summary.fallEdgeCells << '\n';
    out << "  },\n";
    out << "  \"outputs\": {\n";
    out << "    \"terrain_bin\": ";
    writeJsonString(out, terrainPath.string());
    out << ",\n";
    out << "    \"height_preview\": ";
    writeJsonString(out, heightPreviewPath.string());
    out << ",\n";
    out << "    \"masks_preview\": ";
    writeJsonString(out, masksPreviewPath.string());
    out << '\n';
    out << "  }\n";
    out << "}\n";

    if (!out) {
        throw std::runtime_error("failed to write receipt file: " + receiptPath.string());
    }
}

void writePreviewFile(const std::filesystem::path& path, const gameguy::chunk::ChunkTerrain& terrain,
                      gameguy::chunk::ChunkPreviewMode mode) {
    std::ofstream out(path);
    if (!out) {
        throw std::runtime_error("failed to open preview file: " + path.string());
    }

    gameguy::chunk::writePreview(out, terrain, mode);
    if (!out) {
        throw std::runtime_error("failed to write preview file: " + path.string());
    }
}

} // namespace

int main(int argc, char** argv) {
    if (argc != 3) {
        printUsage(std::cerr);
        return 2;
    }

    try {
        const std::string recipeName = argv[1];
        const std::filesystem::path outputDir = argv[2];
        const gameguy::chunk::ChunkSpec spec;
        gameguy::chunk::ChunkRecipe recipe;
        if (!makeRecipeByName(recipeName, spec, recipe)) {
            std::cerr << "unknown recipe_name: " << recipeName << '\n';
            printUsage(std::cerr);
            return 2;
        }

        const gameguy::chunk::ChunkRecipeResult result = gameguy::chunk::ChunkRecipeExecutor::execute(spec, recipe);

        if (!result.ok()) {
            std::cerr << result.report.toText();
            return 1;
        }

        std::filesystem::create_directories(outputDir);
        if (!std::filesystem::is_directory(outputDir)) {
            throw std::runtime_error("output path is not a directory: " + outputDir.string());
        }

        const std::filesystem::path terrainPath = outputDir / (recipeName + "_terrain.bin");
        const std::filesystem::path receiptPath = outputDir / (recipeName + "_receipt.json");
        const std::filesystem::path heightPreviewPath = outputDir / (recipeName + "_height.txt");
        const std::filesystem::path masksPreviewPath = outputDir / (recipeName + "_masks.txt");
        const TerrainSummary summary = summarizeTerrain(result.terrain);

        gameguy::chunk::ChunkBinaryWriter::writeTerrain(terrainPath, result.terrain);
        writeReceipt(receiptPath, terrainPath, heightPreviewPath, masksPreviewPath, recipeName, spec, recipe, summary,
                     result.ok());
        writePreviewFile(heightPreviewPath, result.terrain, gameguy::chunk::ChunkPreviewMode::Height);
        writePreviewFile(masksPreviewPath, result.terrain, gameguy::chunk::ChunkPreviewMode::Masks);

        printSuccessSummary(recipeName, outputDir, terrainPath, receiptPath, heightPreviewPath, masksPreviewPath,
                            summary);
        return 0;
    } catch (const std::exception& error) {
        std::cerr << "FAIL: " << error.what() << '\n';
        return 1;
    }
}

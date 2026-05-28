#include "gameguy/chunk/ChunkRecipe.hpp"

#include <cmath>
#include <cstddef>
#include <sstream>
#include <string>

namespace gameguy::chunk {
namespace {

[[nodiscard]] bool finite(float value) {
    return std::isfinite(value);
}

[[nodiscard]] bool finiteVec2(const Vec2& value) {
    return finite(value.x) && finite(value.y);
}

[[nodiscard]] bool heightWithinSpec(const ChunkSpec& spec, float heightM) {
    return heightM >= spec.zMin && heightM <= spec.zMax;
}

void addRecipeError(ValidationReport& report, std::size_t opIndex, const std::string& message) {
    std::ostringstream out;
    out << "recipe op " << opIndex << ": " << message;
    report.addError(out.str());
}

void validateHeight(ValidationReport& report, const ChunkSpec& spec, std::size_t opIndex, float heightM) {
    if (!finite(heightM)) {
        addRecipeError(report, opIndex, "heightM must be finite");
        return;
    }

    if (!heightWithinSpec(spec, heightM)) {
        addRecipeError(report, opIndex, "heightM must be inside spec z bounds");
    }
}

void validateCenter(ValidationReport& report, std::size_t opIndex, const Vec2& centerM) {
    if (!finiteVec2(centerM)) {
        addRecipeError(report, opIndex, "centerM must be finite");
    }
}

void validateRecipeOp(ValidationReport& report, const ChunkSpec& spec, const ChunkRecipeOp& op, std::size_t opIndex) {
    switch (op.type) {
    case ChunkRecipeOp::Type::FillHeight:
        validateHeight(report, spec, opIndex, op.fillHeight.heightM);
        break;

    case ChunkRecipeOp::Type::SetHeightDisc:
        validateHeight(report, spec, opIndex, op.setHeightDisc.heightM);
        validateCenter(report, opIndex, op.setHeightDisc.centerM);
        if (!finite(op.setHeightDisc.radiusM) || op.setHeightDisc.radiusM <= 0.0f) {
            addRecipeError(report, opIndex, "radiusM must be positive and finite");
        }
        break;

    case ChunkRecipeOp::Type::FlattenRect:
        validateHeight(report, spec, opIndex, op.flattenRect.heightM);
        validateCenter(report, opIndex, op.flattenRect.centerM);
        if (!finiteVec2(op.flattenRect.sizeM) || op.flattenRect.sizeM.x <= 0.0f ||
            op.flattenRect.sizeM.y <= 0.0f) {
            addRecipeError(report, opIndex, "sizeM must be positive and finite");
        }
        break;

    case ChunkRecipeOp::Type::CutHeightDisc:
        validateCenter(report, opIndex, op.cutHeightDisc.centerM);
        if (!finite(op.cutHeightDisc.radiusM) || op.cutHeightDisc.radiusM <= 0.0f) {
            addRecipeError(report, opIndex, "radiusM must be positive and finite");
        }
        if (!finite(op.cutHeightDisc.depthM) || op.cutHeightDisc.depthM <= 0.0f) {
            addRecipeError(report, opIndex, "depthM must be positive and finite");
        }
        break;

    default:
        addRecipeError(report, opIndex, "unsupported ChunkRecipeOp::Type");
    }
}

[[nodiscard]] ValidationReport validateRecipe(const ChunkSpec& spec, const ChunkRecipe& recipe) {
    ValidationReport report;

    for (std::size_t index = 0; index < recipe.ops.size(); ++index) {
        validateRecipeOp(report, spec, recipe.ops[index], index);
    }

    return report;
}

void executeOpRaw(const ChunkSpec& spec, ChunkTerrain& terrain, const ChunkRecipeOp& op) {
    switch (op.type) {
    case ChunkRecipeOp::Type::FillHeight:
        ChunkBuilder::fillHeightRaw(spec, terrain, op.fillHeight.heightM);
        break;

    case ChunkRecipeOp::Type::SetHeightDisc:
        ChunkBuilder::setHeightDiscRaw(spec, terrain, op.setHeightDisc);
        break;

    case ChunkRecipeOp::Type::FlattenRect:
        ChunkBuilder::flattenRectRaw(spec, terrain, op.flattenRect);
        break;

    case ChunkRecipeOp::Type::CutHeightDisc:
        ChunkBuilder::cutHeightDiscRaw(spec, terrain, op.cutHeightDisc);
        break;

    default:
        break;
    }
}

} // namespace

ChunkRecipeResult ChunkRecipeExecutor::execute(const ChunkSpec& spec, const ChunkRecipe& recipe) {
    ChunkRecipeResult result;

    result.report.append(ChunkValidator::validateSpec(spec));
    if (!result.report.ok()) {
        return result;
    }

    result.terrain = ChunkBuilder::makeBlankTerrain(spec);

    const ValidationReport recipeReport = validateRecipe(spec, recipe);
    result.report.append(recipeReport);
    if (!result.report.ok()) {
        return result;
    }

    for (const ChunkRecipeOp& op : recipe.ops) {
        executeOpRaw(spec, result.terrain, op);
    }

    ChunkBuilder::deriveMasks(spec, result.terrain);
    result.report.append(ChunkValidator::validateTerrain(spec, result.terrain));
    return result;
}

ChunkTerrain ChunkRecipeExecutor::buildTerrain(const ChunkSpec& spec, const ChunkRecipe& recipe) {
    ChunkRecipeResult result = execute(spec, recipe);
    if (!result.ok()) {
        throw ChunkRecipeError(result.report.toText());
    }

    return result.terrain;
}

} // namespace gameguy::chunk

#pragma once

#include "gameguy/chunk/ChunkBuilder.hpp"
#include "gameguy/chunk/ChunkTypes.hpp"
#include "gameguy/chunk/ChunkValidator.hpp"

#include <stdexcept>
#include <vector>

namespace gameguy::chunk {

struct ChunkRecipeOp {
    enum class Type {
        FillHeight,
        SetHeightDisc,
        FlattenRect,
        CutHeightDisc
    };

    Type type = Type::FillHeight;
    FillHeightOp fillHeight{};
    SetHeightDiscOp setHeightDisc{};
    FlattenRectOp flattenRect{};
    CutHeightDiscOp cutHeightDisc{};
};

struct ChunkRecipe {
    std::vector<ChunkRecipeOp> ops;
};

struct ChunkRecipeResult {
    ChunkTerrain terrain{};
    ValidationReport report{};

    [[nodiscard]] bool ok() const {
        return report.ok();
    }
};

class ChunkRecipeError : public std::runtime_error {
public:
    using std::runtime_error::runtime_error;
};

class ChunkRecipeExecutor {
public:
    [[nodiscard]] static ChunkRecipeResult execute(const ChunkSpec& spec, const ChunkRecipe& recipe);
    [[nodiscard]] static ChunkTerrain buildTerrain(const ChunkSpec& spec, const ChunkRecipe& recipe);
};

} // namespace gameguy::chunk

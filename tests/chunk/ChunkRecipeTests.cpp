#include "ChunkTestFixtures.hpp"

#include "gameguy/chunk/ChunkGeometry.hpp"
#include "gameguy/chunk/ChunkRecipe.hpp"

#include <cstdint>
#include <exception>
#include <iostream>
#include <limits>
#include <stdexcept>

namespace {

using namespace gameguy::chunk;
using namespace gameguy::chunk::test;

void requireValidTerrain(const ChunkSpec& spec, const ChunkTerrain& terrain) {
    const ValidationReport report = ChunkValidator::validateTerrain(spec, terrain);
    if (!report.ok()) {
        throw std::runtime_error(report.toText());
    }
}

void requireRecipeOk(const ChunkRecipeResult& result) {
    if (!result.ok()) {
        throw std::runtime_error(result.report.toText());
    }
}

void testEmptyRecipeProducesBlankValidTerrain() {
    const ChunkSpec spec;
    const ChunkRecipeResult result = ChunkRecipeExecutor::execute(spec, ChunkRecipe{});

    requireRecipeOk(result);
    requireValidTerrain(spec, result.terrain);
    require(result.terrain.heightM[geometry::cellIndexFor(0, 0)] == spec.zMin,
            "empty recipe should produce blank terrain");
    require(result.terrain.surfaceId[geometry::cellIndexFor(0, 0)] == static_cast<std::uint8_t>(SurfaceType::Ground),
            "empty recipe should use default ground surface");
    require(result.terrain.walkableMask[geometry::cellIndexFor(16, 16)] == 1U,
            "empty recipe terrain should be walkable");
}

void testFillHeightRecipe() {
    const ChunkSpec spec;
    const ChunkRecipe recipe{
        .ops = {
            ChunkRecipeOp{
                .type = ChunkRecipeOp::Type::FillHeight,
                .fillHeight = FillHeightOp{.heightM = 1.5f},
            },
        },
    };

    const ChunkRecipeResult result = ChunkRecipeExecutor::execute(spec, recipe);

    requireRecipeOk(result);
    requireValidTerrain(spec, result.terrain);
    require(result.terrain.heightM[geometry::cellIndexFor(0, 0)] == 1.5f, "FillHeight should set first cell");
    require(result.terrain.heightM[geometry::cellIndexFor(31, 31)] == 1.5f, "FillHeight should set last cell");
    require(result.terrain.walkableMask[geometry::cellIndexFor(16, 16)] == 1U,
            "flat recipe terrain should be walkable");
}

void testSetHeightDiscIsAbsolute() {
    const ChunkSpec spec;
    const ChunkRecipe recipe{
        .ops = {
            ChunkRecipeOp{
                .type = ChunkRecipeOp::Type::FillHeight,
                .fillHeight = FillHeightOp{.heightM = 1.0f},
            },
            ChunkRecipeOp{
                .type = ChunkRecipeOp::Type::SetHeightDisc,
                .setHeightDisc = SetHeightDiscOp{
                    .centerM = Vec2{0.0f, 0.0f},
                    .radiusM = 1.0f,
                    .heightM = 0.5f,
                },
            },
        },
    };

    const ChunkRecipeResult result = ChunkRecipeExecutor::execute(spec, recipe);

    requireRecipeOk(result);
    requireValidTerrain(spec, result.terrain);
    require(result.terrain.heightM[geometry::cellIndexFor(15, 15)] == 0.5f,
            "SetHeightDisc should set absolute height, not add to previous height");
    require(result.terrain.heightM[geometry::cellIndexFor(0, 0)] == 1.0f,
            "SetHeightDisc should not affect cells outside the disc");
}

void testFlattenRectOverridesEarlierDisc() {
    const ChunkSpec spec;
    const ChunkRecipe recipe{
        .ops = {
            ChunkRecipeOp{
                .type = ChunkRecipeOp::Type::FillHeight,
                .fillHeight = FillHeightOp{.heightM = 0.0f},
            },
            ChunkRecipeOp{
                .type = ChunkRecipeOp::Type::SetHeightDisc,
                .setHeightDisc = SetHeightDiscOp{
                    .centerM = Vec2{0.0f, 0.0f},
                    .radiusM = 1.0f,
                    .heightM = 1.0f,
                },
            },
            ChunkRecipeOp{
                .type = ChunkRecipeOp::Type::FlattenRect,
                .flattenRect = FlattenRectOp{
                    .centerM = Vec2{0.0f, 0.0f},
                    .sizeM = Vec2{1.0f, 1.0f},
                    .heightM = 0.5f,
                },
            },
        },
    };

    const ChunkRecipeResult result = ChunkRecipeExecutor::execute(spec, recipe);

    requireRecipeOk(result);
    requireValidTerrain(spec, result.terrain);
    require(result.terrain.heightM[geometry::cellIndexFor(15, 15)] == 0.5f,
            "later rect should override earlier disc");
    require(result.terrain.heightM[geometry::cellIndexFor(16, 16)] == 0.5f,
            "later rect should override earlier disc at opposite center");
}

void testCutHeightDiscLowersHeightAndClampsToZMin() {
    const ChunkSpec spec;
    const ChunkRecipe lowerRecipe{
        .ops = {
            ChunkRecipeOp{
                .type = ChunkRecipeOp::Type::FillHeight,
                .fillHeight = FillHeightOp{.heightM = 1.0f},
            },
            ChunkRecipeOp{
                .type = ChunkRecipeOp::Type::CutHeightDisc,
                .cutHeightDisc = CutHeightDiscOp{
                    .centerM = Vec2{0.0f, 0.0f},
                    .radiusM = 1.0f,
                    .depthM = 0.5f,
                },
            },
        },
    };

    const ChunkRecipeResult lowerResult = ChunkRecipeExecutor::execute(spec, lowerRecipe);

    requireRecipeOk(lowerResult);
    requireValidTerrain(spec, lowerResult.terrain);
    require(lowerResult.terrain.heightM[geometry::cellIndexFor(15, 15)] == 0.5f,
            "CutHeightDisc should lower cells inside the disc");
    require(lowerResult.terrain.heightM[geometry::cellIndexFor(0, 0)] == 1.0f,
            "CutHeightDisc should not affect cells outside the disc");

    const ChunkRecipe clampRecipe{
        .ops = {
            ChunkRecipeOp{
                .type = ChunkRecipeOp::Type::FillHeight,
                .fillHeight = FillHeightOp{.heightM = 0.5f},
            },
            ChunkRecipeOp{
                .type = ChunkRecipeOp::Type::CutHeightDisc,
                .cutHeightDisc = CutHeightDiscOp{
                    .centerM = Vec2{0.0f, 0.0f},
                    .radiusM = 1.0f,
                    .depthM = 1.0f,
                },
            },
        },
    };

    const ChunkRecipeResult clampResult = ChunkRecipeExecutor::execute(spec, clampRecipe);

    requireRecipeOk(clampResult);
    requireValidTerrain(spec, clampResult.terrain);
    require(clampResult.terrain.heightM[geometry::cellIndexFor(15, 15)] == spec.zMin,
            "CutHeightDisc should clamp cells to zMin");
}

void testOperationOrderIsDeterministic() {
    const ChunkSpec spec;
    const ChunkRecipe rectThenDisc{
        .ops = {
            ChunkRecipeOp{
                .type = ChunkRecipeOp::Type::FlattenRect,
                .flattenRect = FlattenRectOp{
                    .centerM = Vec2{0.0f, 0.0f},
                    .sizeM = Vec2{1.0f, 1.0f},
                    .heightM = 0.5f,
                },
            },
            ChunkRecipeOp{
                .type = ChunkRecipeOp::Type::SetHeightDisc,
                .setHeightDisc = SetHeightDiscOp{
                    .centerM = Vec2{0.0f, 0.0f},
                    .radiusM = 1.0f,
                    .heightM = 1.0f,
                },
            },
        },
    };
    const ChunkRecipe discThenRect{
        .ops = {
            ChunkRecipeOp{
                .type = ChunkRecipeOp::Type::SetHeightDisc,
                .setHeightDisc = SetHeightDiscOp{
                    .centerM = Vec2{0.0f, 0.0f},
                    .radiusM = 1.0f,
                    .heightM = 1.0f,
                },
            },
            ChunkRecipeOp{
                .type = ChunkRecipeOp::Type::FlattenRect,
                .flattenRect = FlattenRectOp{
                    .centerM = Vec2{0.0f, 0.0f},
                    .sizeM = Vec2{1.0f, 1.0f},
                    .heightM = 0.5f,
                },
            },
        },
    };

    const ChunkRecipeResult terrainA = ChunkRecipeExecutor::execute(spec, rectThenDisc);
    const ChunkRecipeResult terrainB = ChunkRecipeExecutor::execute(spec, discThenRect);

    requireRecipeOk(terrainA);
    requireRecipeOk(terrainB);
    requireValidTerrain(spec, terrainA.terrain);
    requireValidTerrain(spec, terrainB.terrain);
    require(terrainA.terrain.heightM[geometry::cellIndexFor(15, 15)] == 1.0f,
            "later disc should override rect");
    require(terrainB.terrain.heightM[geometry::cellIndexFor(15, 15)] == 0.5f,
            "later rect should override disc");
}

void testOutOfBoundsShapesClipSafely() {
    const ChunkSpec spec;
    const ChunkRecipe recipe{
        .ops = {
            ChunkRecipeOp{
                .type = ChunkRecipeOp::Type::SetHeightDisc,
                .setHeightDisc = SetHeightDiscOp{
                    .centerM = Vec2{-16.0f, -16.0f},
                    .radiusM = 1.0f,
                    .heightM = 0.5f,
                },
            },
            ChunkRecipeOp{
                .type = ChunkRecipeOp::Type::FlattenRect,
                .flattenRect = FlattenRectOp{
                    .centerM = Vec2{16.0f, 16.0f},
                    .sizeM = Vec2{2.0f, 2.0f},
                    .heightM = 1.0f,
                },
            },
        },
    };

    const ChunkRecipeResult result = ChunkRecipeExecutor::execute(spec, recipe);

    requireRecipeOk(result);
    requireValidTerrain(spec, result.terrain);
    require(result.terrain.heightM[geometry::cellIndexFor(0, 0)] == 0.5f,
            "partially out-of-bounds disc should clip to chunk cells");
    require(result.terrain.heightM[geometry::cellIndexFor(31, 31)] == 1.0f,
            "partially out-of-bounds rect should clip to chunk cells");
}

void testRejectsNegativeRadius() {
    const ChunkRecipe recipe{
        .ops = {
            ChunkRecipeOp{
                .type = ChunkRecipeOp::Type::SetHeightDisc,
                .setHeightDisc = SetHeightDiscOp{
                    .centerM = Vec2{0.0f, 0.0f},
                    .radiusM = -1.0f,
                    .heightM = 1.0f,
                },
            },
        },
    };

    const ChunkRecipeResult result = ChunkRecipeExecutor::execute(ChunkSpec{}, recipe);
    requireInvalid(result.report, "radiusM must be positive and finite");
}

void testRejectsZeroRectSize() {
    const ChunkRecipe recipe{
        .ops = {
            ChunkRecipeOp{
                .type = ChunkRecipeOp::Type::FlattenRect,
                .flattenRect = FlattenRectOp{
                    .centerM = Vec2{0.0f, 0.0f},
                    .sizeM = Vec2{0.0f, 1.0f},
                    .heightM = 1.0f,
                },
            },
        },
    };

    const ChunkRecipeResult result = ChunkRecipeExecutor::execute(ChunkSpec{}, recipe);
    requireInvalid(result.report, "sizeM must be positive and finite");
}

void testRejectsNanHeight() {
    const ChunkRecipe recipe{
        .ops = {
            ChunkRecipeOp{
                .type = ChunkRecipeOp::Type::FillHeight,
                .fillHeight = FillHeightOp{.heightM = std::numeric_limits<float>::quiet_NaN()},
            },
        },
    };

    const ChunkRecipeResult result = ChunkRecipeExecutor::execute(ChunkSpec{}, recipe);
    requireInvalid(result.report, "heightM must be finite");
}

void testRejectsUnsupportedRecipeOperation() {
    ChunkRecipe recipe;
    recipe.ops.push_back(ChunkRecipeOp{
        .type = static_cast<ChunkRecipeOp::Type>(255),
        .fillHeight = FillHeightOp{.heightM = 0.0f},
    });

    const ChunkRecipeResult result = ChunkRecipeExecutor::execute(ChunkSpec{}, recipe);
    requireInvalid(result.report, "unsupported ChunkRecipeOp::Type");
}

void testRejectsInvalidResultTerrain() {
    const ChunkRecipe recipe{
        .ops = {
            ChunkRecipeOp{
                .type = ChunkRecipeOp::Type::FillHeight,
                .fillHeight = FillHeightOp{.heightM = 0.25f},
            },
        },
    };

    const ChunkRecipeResult result = ChunkRecipeExecutor::execute(ChunkSpec{}, recipe);
    requireInvalid(result.report, "heightM must align to verticalStepM");
}

} // namespace

int main() {
    try {
        testEmptyRecipeProducesBlankValidTerrain();
        testFillHeightRecipe();
        testSetHeightDiscIsAbsolute();
        testFlattenRectOverridesEarlierDisc();
        testCutHeightDiscLowersHeightAndClampsToZMin();
        testOperationOrderIsDeterministic();
        testOutOfBoundsShapesClipSafely();
        testRejectsNegativeRadius();
        testRejectsZeroRectSize();
        testRejectsNanHeight();
        testRejectsUnsupportedRecipeOperation();
        testRejectsInvalidResultTerrain();
        return 0;
    } catch (const std::exception& error) {
        std::cerr << "FAIL: " << error.what() << '\n';
        return 1;
    }
}

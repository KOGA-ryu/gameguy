#include "ChunkTestFixtures.hpp"

#include "gameguy/chunk/ChunkBuilder.hpp"
#include "gameguy/chunk/ChunkGeometry.hpp"

#include <cstdint>
#include <exception>
#include <iostream>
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

void testMakeBlankTerrain() {
    const ChunkSpec spec;
    const ChunkTerrain terrain = ChunkBuilder::makeBlankTerrain(spec);

    requireValidTerrain(spec, terrain);
    require(terrain.heightM[0] == spec.zMin, "blank terrain should start at zMin");
    require(terrain.surfaceId[0] == static_cast<std::uint8_t>(SurfaceType::Ground),
            "blank terrain should use default ground surface");
    require(terrain.walkableMask[0] == 1U, "blank terrain should be walkable");
    require(terrain.slopeMask[0] == 0U, "blank terrain should not slope");
    require(terrain.fallEdgeMask[0] == 0U, "blank terrain should not be fall edge");
}

void testFillHeight() {
    const ChunkSpec spec;
    ChunkTerrain terrain = ChunkBuilder::makeBlankTerrain(spec);

    ChunkBuilder::fillHeight(spec, terrain, 1.5f);

    requireValidTerrain(spec, terrain);
    require(terrain.heightM[geometry::cellIndexFor(0, 0)] == 1.5f, "fillHeight should set first cell");
    require(terrain.heightM[geometry::cellIndexFor(31, 31)] == 1.5f, "fillHeight should set last cell");
    require(terrain.walkableMask[geometry::cellIndexFor(16, 16)] == 1U, "flat filled terrain should be walkable");
}

void testSetHeightDisc() {
    const ChunkSpec spec;
    ChunkTerrain terrain = ChunkBuilder::makeBlankTerrain(spec);

    ChunkBuilder::setHeightDisc(spec, terrain, SetHeightDiscOp{
        .centerM = Vec2{0.0f, 0.0f},
        .radiusM = 1.0f,
        .heightM = 1.0f,
    });

    requireValidTerrain(spec, terrain);
    require(terrain.heightM[geometry::cellIndexFor(15, 15)] == 1.0f, "disc should affect southwest center cell");
    require(terrain.heightM[geometry::cellIndexFor(16, 16)] == 1.0f, "disc should affect northeast center cell");
    require(terrain.heightM[geometry::cellIndexFor(0, 0)] == spec.zMin, "disc should not affect far corner");
    require(terrain.fallEdgeMask[geometry::cellIndexFor(16, 16)] == 1U, "1m disc edge should derive fall mask");
}

void testCutHeightDisc() {
    const ChunkSpec spec;
    ChunkTerrain terrain = ChunkBuilder::makeBlankTerrain(spec);
    ChunkBuilder::fillHeight(spec, terrain, 1.0f);

    ChunkBuilder::cutHeightDisc(spec, terrain, CutHeightDiscOp{
        .centerM = Vec2{0.0f, 0.0f},
        .radiusM = 1.0f,
        .depthM = 0.5f,
    });

    requireValidTerrain(spec, terrain);
    require(terrain.heightM[geometry::cellIndexFor(15, 15)] == 0.5f, "cut disc should lower center cell");
    require(terrain.heightM[geometry::cellIndexFor(0, 0)] == 1.0f, "cut disc should not affect far corner");

    ChunkBuilder::cutHeightDisc(spec, terrain, CutHeightDiscOp{
        .centerM = Vec2{0.0f, 0.0f},
        .radiusM = 1.0f,
        .depthM = 1.0f,
    });

    requireValidTerrain(spec, terrain);
    require(terrain.heightM[geometry::cellIndexFor(15, 15)] == spec.zMin, "cut disc should clamp to zMin");
}

void testFlattenRect() {
    const ChunkSpec spec;
    ChunkTerrain terrain = ChunkBuilder::makeBlankTerrain(spec);

    ChunkBuilder::flattenRect(spec, terrain, FlattenRectOp{
        .centerM = Vec2{0.0f, 0.0f},
        .sizeM = Vec2{2.0f, 2.0f},
        .heightM = 0.5f,
    });

    requireValidTerrain(spec, terrain);
    require(terrain.heightM[geometry::cellIndexFor(15, 15)] == 0.5f, "rect should affect center cell");
    require(terrain.heightM[geometry::cellIndexFor(16, 16)] == 0.5f, "rect should affect opposite center cell");
    require(terrain.heightM[geometry::cellIndexFor(18, 18)] == spec.zMin, "rect should not affect outside cell");
}

} // namespace

int main() {
    try {
        testMakeBlankTerrain();
        testFillHeight();
        testSetHeightDisc();
        testCutHeightDisc();
        testFlattenRect();
        return 0;
    } catch (const std::exception& error) {
        std::cerr << "FAIL: " << error.what() << '\n';
        return 1;
    }
}

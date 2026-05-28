#include "ChunkTestFixtures.hpp"

#include "gameguy/chunk/ChunkGeometry.hpp"

#include <cmath>
#include <exception>
#include <iostream>

namespace {

using namespace gameguy::chunk;
using namespace gameguy::chunk::test;

void testCellBoundsAndIndex() {
    require(geometry::cellInBounds(0, 0), "origin cell should be in bounds");
    require(geometry::cellInBounds(31, 31), "last cell should be in bounds");
    require(!geometry::cellInBounds(-1, 0), "negative x should be out of bounds");
    require(!geometry::cellInBounds(0, -1), "negative y should be out of bounds");
    require(!geometry::cellInBounds(32, 0), "x=32 should be out of bounds");
    require(!geometry::cellInBounds(0, 32), "y=32 should be out of bounds");

    require(geometry::cellIndexFor(0, 0) == 0, "origin index mismatch");
    require(geometry::cellIndexFor(1, 0) == 1, "x index mismatch");
    require(geometry::cellIndexFor(0, 1) == kChunkTerrainWidth, "y index mismatch");
    expectThrows([] { (void)geometry::cellIndexFor(kChunkTerrainWidth, 0); }, "out-of-bounds index");
}

void testOddRNeighbors() {
    const std::array<geometry::CellNeighbor, 6> even = geometry::oddRNeighborCells(16, 16);
    require(even[0] == geometry::CellNeighbor{{15, 16}, true}, "even west neighbor mismatch");
    require(even[1] == geometry::CellNeighbor{{17, 16}, true}, "even east neighbor mismatch");
    require(even[2] == geometry::CellNeighbor{{16, 15}, true}, "even northeast neighbor mismatch");
    require(even[3] == geometry::CellNeighbor{{15, 15}, true}, "even northwest neighbor mismatch");
    require(even[4] == geometry::CellNeighbor{{16, 17}, true}, "even southeast neighbor mismatch");
    require(even[5] == geometry::CellNeighbor{{15, 17}, true}, "even southwest neighbor mismatch");

    const std::array<geometry::CellNeighbor, 6> odd = geometry::oddRNeighborCells(16, 17);
    require(odd[2] == geometry::CellNeighbor{{17, 16}, true}, "odd northeast neighbor mismatch");
    require(odd[3] == geometry::CellNeighbor{{16, 16}, true}, "odd northwest neighbor mismatch");
    require(odd[4] == geometry::CellNeighbor{{17, 18}, true}, "odd southeast neighbor mismatch");
    require(odd[5] == geometry::CellNeighbor{{16, 18}, true}, "odd southwest neighbor mismatch");

    const std::array<geometry::CellNeighbor, 6> corner = geometry::oddRNeighborCells(0, 0);
    require(corner[0] == geometry::CellNeighbor{{-1, 0}, false}, "corner west invalid mismatch");
    require(corner[1] == geometry::CellNeighbor{{1, 0}, true}, "corner east valid mismatch");
    require(corner[2] == geometry::CellNeighbor{{0, -1}, false}, "corner north invalid mismatch");
    require(corner[4] == geometry::CellNeighbor{{0, 1}, true}, "corner south valid mismatch");
}

void testMaxNeighborHeightDelta() {
    ChunkTerrain terrain = makeFlatTerrain();
    terrain.heightM[geometry::cellIndexFor(16, 16)] = 2.0f;
    for (std::size_t index : centerAndNeighbors()) {
        terrain.heightM[index] = 2.0f;
    }
    terrain.heightM[geometry::cellIndexFor(15, 16)] = 0.75f;
    terrain.heightM[geometry::cellIndexFor(17, 16)] = 3.5f;

    require(std::fabs(geometry::maxNeighborHeightDelta(terrain, 16, 16) - 1.5f) < 0.0001f,
            "max neighbor height delta mismatch");
}

void testWorldBoundsAndFootprint() {
    const ChunkSpec spec;
    require(geometry::worldPositionInsideChunkBounds(spec, Vec3{0.0f, 0.0f, 1.0f}),
            "center position should be in bounds");
    require(!geometry::worldPositionInsideChunkBounds(spec, Vec3{17.0f, 0.0f, 1.0f}),
            "x outside position should be out of bounds");

    BlueprintObject object{
        .id = 1,
        .type = BlueprintObjectType::Wall,
        .positionM = Vec3{0.0f, 0.0f, 1.0f},
        .sizeM = Vec3{4.0f, 2.0f, 2.0f},
        .rotationDeg = 90.0f,
        .assetId = 1,
        .anchorId = kNoAnchorId,
    };
    require(geometry::conservativeFootprintInsideChunkBounds(spec, object),
            "centered footprint should be in bounds");

    object.positionM.x = 15.5f;
    require(!geometry::conservativeFootprintInsideChunkBounds(spec, object),
            "overhanging footprint should be out of bounds");
}

void testRotationNormalization() {
    require(std::fabs(geometry::normalizeRotationDeg(0.0f) - 0.0f) < 0.0001f, "0 deg normalize mismatch");
    require(std::fabs(geometry::normalizeRotationDeg(360.0f) - 0.0f) < 0.0001f, "360 deg normalize mismatch");
    require(std::fabs(geometry::normalizeRotationDeg(450.0f) - 90.0f) < 0.0001f, "450 deg normalize mismatch");
    require(std::fabs(geometry::normalizeRotationDeg(-90.0f) - 270.0f) < 0.0001f, "-90 deg normalize mismatch");
}

} // namespace

int main() {
    try {
        testCellBoundsAndIndex();
        testOddRNeighbors();
        testMaxNeighborHeightDelta();
        testWorldBoundsAndFootprint();
        testRotationNormalization();
        return 0;
    } catch (const std::exception& error) {
        std::cerr << "FAIL: " << error.what() << '\n';
        return 1;
    }
}

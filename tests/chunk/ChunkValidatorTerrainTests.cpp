#include "ChunkTestFixtures.hpp"

#include <cstdint>
#include <exception>
#include <iostream>

namespace {

using namespace gameguy::chunk;
using namespace gameguy::chunk::test;

void testBoundaryDeltas() {
    ChunkSpec spec;

    require(ChunkValidator::validateTerrain(spec, makeDeltaTerrain(spec, 0.5f)).ok(), "0.5m delta should walk");
    require(ChunkValidator::validateTerrain(spec, makeDeltaTerrain(spec, 1.0f)).ok(),
            "1.0m delta should be slope and fall edge");

    spec.verticalStepM = 0.01f;
    require(ChunkValidator::validateTerrain(spec, makeDeltaTerrain(spec, 1.01f)).ok(),
            "1.01m delta should be fall edge only");
}

void testVerticalStepAlignment() {
    ChunkTerrain terrain = makeFlatTerrain();
    terrain.heightM[cellIndex(kCenterX, kCenterY)] = 0.25f;

    requireInvalid(ChunkValidator::validateTerrain(ChunkSpec{}, terrain), "heightM must align to verticalStepM");
}

void testSurfaceIds() {
    ChunkTerrain terrain = makeFlatTerrain();
    terrain.surfaceId[cellIndex(kCenterX, kCenterY)] = static_cast<std::uint8_t>(SurfaceType::Unset);

    requireInvalid(ChunkValidator::validateTerrain(ChunkSpec{}, terrain), "surfaceId must map");
}

void testMaskDerivation() {
    ChunkTerrain terrain = makeDeltaTerrain(ChunkSpec{}, 1.0f);
    terrain.fallEdgeMask[cellIndex(kCenterX, kCenterY)] = 0U;

    requireInvalid(ChunkValidator::validateTerrain(ChunkSpec{}, terrain), "fallEdgeMask is 0 but expected 1");
}

} // namespace

int main() {
    try {
        testBoundaryDeltas();
        testVerticalStepAlignment();
        testSurfaceIds();
        testMaskDerivation();
        return 0;
    } catch (const std::exception& error) {
        std::cerr << "FAIL: " << error.what() << '\n';
        return 1;
    }
}

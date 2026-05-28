#include "ChunkTestFixtures.hpp"

#include <exception>
#include <iostream>

namespace {

using namespace gameguy::chunk;
using namespace gameguy::chunk::test;

void testDefaultSpecPasses() {
    require(ChunkValidator::validateSpec(ChunkSpec{}).ok(), "default ChunkSpec should be valid");
}

void testSpecRejectsBadDimensions() {
    ChunkSpec spec;
    spec.width = 31;

    requireInvalid(ChunkValidator::validateSpec(spec), "ChunkTerrain is fixed at 32x32");
}

void testSpecRejectsBadHexMetric() {
    ChunkSpec spec;
    spec.hexRadiusM = 0.75f;

    requireInvalid(ChunkValidator::validateSpec(spec), "hexRadiusM must match cellSizeM");
}

void testSpecRejectsBadThresholdOrdering() {
    ChunkSpec spec;
    spec.walkableDeltaMaxM = 2.0f;
    spec.slopeDeltaMaxM = 1.0f;

    requireInvalid(ChunkValidator::validateSpec(spec), "walkableDeltaMaxM must not exceed slopeDeltaMaxM");
}

} // namespace

int main() {
    try {
        testDefaultSpecPasses();
        testSpecRejectsBadDimensions();
        testSpecRejectsBadHexMetric();
        testSpecRejectsBadThresholdOrdering();
        return 0;
    } catch (const std::exception& error) {
        std::cerr << "FAIL: " << error.what() << '\n';
        return 1;
    }
}

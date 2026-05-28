#include "ChunkTestFixtures.hpp"

#include <exception>
#include <iostream>
#include <vector>

namespace {

using namespace gameguy::chunk;
using namespace gameguy::chunk::test;

void testValidBlueprintPasses() {
    require(ChunkValidator::validateBlueprint(ChunkSpec{}, makeObjects()).ok(), "default test blueprint should pass");
}

void testFootprintBounds() {
    std::vector<BlueprintObject> objects = makeObjects();
    objects[0].positionM.x = 15.9f;
    objects[0].sizeM.x = 2.0f;

    requireInvalid(ChunkValidator::validateBlueprint(ChunkSpec{}, objects), "object footprint is outside chunk bounds");
}

void testAssetIdRequired() {
    std::vector<BlueprintObject> objects = makeObjects();
    objects[0].assetId = 0;

    requireInvalid(ChunkValidator::validateBlueprint(ChunkSpec{}, objects), "assetId must be non-zero");
}

void testDoorRequiresAnchor() {
    std::vector<BlueprintObject> objects = makeObjects();
    objects.push_back(BlueprintObject{
        .id = 3,
        .type = BlueprintObjectType::Door,
        .positionM = Vec3{-4.0f, 0.0f, 1.0f},
        .sizeM = Vec3{1.0f, 0.25f, 2.0f},
        .rotationDeg = 0.0f,
        .assetId = 1003,
        .anchorId = kNoAnchorId,
    });

    requireInvalid(ChunkValidator::validateBlueprint(ChunkSpec{}, objects), "door and window objects must reference");
}

void testAnchorMustResolve() {
    std::vector<BlueprintObject> objects = makeObjects();
    objects[1].anchorId = 999;

    requireInvalid(ChunkValidator::validateBlueprint(ChunkSpec{}, objects), "anchorId must reference an object");
}

void testAnchorMustNotReferenceSelf() {
    std::vector<BlueprintObject> objects = makeObjects();
    objects[1].anchorId = objects[1].id;

    requireInvalid(ChunkValidator::validateBlueprint(ChunkSpec{}, objects), "anchorId must not reference itself");
}

} // namespace

int main() {
    try {
        testValidBlueprintPasses();
        testFootprintBounds();
        testAssetIdRequired();
        testDoorRequiresAnchor();
        testAnchorMustResolve();
        testAnchorMustNotReferenceSelf();
        return 0;
    } catch (const std::exception& error) {
        std::cerr << "FAIL: " << error.what() << '\n';
        return 1;
    }
}

#include "gameguy/chunk/ChunkValidator.hpp"

#include "gameguy/chunk/ChunkGeometry.hpp"

#include <algorithm>
#include <array>
#include <cmath>
#include <sstream>
#include <unordered_set>

namespace gameguy::chunk {
namespace {

struct ExpectedMasks {
    std::uint8_t walkable = 0;
    std::uint8_t slope = 0;
    std::uint8_t fallEdge = 0;
};

struct SpecRule {
    bool valid = true;
    ValidationSeverity severity = ValidationSeverity::Error;
    const char* message = "";
};

struct ObjectRule {
    bool valid = true;
    const char* message = "";
};

struct MaskRule {
    const char* name = "";
    std::uint8_t actual = 0;
    std::uint8_t expected = 0;
};

[[nodiscard]] bool finite(float value) {
    return std::isfinite(value);
}

[[nodiscard]] bool positiveFinite(float value) {
    return finite(value) && value > 0.0f;
}

[[nodiscard]] bool nonNegativeFinite(float value) {
    return finite(value) && value >= 0.0f;
}

[[nodiscard]] bool ordered(float min, float max) {
    return finite(min) && finite(max) && min < max;
}

[[nodiscard]] bool finiteVec3(const Vec3& value) {
    return finite(value.x) && finite(value.y) && finite(value.z);
}

[[nodiscard]] bool positiveVec3(const Vec3& value) {
    return positiveFinite(value.x) && positiveFinite(value.y) && positiveFinite(value.z);
}

[[nodiscard]] bool knownSurface(std::uint8_t surfaceId) {
    return surfaceId != static_cast<std::uint8_t>(SurfaceType::Unset) && surfaceId <= kSurfaceTypeMax;
}

[[nodiscard]] bool maskIsBoolean(std::uint8_t value) {
    return value == 0 || value == 1;
}

[[nodiscard]] std::uint8_t maskValue(bool value) {
    return value ? std::uint8_t{1} : std::uint8_t{0};
}

[[nodiscard]] bool sameTerrainDimensions(const ChunkSpec& spec) {
    return spec.width == kChunkTerrainWidth && spec.height == kChunkTerrainHeight;
}

[[nodiscard]] bool hexRadiusMatchesCellPitch(const ChunkSpec& spec) {
    constexpr float kTolerance = 0.001f;
    if (!positiveFinite(spec.cellSizeM) || !positiveFinite(spec.hexRadiusM)) {
        return true;
    }

    return std::fabs(spec.hexRadiusM - spec.cellSizeM) <= kTolerance;
}

[[nodiscard]] bool spanMatchesGrid(float min, float max, std::uint32_t cells, float cellSizeM) {
    constexpr float kTolerance = 0.001f;
    return std::fabs((max - min) - (static_cast<float>(cells) * cellSizeM)) <= kTolerance;
}

[[nodiscard]] bool heightAlignsToVerticalStep(const ChunkSpec& spec, float height) {
    constexpr float kStepTolerance = 0.0001f;
    const float steps = (height - spec.zMin) / spec.verticalStepM;
    return std::fabs(steps - std::round(steps)) <= kStepTolerance;
}

[[nodiscard]] bool objectRequiresAnchor(BlueprintObjectType type) {
    return type == BlueprintObjectType::Door || type == BlueprintObjectType::Window;
}

[[nodiscard]] std::string mismatchMessage(const char* name, std::uint8_t actual, std::uint8_t expected) {
    std::ostringstream out;
    out << name << " is " << static_cast<int>(actual) << " but expected " << static_cast<int>(expected);
    return out.str();
}

void applySpecRule(ValidationReport& report, const SpecRule& rule) {
    if (rule.valid) {
        return;
    }

    if (rule.severity == ValidationSeverity::Error) {
        report.addError(rule.message);
        return;
    }

    report.addWarning(rule.message);
}

void applyCellRule(ValidationReport& report, std::uint32_t x, std::uint32_t y, bool valid, std::string message) {
    if (!valid) {
        report.addCellError(x, y, std::move(message));
    }
}

void applyObjectRule(ValidationReport& report, std::uint32_t objectId, const ObjectRule& rule) {
    if (!rule.valid) {
        report.addObjectError(objectId, rule.message);
    }
}

void applyObjectRules(ValidationReport& report, const BlueprintObject& object,
                      const std::array<ObjectRule, 10>& rules) {
    for (const ObjectRule& rule : rules) {
        applyObjectRule(report, object.id, rule);
    }
}

void validateObjectId(ValidationReport& report, const BlueprintObject& object,
                      std::unordered_set<std::uint32_t>& seenIds) {
    if (object.id == 0) {
        report.addObjectError(object.id, "id must be non-zero");
        return;
    }

    applyObjectRule(report, object.id, {seenIds.insert(object.id).second, "id must be unique"});
}

[[nodiscard]] ExpectedMasks expectedMasksForCell(const ChunkSpec& spec, const ChunkTerrain& terrain,
                                                 std::uint32_t x, std::uint32_t y) {
    const float maxDelta = geometry::maxNeighborHeightDelta(terrain, x, y);

    return ExpectedMasks{
        .walkable = maskValue(maxDelta <= spec.walkableDeltaMaxM),
        .slope = maskValue(maxDelta > spec.walkableDeltaMaxM && maxDelta <= spec.slopeDeltaMaxM),
        .fallEdge = maskValue(maxDelta >= spec.fallThresholdM),
    };
}

void validateTerrainCell(ValidationReport& report, const ChunkSpec& spec, const ChunkTerrain& terrain,
                         std::uint32_t x, std::uint32_t y) {
    const std::size_t index = geometry::cellIndexFor(x, y);
    const float height = terrain.heightM[index];

    applyCellRule(report, x, y, finite(height), "heightM must be finite");
    if (!finite(height)) {
        return;
    }

    applyCellRule(report, x, y, height >= spec.zMin && height <= spec.zMax, "heightM is outside z bounds");
    applyCellRule(report, x, y, heightAlignsToVerticalStep(spec, height), "heightM must align to verticalStepM");
    applyCellRule(report, x, y, knownSurface(terrain.surfaceId[index]),
                  "surfaceId must map to a known nonzero SurfaceType");

    const std::array<MaskRule, 3> actualMasks{{
        {"walkableMask", terrain.walkableMask[index], 0},
        {"slopeMask", terrain.slopeMask[index], 0},
        {"fallEdgeMask", terrain.fallEdgeMask[index], 0},
    }};

    bool masksAreBoolean = true;
    for (const MaskRule& mask : actualMasks) {
        const bool valid = maskIsBoolean(mask.actual);
        masksAreBoolean = masksAreBoolean && valid;
        applyCellRule(report, x, y, valid, std::string(mask.name) + " must be 0 or 1");
    }

    if (!masksAreBoolean) {
        return;
    }

    const ExpectedMasks expected = expectedMasksForCell(spec, terrain, x, y);
    const std::array<MaskRule, 3> expectedMasks{{
        {"walkableMask", terrain.walkableMask[index], expected.walkable},
        {"slopeMask", terrain.slopeMask[index], expected.slope},
        {"fallEdgeMask", terrain.fallEdgeMask[index], expected.fallEdge},
    }};

    for (const MaskRule& mask : expectedMasks) {
        applyCellRule(report, x, y, mask.actual == mask.expected,
                      mismatchMessage(mask.name, mask.actual, mask.expected));
    }
}

[[nodiscard]] ValidationReport validateTerrainOnly(const ChunkSpec& spec, const ChunkTerrain& terrain) {
    ValidationReport report;

    for (std::uint32_t y = 0; y < kChunkTerrainHeight; ++y) {
        for (std::uint32_t x = 0; x < kChunkTerrainWidth; ++x) {
            validateTerrainCell(report, spec, terrain, x, y);
        }
    }

    return report;
}

[[nodiscard]] ValidationReport validateBlueprintOnly(const ChunkSpec& spec,
                                                     const std::vector<BlueprintObject>& objects) {
    ValidationReport report;
    std::unordered_set<std::uint32_t> seenIds;
    std::unordered_set<std::uint32_t> objectIds;

    for (const BlueprintObject& object : objects) {
        objectIds.insert(object.id);
    }

    for (const BlueprintObject& object : objects) {
        validateObjectId(report, object, seenIds);
        applyObjectRules(report, object, {{
            {static_cast<std::uint16_t>(object.type) <= kBlueprintObjectTypeMax,
             "type is outside BlueprintObjectType"},
            {finiteVec3(object.positionM), "positionM must be finite"},
            {positiveVec3(object.sizeM), "sizeM must be positive and finite"},
            {finite(object.rotationDeg), "rotationDeg must be finite"},
            {object.assetId != 0, "assetId must be non-zero"},
            {object.anchorId == kNoAnchorId || object.anchorId != object.id, "anchorId must not reference itself"},
            {!objectRequiresAnchor(object.type) || object.anchorId != kNoAnchorId,
             "door and window objects must reference an anchorId"},
            {object.anchorId == kNoAnchorId || objectIds.contains(object.anchorId),
             "anchorId must reference an object in the chunk"},
            {!finiteVec3(object.positionM) || geometry::worldPositionInsideChunkBounds(spec, object.positionM),
             "positionM is outside chunk bounds"},
            {!finiteVec3(object.positionM) || !positiveVec3(object.sizeM) || !finite(object.rotationDeg) ||
                 geometry::conservativeFootprintInsideChunkBounds(spec, object),
             "object footprint is outside chunk bounds"},
        }});
    }

    return report;
}

} // namespace

void ValidationReport::addIssue(ValidationIssue issue) {
    issues_.push_back(std::move(issue));
}

void ValidationReport::addError(std::string message) {
    addIssue({ValidationSeverity::Error, std::move(message)});
}

void ValidationReport::addWarning(std::string message) {
    addIssue({ValidationSeverity::Warning, std::move(message)});
}

void ValidationReport::addCellError(std::uint32_t x, std::uint32_t y, std::string message) {
    addIssue({ValidationSeverity::Error, std::move(message), x, y});
}

void ValidationReport::addObjectError(std::uint32_t objectId, std::string message) {
    addIssue({ValidationSeverity::Error, std::move(message), kNoCellCoordinate, kNoCellCoordinate, objectId});
}

void ValidationReport::append(const ValidationReport& other) {
    issues_.insert(issues_.end(), other.issues_.begin(), other.issues_.end());
}

bool ValidationReport::ok() const {
    return std::none_of(issues_.begin(), issues_.end(), [](const ValidationIssue& issue) {
        return issue.severity == ValidationSeverity::Error;
    });
}

bool ValidationReport::hasIssues() const {
    return !issues_.empty();
}

const std::vector<ValidationIssue>& ValidationReport::issues() const {
    return issues_;
}

std::string ValidationReport::toText() const {
    if (issues_.empty()) {
        return "PASS: chunk validation passed\n";
    }

    std::ostringstream out;
    out << (ok() ? "PASS" : "FAIL") << ": " << issues_.size() << " validation issue(s)\n";

    for (const ValidationIssue& issue : issues_) {
        out << (issue.severity == ValidationSeverity::Error ? "ERROR" : "WARN");
        if (issue.cellX != kNoCellCoordinate && issue.cellY != kNoCellCoordinate) {
            out << " cell(" << issue.cellX << "," << issue.cellY << ")";
        }
        if (issue.objectId != kNoObjectId) {
            out << " object(" << issue.objectId << ")";
        }
        out << ": " << issue.message << '\n';
    }

    return out.str();
}

ValidationReport ChunkValidator::validateSpec(const ChunkSpec& spec) {
    ValidationReport report;

    const std::array<SpecRule, 12> rules{{
        {ordered(spec.xMin, spec.xMax), ValidationSeverity::Error, "x bounds must be finite and ordered"},
        {ordered(spec.yMin, spec.yMax), ValidationSeverity::Error, "y bounds must be finite and ordered"},
        {ordered(spec.zMin, spec.zMax), ValidationSeverity::Error, "z bounds must be finite and ordered"},
        {positiveFinite(spec.cellSizeM), ValidationSeverity::Error, "cellSizeM must be positive and finite"},
        {positiveFinite(spec.hexRadiusM), ValidationSeverity::Error, "hexRadiusM must be positive and finite"},
        {hexRadiusMatchesCellPitch(spec), ValidationSeverity::Error,
         "hexRadiusM must match cellSizeM for the v0 dense odd-r grid convention"},
        {positiveFinite(spec.verticalStepM), ValidationSeverity::Error, "verticalStepM must be positive and finite"},
        {sameTerrainDimensions(spec), ValidationSeverity::Error,
         "ChunkTerrain is fixed at 32x32; spec width and height must match"},
        {nonNegativeFinite(spec.walkableDeltaMaxM), ValidationSeverity::Error,
         "walkableDeltaMaxM must be non-negative and finite"},
        {nonNegativeFinite(spec.slopeDeltaMaxM), ValidationSeverity::Error,
         "slopeDeltaMaxM must be non-negative and finite"},
        {nonNegativeFinite(spec.fallThresholdM), ValidationSeverity::Error,
         "fallThresholdM must be non-negative and finite"},
        {!finite(spec.walkableDeltaMaxM) || !finite(spec.slopeDeltaMaxM) ||
             spec.walkableDeltaMaxM <= spec.slopeDeltaMaxM,
         ValidationSeverity::Error, "walkableDeltaMaxM must not exceed slopeDeltaMaxM"},
    }};

    for (const SpecRule& rule : rules) {
        applySpecRule(report, rule);
    }

    const bool canCheckGridSpan = positiveFinite(spec.cellSizeM) && sameTerrainDimensions(spec);
    const std::array<SpecRule, 2> spanWarnings{{
        {!canCheckGridSpan || !ordered(spec.xMin, spec.xMax) ||
             spanMatchesGrid(spec.xMin, spec.xMax, spec.width, spec.cellSizeM),
         ValidationSeverity::Warning, "x span does not match width * cellSizeM"},
        {!canCheckGridSpan || !ordered(spec.yMin, spec.yMax) ||
             spanMatchesGrid(spec.yMin, spec.yMax, spec.height, spec.cellSizeM),
         ValidationSeverity::Warning, "y span does not match height * cellSizeM"},
    }};

    for (const SpecRule& rule : spanWarnings) {
        applySpecRule(report, rule);
    }

    return report;
}

ValidationReport ChunkValidator::validateTerrain(const ChunkSpec& spec, const ChunkTerrain& terrain) {
    ValidationReport report = validateSpec(spec);

    if (!report.ok()) {
        return report;
    }

    report.append(validateTerrainOnly(spec, terrain));
    return report;
}

ValidationReport ChunkValidator::validateBlueprint(
    const ChunkSpec& spec,
    const std::vector<BlueprintObject>& objects) {
    ValidationReport report = validateSpec(spec);

    if (!report.ok()) {
        return report;
    }

    report.append(validateBlueprintOnly(spec, objects));
    return report;
}

ValidationReport ChunkValidator::validateChunk(
    const ChunkSpec& spec,
    const ChunkTerrain& terrain,
    const std::vector<BlueprintObject>& objects) {
    ValidationReport report = validateSpec(spec);
    if (!report.ok()) {
        return report;
    }

    report.append(validateTerrainOnly(spec, terrain));
    report.append(validateBlueprintOnly(spec, objects));
    return report;
}

} // namespace gameguy::chunk

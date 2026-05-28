#pragma once

#include "gameguy/chunk/ChunkTypes.hpp"

#include <cstdint>
#include <string>
#include <vector>

namespace gameguy::chunk {

inline constexpr std::uint32_t kNoCellCoordinate = UINT32_MAX;
inline constexpr std::uint32_t kNoObjectId = UINT32_MAX;

enum class ValidationSeverity {
    Error,
    Warning
};

struct ValidationIssue {
    ValidationSeverity severity = ValidationSeverity::Error;
    std::string message;
    std::uint32_t cellX = kNoCellCoordinate;
    std::uint32_t cellY = kNoCellCoordinate;
    std::uint32_t objectId = kNoObjectId;
};

class ValidationReport {
public:
    void addIssue(ValidationIssue issue);
    void addError(std::string message);
    void addWarning(std::string message);
    void addCellError(std::uint32_t x, std::uint32_t y, std::string message);
    void addObjectError(std::uint32_t objectId, std::string message);
    void append(const ValidationReport& other);

    [[nodiscard]] bool ok() const;
    [[nodiscard]] bool hasIssues() const;
    [[nodiscard]] const std::vector<ValidationIssue>& issues() const;
    [[nodiscard]] std::string toText() const;

private:
    std::vector<ValidationIssue> issues_;
};

class ChunkValidator {
public:
    [[nodiscard]] static ValidationReport validateSpec(const ChunkSpec& spec);
    [[nodiscard]] static ValidationReport validateTerrain(const ChunkSpec& spec, const ChunkTerrain& terrain);
    [[nodiscard]] static ValidationReport validateBlueprint(
        const ChunkSpec& spec,
        const std::vector<BlueprintObject>& objects);
    [[nodiscard]] static ValidationReport validateChunk(
        const ChunkSpec& spec,
        const ChunkTerrain& terrain,
        const std::vector<BlueprintObject>& objects);
};

} // namespace gameguy::chunk

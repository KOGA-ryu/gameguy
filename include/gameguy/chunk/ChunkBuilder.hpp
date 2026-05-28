#pragma once

#include "gameguy/chunk/ChunkTypes.hpp"

namespace gameguy::chunk {

struct Vec2 {
    float x = 0.0f;
    float y = 0.0f;

    friend constexpr bool operator==(const Vec2&, const Vec2&) = default;
};

struct FillHeightOp {
    float heightM = 0.0f;
};

struct SetHeightDiscOp {
    Vec2 centerM{};
    float radiusM = 1.0f;
    float heightM = 0.0f;
};

struct FlattenRectOp {
    Vec2 centerM{};
    Vec2 sizeM{1.0f, 1.0f};
    float heightM = 0.0f;
};

struct CutHeightDiscOp {
    Vec2 centerM{};
    float radiusM = 1.0f;
    float depthM = 1.0f;
};

class ChunkBuilder {
public:
    [[nodiscard]] static ChunkTerrain makeBlankTerrain(const ChunkSpec& spec);

    // No-mask terrain edit primitives. Callers must prevalidate ops against the same
    // finite/positive/z-bound rules used by ChunkRecipeExecutor, then call deriveMasks().
    static void fillHeightRaw(const ChunkSpec& spec, ChunkTerrain& terrain, float heightM);
    static void setHeightDiscRaw(const ChunkSpec& spec, ChunkTerrain& terrain, const SetHeightDiscOp& op);
    static void flattenRectRaw(const ChunkSpec& spec, ChunkTerrain& terrain, const FlattenRectOp& op);
    static void cutHeightDiscRaw(const ChunkSpec& spec, ChunkTerrain& terrain, const CutHeightDiscOp& op);

    static void fillHeight(const ChunkSpec& spec, ChunkTerrain& terrain, float heightM);
    static void setHeightDisc(const ChunkSpec& spec, ChunkTerrain& terrain, const SetHeightDiscOp& op);
    static void flattenRect(const ChunkSpec& spec, ChunkTerrain& terrain, const FlattenRectOp& op);
    static void cutHeightDisc(const ChunkSpec& spec, ChunkTerrain& terrain, const CutHeightDiscOp& op);
    static void deriveMasks(const ChunkSpec& spec, ChunkTerrain& terrain);
};

} // namespace gameguy::chunk

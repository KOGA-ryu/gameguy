#pragma once

#include "gameguy/chunk/ChunkTypes.hpp"

#include <iosfwd>

namespace gameguy::chunk {

enum class ChunkPreviewMode {
    Height,
    Masks
};

void writeHeightPreview(std::ostream& out, const ChunkTerrain& terrain);
void writeMasksPreview(std::ostream& out, const ChunkTerrain& terrain);
void writePreview(std::ostream& out, const ChunkTerrain& terrain, ChunkPreviewMode mode);

} // namespace gameguy::chunk

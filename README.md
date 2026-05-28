# gameguy

Clean Linux production workspace for the architecture, map, asset, terrain, and pathway generation engine.

This repo separates authored source, contracts, generated outputs, proof renders, receipts, and Dex workflow control files.

Generated outputs are disposable unless promoted by receipt.

## Repo Law

```text
source goes in source lanes
authored data goes in data lanes
generated outputs go in outputs/
proof renders go in proofs/
receipts describe output ownership
workers do not invent folder paths
```

## Current Status

This repo is a clean seed. It should receive selected source/contracts/data/workflow from the Mac prototype repo, not a full copy of the prototype repo.

## First Migration Rule

Do not copy old generated output folders by default. Copy source and authoring lanes first, then regenerate outputs on Linux.

## C++ Chunk Authority

C++ structs own runtime truth. Text files are only for human-authored recipes/config. Dense terrain, blueprint placement, and cooked runtime chunks use binary files.

Public chunk contracts live under `include/gameguy/chunk/`:

```text
ChunkSpec
ChunkTerrain
BlueprintObject
ChunkGeometry
ChunkBuilder
ChunkRecipe
ChunkValidator
ChunkBinaryWriter
ChunkBinaryReader
```

Implementation, tests, tools, and docs are intentionally narrow:

```text
include/gameguy/chunk/
src/chunk/
tests/chunk/
tools/chunk_make_blank/
tools/chunk_validate/
tools/chunk_inspect/
docs/chunk/
```

Repo expansion rule:

```text
No new top-level folders without approval.
No editor folder yet.
No renderer folder yet.
No gameplay folder yet.
No asset pipeline folder yet.
All chunk work must land under include/gameguy/chunk, src/chunk, tests/chunk, tools/chunk_*, or docs/chunk.
```

Current v0 validation rules:

```text
terrain is fixed at 32x32 cells
surfaceId must map to a known nonzero SurfaceType
heightM must be finite, within z bounds, and aligned to verticalStepM
walkable/slope/fall masks are derived from odd-r hex neighbors
hexRadiusM must match cellSizeM until a richer hex metric model exists
ChunkBuilder creates terrain only; it does not place blueprint objects
ChunkRecipe is an ordered C++ terrain operation list; it has no parser and no JSON contract
ChunkRecipe uses world-meter coordinates and separates absolute SetHeightDisc from zMin-clamped CutHeightDisc
ChunkRecipe derives masks once after ordered ops, then validates terrain before promotion
BlueprintObject ids are unique and nonzero
assetId is required
anchorId is either zero or references another object in the same chunk
doors and windows require an anchor
object origin and rotated AABB footprint must stay inside chunk bounds
binary blueprint object count is capped per chunk
```

Expected chunk file layout:

```text
chunks/chunk_0_0/
  chunk_spec.jsonc
  elevation_recipe.jsonc
  terrain.bin
  blueprint.bin
  validation_report.txt
  chunk_runtime.bin
```

Build and test:

```text
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
```

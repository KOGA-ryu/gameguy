# Codex Thread Work Archive - 2026-05-27

This note records the work completed in this thread for the `gameguy` repo.

## Git Setup

- Set the repo remote to SSH:

```text
origin git@github.com:KOGA-ryu/gameguy.git
```

## Committed Work

Created and committed the first chunk contract spine:

```text
e26d2dc Add chunk contract spine
```

That slice established the C++ chunk foundation:

- `ChunkTypes.hpp` for fixed chunk memory layout.
- `ChunkGeometry.hpp/.cpp` for cell bounds, indexes, odd-r hex neighbors, neighbor height deltas, footprint bounds, and rotation normalization.
- `ChunkValidator.hpp/.cpp` for spec, terrain, blueprint, and full chunk validation.
- `ChunkBinary.hpp/.cpp` for binary terrain, blueprint, and runtime chunk persistence.
- CMake wiring for the core library, tests, and command-line tools.
- Chunk tools:
  - `gameguy_chunk_make_blank`
  - `gameguy_chunk_validate`
  - `gameguy_chunk_inspect`
- Chunk docs:
  - `chunk_contract_v0.md`
  - `binary_format_v0.md`
  - `validation_rules_v0.md`
  - `roadmap.md`

Verification at that point passed:

```text
ctest --test-dir build --output-on-failure
5/5 tests passed
```

After that commit, tracked legacy/data deletions were restored when requested.

## Staged Current Work

Added `ChunkBuilder` v0 as the terrain construction primitive layer:

- Added `include/gameguy/chunk/ChunkBuilder.hpp`.
- Added `src/chunk/ChunkBuilder.cpp`.
- Added `tests/chunk/ChunkBuilderTests.cpp`.
- Added terrain-only operations:
  - `FillHeightOp`
  - `SetHeightDiscOp`
  - `FlattenRectOp`
  - `CutHeightDiscOp`
- Added builder functions:
  - `makeBlankTerrain`
  - `fillHeight`
  - `setHeightDisc`
  - `flattenRect`
  - `cutHeightDisc`
  - `deriveMasks`
- Added raw no-mask primitives for prevalidated recipe execution.
- Documented raw functions as unchecked/no-mask primitives used by `ChunkRecipeExecutor`.
- Removed the duplicate `TerrainBuildOp` command-list path so `ChunkRecipeOp` is the single ordered command-list abstraction.

Added `ChunkRecipe` v0 as the terrain-only recipe layer:

- Added `include/gameguy/chunk/ChunkRecipe.hpp`.
- Added `src/chunk/ChunkRecipe.cpp`.
- Added `tests/chunk/ChunkRecipeTests.cpp`.
- Defined an ordered C++ terrain command list.
- Supported:
  - `FillHeight`
  - `SetHeightDisc`
  - `FlattenRect`
  - `CutHeightDisc`
- Kept world-meter authored coordinates.
- Separated absolute set behavior from subtractive cut behavior.
- Made `ChunkRecipeExecutor::execute` return `ChunkRecipeResult`.
- Recipe execution now:
  - starts from blank terrain,
  - validates recipe ops,
  - applies raw builder ops in order,
  - derives masks once at the end,
  - validates terrain before returning.
- Kept `buildTerrain()` as a throwing compatibility wrapper.

Updated tests:

- Builder tests now cover blank terrain, fill, set disc, cut disc, and flatten rect.
- Recipe tests now cover:
  - empty recipe produces valid blank terrain,
  - fill height,
  - `SetHeightDisc` is absolute,
  - rect overrides earlier disc,
  - `CutHeightDisc` lowers terrain,
  - deterministic operation order,
  - out-of-bounds shapes clip safely,
  - invalid negative radius,
  - invalid zero rect size,
  - unsupported op type,
  - invalid output terrain.
- Fixed `ChunkBuilderTests.cpp` to include `<stdexcept>`.

Updated repo docs and hygiene:

- Updated `README.md` with `ChunkBuilder` and `ChunkRecipe` contract notes.
- Updated `docs/chunk/chunk_contract_v0.md` with builder/recipe scope.
- Updated `.gitignore` for:

```text
.directory
.idea/
*.diff
```

- Removed local review noise from tracking and disk:
  - `.idea`
  - `.directory`
  - `main.cpp`
  - `codex.diff`
  - `codex_full.diff`

## Current Verification

The current staged builder/recipe slice was verified with:

```text
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
```

Result:

```text
7/7 tests passed
```

## Current Status Summary

As of this note, the staged repo work is:

```text
M  .gitignore
M  CMakeLists.txt
M  README.md
M  docs/chunk/chunk_contract_v0.md
A  include/gameguy/chunk/ChunkBuilder.hpp
A  include/gameguy/chunk/ChunkRecipe.hpp
A  src/chunk/ChunkBuilder.cpp
A  src/chunk/ChunkRecipe.cpp
A  tests/chunk/ChunkBuilderTests.cpp
A  tests/chunk/ChunkRecipeTests.cpp
```

This work keeps the current project boundaries:

```text
No JSON parsing.
No editor.
No renderer.
No procedural generator goals.
No blueprint object placement.
No sockets, roads, buildings, or object systems.
```

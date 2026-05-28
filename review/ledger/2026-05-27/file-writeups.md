# 2026-05-27 File Write-Ups

Session metadata:

```text
codex_thread_id: 019e6bb2-8856-7cb1-a7d8-7a13c64821b3
```

This ledger explains the files created or materially changed during the chunk contract, builder, and recipe work.

## Build Wiring

### `CMakeLists.txt`

Defines the C++20 project, builds the `gameguy_core` static library, wires public include paths, enables warnings, registers all chunk tests, and builds the chunk command-line tools. This is the central build contract for the current C++ chunk spine.

It currently includes source files for binary persistence, geometry, validation, builder, and recipe execution. It also creates test targets for validator, binary, geometry, builder, and recipe behavior.

## Chunk Docs

### `docs/chunk/binary_format_v0.md`

Documents the v0 binary persistence contract. It explains that chunk data is serialized with explicit little-endian writes instead of dumping raw C++ structs, which avoids padding and ABI problems.

It records the purpose of the magic headers, version checks, fixed terrain dimensions, terrain payloads, blueprint payloads, runtime chunk payloads, object-count caps, and trailing-byte rejection.

### `docs/chunk/chunk_contract_v0.md`

Describes the public chunk contract at a high level. It lists the public headers, implementation locations, test locations, tool locations, v0 scope, and v0 out-of-scope boundaries.

It now includes the builder and recipe layers: terrain-only builder operations, ordered C++ recipes, world-meter coordinates, `SetHeightDisc`, `CutHeightDisc`, and the rule that masks are derived after ordered recipe execution.

### `docs/chunk/validation_rules_v0.md`

Documents the validation rules enforced by `ChunkValidator`. It explains the expected checks for specs, terrain, blueprint objects, masks, surface IDs, z bounds, vertical-step alignment, threshold ordering, object IDs, anchors, asset IDs, and footprint bounds.

This file is the human-readable companion to the validator code, so review can compare the code against the intended contract.

## Public Chunk Headers

### `include/gameguy/chunk/ChunkTypes.hpp`

Defines the core C++ data model for the chunk system. This is the authority for memory layout.

It contains:

- `ChunkSpec` for chunk bounds, grid dimensions, unit sizes, vertical step, and validation thresholds.
- `ChunkTerrain` for fixed 32x32 dense terrain arrays.
- `SurfaceType` for known terrain surface IDs.
- `BlueprintObjectType` for supported object categories.
- `Vec3` for 3D object placement values.
- `BlueprintObject` for placed object data.
- `RuntimeChunk` for the loaded/cooked chunk package.
- `cellIndex` for fixed-grid indexing.

The key contract is that runtime truth starts here, not in JSON or Python-shaped data.

### `include/gameguy/chunk/ChunkGeometry.hpp`

Declares geometry helper types and functions used by validation, builder, and terrain logic.

It contains:

- `CellCoord` and `CellNeighbor` for grid coordinate handling.
- `FootprintAabb` for conservative object footprint bounds.
- `cellInBounds` for fixed-grid cell bounds checks.
- `cellIndexFor` for cell indexing.
- `oddRNeighborCells` for odd-r hex neighbor lookup.
- `maxNeighborHeightDelta` for derived terrain mask decisions.
- `normalizeRotationDeg` for rotation normalization.
- `worldPositionInsideChunkBounds` for object/world bounds validation.
- `conservativeFootprintAabb` and footprint-bound checks for object extents.

This keeps grid math out of validator and builder policy code.

### `include/gameguy/chunk/ChunkValidator.hpp`

Declares validation reporting and chunk validation entry points.

It contains:

- `ValidationSeverity`
- `ValidationIssue`
- `ValidationReport`
- `ChunkValidator`

`ValidationReport` collects errors and warnings and can render them as text. `ChunkValidator` validates specs, terrain, blueprint objects, and full chunks. This is the rejection contract for generated or loaded data.

### `include/gameguy/chunk/ChunkBinary.hpp`

Declares binary read/write APIs for chunk terrain, blueprint objects, and runtime chunks.

It contains:

- `ChunkBinaryError`
- `ChunkBinaryWriter`
- `ChunkBinaryReader`

The writer/reader API is separated from the structs so persistence is explicit and versionable. It serializes values deliberately instead of relying on compiler struct layout.

### `include/gameguy/chunk/ChunkBuilder.hpp`

Declares terrain construction primitives.

It contains:

- `Vec2`
- `FillHeightOp`
- `SetHeightDiscOp`
- `FlattenRectOp`
- `CutHeightDiscOp`
- `ChunkBuilder`

`ChunkBuilder` creates blank terrain, applies direct terrain edits, and derives masks. It is terrain-only: no blueprint objects, no editor behavior, no procedural generation goals, no buildings, and no placement systems.

The raw functions are documented as no-mask primitives. They are for prevalidated callers such as `ChunkRecipeExecutor`; callers must validate op values first and call `deriveMasks()` after edits.

### `include/gameguy/chunk/ChunkRecipe.hpp`

Declares the terrain recipe contract.

It contains:

- `ChunkRecipeOp`
- `ChunkRecipe`
- `ChunkRecipeResult`
- `ChunkRecipeError`
- `ChunkRecipeExecutor`

`ChunkRecipeOp` is the one ordered command-list abstraction for terrain construction. It supports `FillHeight`, `SetHeightDisc`, `FlattenRect`, and `CutHeightDisc`.

`ChunkRecipeExecutor::execute()` returns terrain plus a validation report. It validates recipe operations, applies builder raw primitives in order, derives masks once, and validates the final terrain. `buildTerrain()` remains as a throwing compatibility wrapper.

## Chunk Implementations

### `src/chunk/ChunkBinary.cpp`

Implements binary persistence.

It writes and reads primitive values in little-endian order, writes magic headers and versions, rejects bad magic/version values, checks fixed 32x32 terrain dimensions, enforces object-count caps, reads/writes blueprint objects, reads/writes runtime chunks, and rejects trailing bytes.

This file is intentionally dull persistence machinery: it makes chunk data portable and rejects malformed files early.

### `src/chunk/ChunkGeometry.cpp`

Implements geometry helpers.

It handles fixed-grid bounds checks, index calculation, odd-r hex neighbor lookup, neighbor height-delta measurement, rotation normalization, world-position bounds, conservative rotated AABB footprint calculation, and footprint containment checks.

This keeps geometric facts centralized so validator and builder code do not each invent their own interpretation of the chunk grid.

### `src/chunk/ChunkValidator.cpp`

Implements the validation contract.

It validates:

- finite and ordered chunk bounds,
- positive unit sizes,
- fixed 32x32 dimensions,
- hex radius matching the v0 cell pitch,
- vertical-step alignment,
- surface IDs,
- boolean masks,
- derived walkable/slope/fall masks,
- object ID uniqueness,
- nonzero asset IDs,
- anchor rules,
- object origin bounds,
- conservative object footprint bounds.

Terrain mask validation recomputes expected masks from `ChunkGeometry`, so derived fields are proved instead of trusted.

### `src/chunk/ChunkBuilder.cpp`

Implements terrain construction primitives.

It can make blank terrain with default ground surface, fill all heights, set a disc to an absolute height, flatten a rectangle to an absolute height, cut a disc by subtracting depth clamped to `spec.zMin`, and derive walkable/slope/fall masks from neighbor height deltas.

It also implements raw no-mask mutation functions used by recipes. These raw functions assert their preconditions in debug builds so they do not silently disagree with recipe validation.

### `src/chunk/ChunkRecipe.cpp`

Implements the terrain-only recipe executor.

It validates recipe instructions, reports invalid operations through `ValidationReport`, executes valid operations in order through `ChunkBuilder` raw primitives, derives masks once at the end, validates the output terrain, and returns `ChunkRecipeResult`.

It rejects unsupported op types and bad op values such as non-finite heights, out-of-bounds set heights, bad centers, non-positive radii, non-positive depths, and non-positive rectangle sizes.

## Tests

### `tests/chunk/ChunkTestFixtures.hpp`

Provides shared test helpers and fixtures for chunk tests.

It contains assertion helpers, invalid-report checks, simple flat terrain fixtures, sample blueprint objects, center-neighbor cell helpers, and terrain fixtures for threshold tests.

This keeps test setup consistent across validator, binary, geometry, builder, and recipe tests.

### `tests/chunk/ChunkValidatorSpecTests.cpp`

Tests `ChunkValidator::validateSpec`.

It proves valid default specs pass and invalid specs fail for important contract rules such as bad dimensions, invalid bounds, bad threshold ordering, invalid hex radius/cell-size relationship, and span warnings.

### `tests/chunk/ChunkValidatorTerrainTests.cpp`

Tests terrain validation.

It checks that valid terrain passes and invalid terrain fails for non-finite heights, z-bound violations, vertical-step violations, bad surface IDs, non-boolean masks, and mismatched derived masks.

### `tests/chunk/ChunkValidatorBlueprintTests.cpp`

Tests blueprint object validation.

It checks object rules including unique nonzero IDs, valid enum range, finite positions, positive sizes, nonzero asset IDs, anchor requirements, self-anchor rejection, missing anchor rejection, origin bounds, and conservative footprint bounds.

### `tests/chunk/ChunkBinaryRoundTripTests.cpp`

Tests binary persistence.

It verifies terrain round trips, blueprint object round trips, runtime chunk round trips, bad magic rejection, bad version rejection, trailing-byte rejection, wrong terrain dimension rejection, and object-count cap rejection.

### `tests/chunk/ChunkGeometryTests.cpp`

Tests geometry helpers.

It covers cell bounds, index calculation, odd-r neighbor lookup, max neighbor height delta, rotation normalization, world-position bounds, conservative footprint AABB behavior, and object footprint containment.

### `tests/chunk/ChunkBuilderTests.cpp`

Tests terrain builder primitives.

It covers blank terrain creation, fill height, absolute set-height discs, cut-height discs, rectangle flattening, mask derivation, default surface IDs, and final terrain validity through `ChunkValidator`.

### `tests/chunk/ChunkRecipeTests.cpp`

Tests the ordered recipe contract.

It covers empty recipes, fill height, absolute `SetHeightDisc`, `FlattenRect` overriding earlier ops, `CutHeightDisc` lowering height and clamping to `spec.zMin`, deterministic operation order, out-of-bounds shape clipping, invalid negative radius, invalid zero rect size, invalid NaN height, unsupported op type, and invalid output terrain.

These tests enforce that `ChunkRecipeOp` is the command-list layer and that recipe output must pass terrain validation.

## Tools

### `tools/chunk_make_blank/main.cpp`

Builds the `gameguy_chunk_make_blank` command-line tool.

It creates a default blank chunk terrain/runtime file through the chunk C++ API. Its purpose is to prove the chunk system can be used from a real executable, not only from tests.

### `tools/chunk_validate/main.cpp`

Builds the `gameguy_chunk_validate` command-line tool.

It reads a runtime chunk file, validates the spec, terrain, and blueprint objects, prints the validation report, and returns a failing exit code when validation fails.

### `tools/chunk_inspect/main.cpp`

Builds the `gameguy_chunk_inspect` command-line tool.

It reads a runtime chunk file and prints a compact summary: dimensions, bounds, height min/max, object count, and terrain mask counts. It is for quick human inspection of binary chunk output.

# Chunk Contract v0

The chunk contract is the authority for the current map unit. C++ structs own runtime truth. Text files may describe human-authored recipes, but dense terrain and cooked runtime data are binary.

Public contracts live in `include/gameguy/chunk/`:

```text
ChunkTypes.hpp
ChunkGeometry.hpp
ChunkBuilder.hpp
ChunkRecipe.hpp
ChunkValidator.hpp
ChunkBinary.hpp
```

Implementations live in `src/chunk/`. Tests live in `tests/chunk/`. Chunk tools live under `tools/chunk_*`.

V0 scope:

```text
one fixed 32x32 terrain grid
1024 height cells
one uint8 surface id per cell
odd-r hex neighbor and footprint geometry helpers
terrain-only builder operations
C++-only ordered terrain recipes using world-meter coordinates
absolute SetHeightDisc and zMin-clamped CutHeightDisc recipe operations
recipe masks derived once after ordered operations
walkable, slope, and fall-edge masks derived from terrain
blueprint objects with id, type, position, size, rotation, asset, and anchor fields
binary terrain, blueprint, and runtime chunk persistence
```

Out of scope for v0:

```text
editor systems
render systems
gameplay systems
asset pipeline systems
world streaming
physics simulation
recipe parsers
JSON recipe loading
blueprint object generation from recipes
```

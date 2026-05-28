# Validation Rules v0

`ChunkValidator` owns rejection rules. Derived terrain fields are recomputed and checked; binary readers and writers do not trust authored masks.

Geometry decisions used by validation live in `ChunkGeometry`, including odd-r neighbor lookup, max neighbor height delta, world-bounds checks, rotation normalization, and conservative footprint AABB checks.

Spec rules:

```text
x/y/z bounds must be finite and ordered
cellSizeM, hexRadiusM, and verticalStepM must be positive
width and height must be 32x32
hexRadiusM must match cellSizeM for the current dense odd-r convention
walkableDeltaMaxM, slopeDeltaMaxM, and fallThresholdM must be non-negative
walkableDeltaMaxM must not exceed slopeDeltaMaxM
```

Terrain rules:

```text
heightM must be finite
heightM must stay inside z bounds
heightM must align to verticalStepM
surfaceId must map to a known nonzero SurfaceType
walkableMask, slopeMask, and fallEdgeMask must be boolean
walkable/slope/fall masks must match odd-r hex-neighbor height deltas
```

Blueprint rules:

```text
id must be nonzero and unique
type must map to BlueprintObjectType
positionM and rotationDeg must be finite
sizeM must be positive and finite
assetId must be nonzero
anchorId must be zero or reference another object in the same chunk
door and window objects must reference an anchor
object origin must stay inside chunk bounds
rotated AABB footprint must stay inside chunk bounds
```

Boundary decision:

```text
delta <= walkableDeltaMaxM is walkable
walkableDeltaMaxM < delta <= slopeDeltaMaxM is slope
delta >= fallThresholdM is fall edge
```

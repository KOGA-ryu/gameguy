# Binary Format v0

All chunk binary files use explicit little-endian writes. The implementation does not dump raw C++ structs, so padding and ABI layout are not part of the file contract.

Header:

```text
8 byte magic
uint32 format version
```

Magic values:

```text
terrain.bin       GGTERRN1
blueprint.bin     GGBLUEP1
chunk_runtime.bin GGRUNCH1
```

Terrain payload:

```text
uint32 width
uint32 height
float32 heightM[1024]
uint8 surfaceId[1024]
uint8 walkableMask[1024]
uint8 slopeMask[1024]
uint8 fallEdgeMask[1024]
```

Blueprint payload:

```text
uint32 objectCount
BlueprintObject[objectCount]
```

Blueprint object:

```text
uint32 id
uint16 type
float32 positionM.x/y/z
float32 sizeM.x/y/z
float32 rotationDeg
uint32 assetId
uint32 anchorId
```

Runtime chunk payload:

```text
ChunkSpec
ChunkTerrain payload without the terrain width/height header
Blueprint payload
```

Reader rules:

```text
magic must match expected file type
format version must match v0 writer version
terrain dimensions must be 32x32
blueprint object count must not exceed kMaxBlueprintObjectsPerChunk
trailing bytes are rejected
```

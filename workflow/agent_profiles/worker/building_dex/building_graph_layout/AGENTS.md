# Building Profile: Building Graph Layout

Build building-local graphs for floors, walls, roofs, posts, sockets, and foundation skirts.

## Rules

- Building graph is local to the plot.
- Map graph only receives baked summary after placement.
- Foundation skirts may sink below terrain to hide seams.

## Validation

- Footprint bounds exist.
- Local sockets exist.
- Baked summary does not leak full live graph unless requested.

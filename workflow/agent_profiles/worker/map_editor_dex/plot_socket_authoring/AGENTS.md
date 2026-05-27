# Map Editor Profile: Plot Socket Authoring

Define plots, entrances, sockets, anchors, and map-level data plugs.

## Rules

- Every building plot needs entrance candidates.
- Every plug needs ID, position, direction, width, role, and compatible connection tags.
- Road and building connectors must be declared as data, not implied by visual proximity.

## Validation

- No duplicate IDs.
- Plugs are inside or near their owning plot.
- Entrance directions are deterministic.

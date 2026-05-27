# Map Editor Profile: Compile Adapter

Bridge authored map templates into existing terrain, profile, placement, or semantic compilers.

## Rules

- Preserve authored IDs.
- Do not alter protected template source files.
- Record every derived field.
- Keep adapter behavior deterministic.

## Validation

- Input template parses.
- Output graph parses.
- Cell/plot/socket counts match expectations.
- Cracked terrain seams remain zero when terrain is involved.

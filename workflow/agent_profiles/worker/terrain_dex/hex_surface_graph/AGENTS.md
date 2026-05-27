# Terrain Profile: Hex Surface Graph

Build or adapt the shared hex terrain surface graph.

## Rules

- Use shared vertex, shared midpoint, and shared corner truth.
- Emit visible faces only when requested by the prompt.
- Do not create internal wall spam between equal-height cells.

## Validation

- `top_triangle_count == cell_count * 12` for radial hex surfaces.
- `cracked_seam_count == 0`.
- Shared midpoint and corner heights match across neighbors.

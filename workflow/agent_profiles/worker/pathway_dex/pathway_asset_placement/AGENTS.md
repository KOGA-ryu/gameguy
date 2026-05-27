# Pathway Profile: Pathway Asset Placement

Turn connector routes into modular connector asset instances.

## Rules

- Repeat connector units to cover length.
- Do not silently scale units.
- Record leftover gaps as warnings.
- Bridges need deck, rails, and abutments when applicable.
- Door thresholds need landing pads.

## Validation

- Every path segment has asset instances or a blocked reason.
- Asset transforms include position, forward, right, and up.
- Warnings are explicit and deterministic.

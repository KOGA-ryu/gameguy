# Terrain Profile: Seam And Fold Policy

Define how neighboring terrain faces bend, fold, split, or cliff without holes.

## Rules

- Edge relationships must be classified.
- Delta height bands must choose shared surface, split, riser, ledge, cliff, or fault.
- Origami-style folds must preserve shared boundary truth.

## Validation

- No visible cracks.
- No mismatched shared vertices.
- Edge classification counts are reported.

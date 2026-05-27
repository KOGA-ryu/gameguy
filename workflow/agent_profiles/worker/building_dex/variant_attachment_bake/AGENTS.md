# Building Profile: Variant Attachment Bake

Select building variants, attach them to map plots, and bake summary data.

## Rules

- Variant selection must record reason.
- No silent asset scaling.
- Live building graph may be discardable after bake.
- Baked map output should expose footprint, entrance, orientation, sockets, and summary semantics.

## Validation

- Entrances connect.
- Foundation seam hiding passes.
- Variant selection is deterministic.

# Pathway Profile: Plug Contracts

Define plug-to-plug connection contracts for buildings, roads, thresholds, ramps, stairs, and bridges.

## Rules

- Connections are declared data plugs, not guessed paths.
- Each plug needs owner, position, forward vector, width, elevation, and compatible tags.
- One plug can connect to one or more named partner plugs only when allowed by the prompt.

## Validation

- All plug IDs exist.
- Partner references resolve.
- Direction and elevation data are present.

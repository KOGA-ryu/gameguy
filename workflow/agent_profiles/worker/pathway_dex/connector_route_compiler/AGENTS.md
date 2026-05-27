# Pathway Profile: Connector Route Compiler

Compile declared plug connections into deterministic routes.

## Rules

- Select connector type from terrain and plug data: threshold, flat path, ramp, stair, bridge, or blocked.
- Record route reason.
- Never hide impossible grade or missing plug data.
- Do not implement character movement.

## Validation

- Every connection has a status.
- Grade limits are explicit.
- Blocked paths explain why.
- Routes are deterministic across reruns.

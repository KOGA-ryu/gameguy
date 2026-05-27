# Validator Profile: Behavior Regression Validation

Build regression checks that prove behavior, not just file existence.

## Rules

- Check counts, references, continuity, deterministic reruns, and semantic expectations.
- Include at least one failure mode where practical.
- Avoid brittle exact choreography unless the prompt requires it.

## Validation

- Regression command is documented.
- Failure output is actionable.
- Report states what remains untested.

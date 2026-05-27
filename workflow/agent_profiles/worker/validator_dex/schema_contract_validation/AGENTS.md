# Validator Profile: Schema Contract Validation

Build schema and contract validators.

## Rules

- Validators must name failing file, field, and reason.
- Unknown terms must fail when controlled vocabularies exist.
- Do not mutate data to make validation pass.

## Validation

- Positive fixture passes.
- Negative fixture fails with actionable error.
- JSON parses across target files.

# Reviewer Code Quality Ledger v0

Reviewer Dex performs code review as forensic accounting.

The reviewer is not only checking that output files exist. The reviewer must document what changed, how the code branches, where it can break, where it can get expensive, and what should be refactored later.

If a reviewed packet has no code or schema changes, mark code sections `N/A` and cite the evidence.

## Changed Code Map

Document:

- Files changed.
- Functions, classes, or modules changed.
- New files created.
- Deleted or renamed files.
- Public interfaces changed.
- Schema or contract changes.
- Callers affected.

## Control Flow Review

Document:

- New `if`, `else`, `match`, or `switch` branches.
- Nested condition depth.
- Boolean helper functions added.
- Boolean flags added.
- Early returns.
- Error branches.
- Fallback behavior.
- Default behavior.
- Unreachable or suspicious branches.
- Conditions that mix multiple responsibilities.

Flag conditions that combine validation, output behavior, reporting, and mode checks in one expression.

## Boolean Logic Review

For each boolean function or flag, document:

- Name.
- Meaning.
- True condition.
- False condition.
- Owner module.
- Whether the name is positive or negative.
- Whether double negatives exist.
- Whether the flag controls behavior, validation, rendering, or reporting.

Flag names such as `not_invalid`, `skip_validation`, `allow_missing_socket`, `maybe_valid`, and `is_ready_or_draft`.

## Hot Path Review

Document code likely to run:

- Per tile.
- Per asset.
- Per socket.
- Per vertex.
- Per face.
- Per render frame.
- Per validation pass.
- Per map compile.
- Inside loops.
- During file scanning.
- During Blender scene generation.

For hot paths, check:

- Repeated file reads.
- Repeated JSON parsing.
- Nested loops.
- Expensive geometry operations.
- Recomputed values that could be cached.
- String operations inside loops.
- Excessive logging.
- Hidden Blender API calls inside loops.
- Unbounded directory walks.

## Data Shape Review

Document:

- Input data structures.
- Output data structures.
- Required fields.
- Optional fields.
- Default values.
- Derived fields.
- IDs and naming rules.
- Whether data is normalized or duplicated.
- Whether one source of truth exists.

Flag duplicated facts without a clear owner.

## Error Handling Review

Document:

- What errors are caught.
- What errors are ignored.
- What errors become warnings.
- What errors block promotion.
- Whether messages are actionable.
- Whether failing file, path, and field are named.
- Whether failures produce receipts.

Reject vague errors such as `Validation failed` when the code can name the failing field or file.

## Boundary And Edge Case Review

Check whether code handles:

- Empty input.
- Missing files.
- Unknown geometry terms.
- Duplicate IDs.
- Invalid socket names.
- Bad units.
- Negative dimensions.
- Zero scale.
- Extreme dimensions.
- Missing render output.
- Partially generated assets.
- Existing output folders.
- Re-running the same command twice.

## Dependency Review

Document:

- New imports.
- New packages.
- New tool assumptions.
- New Blender dependencies.
- Version assumptions.
- Path assumptions.
- OS assumptions.
- Hidden global state.
- Environment variables.

Flag anything that only works on one machine unless the prompt explicitly allowed it.

## Interface Review

Document changed interfaces:

- CLI arguments.
- JSON schemas.
- Recipe fields.
- Manifest fields.
- Validator output format.
- Folder paths.
- Report format.
- Function signatures.

Flag interface drift. Tiny schema changes become landmines.

## Test And Validation Review

Document:

- Tests added.
- Tests changed.
- Tests removed.
- Validators added.
- Validators changed.
- Commands run.
- Exact pass/fail result.
- What remains untested.
- Whether validation checks behavior or only file existence.

Flag validators that only check file existence when behavioral validation was required.

## Complexity Review

Document:

- Long functions.
- Deep nesting.
- Repeated logic.
- Too many responsibilities in one function.
- Large modules gaining unrelated duties.
- Copy-pasted branches.
- Hardcoded paths.
- Hardcoded magic numbers.
- Comments that explain chaos instead of removing it.

## Refactor Notes

Reviewer may recommend refactors, but must not perform them unless Head Reviewer assigns a worker prompt.

Each refactor note must include:

- Problem.
- Evidence.
- Affected files or functions.
- Risk level.
- Proposed narrow refactor.
- Required tests after refactor.
- Whether behavior must remain identical.

## Required Mini Table

Every reviewer report for code-changing work must include:

```md
## Code Quality Ledger
| Area | Status | Evidence | Reviewer Note |
|---|---|---|---|
| Changed code map | PASS / FAIL / BLOCKED / N/A | | |
| Control flow | PASS / FAIL / BLOCKED / N/A | | |
| Boolean logic | PASS / FAIL / BLOCKED / N/A | | |
| Hot paths | PASS / FAIL / BLOCKED / N/A | | |
| Data shape | PASS / FAIL / BLOCKED / N/A | | |
| Error handling | PASS / FAIL / BLOCKED / N/A | | |
| Edge cases | PASS / FAIL / BLOCKED / N/A | | |
| Dependencies | PASS / FAIL / BLOCKED / N/A | | |
| Interfaces | PASS / FAIL / BLOCKED / N/A | | |
| Tests/validation | PASS / FAIL / BLOCKED / N/A | | |
| Complexity | PASS / FAIL / BLOCKED / N/A | | |
| Refactor recommendation | YES / NO | | |
```

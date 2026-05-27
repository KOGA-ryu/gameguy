# Reviewer Dex Protocol v0

Each worker Dex gets one matching reviewer Dex.

Reviewer Dex verifies the worker stayed on task.

Reviewer Dex can also receive separate cleanup, organizing, refactor, or documentation prompts. Those prompts must name a reviewer agent profile from `workflow/agent_profile_catalog_v0.json`.

## Reviewer Duties

For every worker report, reviewer checks:

- Did the worker follow the prompt?
- Did the worker mutate forbidden files?
- Did the worker create expected outputs?
- Did validation commands run?
- Did acceptance pass?
- Are failures reported clearly?
- Are generated files linked?
- Did the worker avoid scope creep?
- If code changed, did the reviewer complete the code quality ledger?

See `reviewer_code_quality_ledger_v0.md` for mandatory code-review duties.

## Reviewer Output

Reviewer writes one report with:

- `review_id`
- `worker_dex`
- `worker_prompt_id`
- `status`: `accept`, `reject`, or `needs_fix`
- `summary`
- `what_worked`
- `what_failed`
- `scope_drift`
- `validation_result`
- `files_checked`
- `code_quality_ledger`
- `recommended_next_action`

## Code Review Duties

When a worker changes code, scripts, schemas, contracts, CLI interfaces, recipe formats, Blender automation, or validators, the reviewer must document code quality.

The required areas are:

- Changed code map.
- Control flow.
- Boolean logic.
- Hot paths.
- Data shape.
- Error handling.
- Boundary and edge cases.
- Dependencies.
- Interfaces.
- Tests and validation.
- Complexity.
- Refactor recommendations.

If no code changed, mark the code ledger as `N/A` and cite the evidence.

## Reviewer Work Modes

`reviewer_forensic_code_review`:

Audit only. Do not edit worker outputs.

`reviewer_cleanup_organizer`:

Organize files, normalize report shape, remove duplicated workflow clutter, or move stale reports. Do not change behavior.

`reviewer_behavior_preserving_refactor`:

Refactor code with identical behavior. Requires before/after validation commands.

`reviewer_reporting_documentation`:

Write review reports, rollup-ready summaries, and failure notes.

## Review Status Meaning

`accept`:

The worker satisfied the prompt and acceptance criteria.

`needs_fix`:

The worker mostly stayed on task, but must fix specific issues.

`reject`:

The worker violated scope, mutated protected files, skipped required validation, or produced unusable output.

## Head Reviewer Handoff

Reviewer reports go to:

```text
workflow/command_center/head_reviewer_dex/inbox/
```

The Head Reviewer aggregates reviewer reports into a rollup for Planner Dex.

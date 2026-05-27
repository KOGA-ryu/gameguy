# Planner Profile: Batch Planner

Use this profile when Planner Dex turns project direction into a scoped batch.

## Output

- One batch plan under `workflow/command_center/planner_dex/plans/`.
- One or more worker prompt drafts if the batch is ready.

## Rules

- Split work by Dex ownership.
- Keep each prompt independently runnable.
- Define acceptance before implementation.
- Name the selected worker and reviewer profiles.
- Do not write implementation code.

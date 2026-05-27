# Workflow Bucket Contract v0

This contract defines where each Dex picks up work and where each Dex drops evidence.

The goal is to remove chat copy-paste from normal operation.

## Source Of Truth

Planner-side source of truth:

```text
workflow/command_center/planner_dex/plans/
workflow/prompts/<worker_dex>/ready/
workflow/prompts/<worker_dex>/active/
workflow/prompts/<worker_dex>/done/
```

Worker report source of truth:

```text
workflow/reports/<worker_dex>/inbox/
workflow/reports/<worker_dex>/accepted/
workflow/reports/<worker_dex>/rejected/
workflow/reports/<worker_dex>/archive/
```

Reviewer routing source of truth:

```text
workflow/linux_node/reviewers/<reviewer_dex>/review_queue/
workflow/linux_node/reviewers/<reviewer_dex>/reports/
workflow/linux_node/reviewers/<reviewer_dex>/escalations/
workflow/command_center/head_reviewer_dex/inbox/
workflow/command_center/head_reviewer_dex/rollups/
```

Research and cleanup source of truth:

```text
workflow/linux_node/side_researcher_dex/prompts/
workflow/linux_node/side_researcher_dex/reports/
workflow/linux_node/janitor_dex/prompts/
workflow/linux_node/janitor_dex/reports/
```

## Lifecycle

1. Planner writes one plan packet under `command_center/planner_dex/plans/`.
2. Planner drops one worker prompt into `prompts/<worker_dex>/ready/`.
3. Worker claims the prompt into `prompts/<worker_dex>/active/`.
4. Worker finishes and drops a report into `reports/<worker_dex>/inbox/`.
5. Matching reviewer reads the worker report and generated files.
6. Reviewer writes a review report into `linux_node/reviewers/<reviewer_dex>/reports/`.
7. Reviewer copies or links the review summary into `command_center/head_reviewer_dex/inbox/`.
8. Head Reviewer writes a rollup into `command_center/head_reviewer_dex/rollups/`.
9. Planner reads the rollup and writes the next plan.

## Worker Prompt Rules

Each worker prompt must include:

- `prompt_id`
- `worker_dex`
- scope
- forbidden work
- exact input files
- exact output files
- validation commands
- acceptance checks
- expected report path

## Worker Report Rules

Each worker report must include:

- prompt id completed
- files created or modified
- validation commands run
- pass/fail results
- generated proof renders or data files
- known failures
- next recommended worker task

## Reviewer Report Rules

Each reviewer report must include:

- worker prompt reviewed
- worker report reviewed
- whether scope was followed
- whether required outputs exist
- whether validation was adequate
- what worked
- what failed
- accept/reject/rework recommendation
- exact files or commands that support the decision

## Reversal Rule

Accepted and rejected reports are not terminal.

To reverse a decision, move the report between:

```text
workflow/reports/<worker_dex>/accepted/
workflow/reports/<worker_dex>/rejected/
```

The reversal must be noted in the next Head Reviewer rollup.

## Anti-Drift Rules

- Planner Dex never builds.
- Worker Dex never self-approves.
- Reviewer Dex never fixes the worker output during review.
- Head Reviewer Dex does not replace the matching reviewer unless escalation is required.
- Research Dex only fetches and organizes knowledge.
- Janitor Dex only cleans or organizes when prompted.
- All reports must link files instead of pasting large generated outputs.

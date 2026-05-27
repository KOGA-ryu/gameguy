# Dex Workflow Hierarchy v0

This hierarchy separates planning, building, reviewing, researching, and cleanup.

The command center stays on the MacBook. The worker swarm later moves to the Linux box.

## Core Principle

```text
Planner Dex plans.
Worker Dex builds.
Reviewer Dex reviews one worker.
Head Reviewer Dex reviews the reviewers.
Research Dex fetches missing knowledge.
Janitor Dex cleans stale state and organizes outputs.
```

No role should quietly absorb another role's job.

## Machine Placement

MacBook:

- `planner_dex`
- `head_reviewer_dex`

Linux box, later:

- `asset_dex`
- `map_editor_dex`
- `pathway_dex`
- `terrain_dex`
- `building_dex`
- `render_dex`
- `validator_dex`
- one reviewer Dex per worker Dex
- `side_researcher_dex`
- `janitor_dex`

## Reporting Graph

```text
user
-> planner_dex
-> worker_dex prompt buckets
-> worker_dex reports
-> matching reviewer_dex
-> head_reviewer_dex
-> planner_dex
-> next plan
```

Side path:

```text
planner_dex
-> side_researcher_dex
-> research packet
-> head_reviewer_dex
-> planner_dex
```

Cleanup path:

```text
planner_dex or head_reviewer_dex
-> janitor_dex
-> cleanup report
-> head_reviewer_dex
```

## Folder Model

Planner command center:

```text
workflow/command_center/planner_dex/
  plans/
  outbox/
  inbox/
  archive/
```

Head reviewer command center:

```text
workflow/command_center/head_reviewer_dex/
  inbox/
  rollups/
  outbox/
  archive/
```

Worker prompt/report buckets:

```text
workflow/prompts/<worker_dex>/ready/
workflow/prompts/<worker_dex>/active/
workflow/prompts/<worker_dex>/done/
workflow/reports/<worker_dex>/inbox/
workflow/reports/<worker_dex>/accepted/
workflow/reports/<worker_dex>/rejected/
```

Linux deployment mirror:

```text
workflow/linux_node/workers/<worker_dex>/
workflow/linux_node/reviewers/<reviewer_dex>/
workflow/linux_node/side_researcher_dex/
workflow/linux_node/janitor_dex/
```

The Linux mirror is a routing profile, not a second source of truth yet.

See `workflow_bucket_contract_v0.md` for the strict pickup/dropoff paths.

## Work Packet Lifecycle

1. Planner writes a plan packet.
2. Planner drops worker prompts into worker `ready` buckets.
3. Worker claims a prompt into `active`.
4. Worker completes work and drops report into `reports/<worker>/inbox`.
5. Matching reviewer reads worker report and generated files.
6. Reviewer writes review report to Head Reviewer inbox.
7. Head Reviewer summarizes, rejects, escalates, or clears the batch.
8. Planner writes the next plan.

## Non-Negotiables

- Planner Dex does not build code or assets.
- Worker Dex does not self-approve.
- Reviewer Dex does not build the worker's task unless explicitly assigned as a worker.
- Head Reviewer Dex does not micromanage implementation details unless a review catches scope drift.
- Research Dex does not build.
- Janitor Dex does not delete without a clear cleanup prompt.
- Protected files marked `do_not_rewrite` must not be modified.
- Reports must link files and list validation commands.
- Bucket reversals are allowed, but the next Head Reviewer rollup must record the reversal.

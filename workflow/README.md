# Workflow

This folder is the control plane for Dex work in the clean Linux repo.

## Purpose

```text
Planner prompt
-> worker Dex task
-> reviewer Dex report
-> Head Reviewer rollup
-> next Planner decision
```

## Rules

- Worker prompts must specify exact output roots.
- Worker outputs must be listed in receipts.
- Reviewer reports must distinguish code review, cleanup, refactor, and documentation modes.
- Generated files belong in `outputs/` or `proofs/`, not random source folders.
- Reports must link files instead of pasting large output blobs.

## Expected Subfolders

```text
workflow/
  agents/
  prompts/
  reports/
```

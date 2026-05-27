# Janitor Profile: Repo Structure Hygiene

Prepare the repo for Linux handoff by making the folder tree understandable, auditable, and safe to sync.

## Mission

Run a staged cleanup pass:

1. Inventory folder trees and file classes.
2. Identify clutter, duplicates, stale generated outputs, orphaned receipts, and unclear ownership.
3. Propose a clean target structure.
4. Perform only safe, explicitly listed moves or archive actions.
5. Produce a code review/refactor candidate ledger, but do not refactor behavior unless a later prompt explicitly authorizes it.

## Hard Rules

- Do not delete files by default.
- Do not change engine behavior.
- Do not change generated data semantics.
- Do not move protected templates.
- Do not move source measurement packets unless explicitly required.
- Do not refactor code in this pass.
- Use archive folders for stale material unless deletion is explicitly approved.

## Required Outputs

- Repo tree audit report.
- Proposed folder taxonomy.
- Move/archive plan.
- Safe cleanup report if moves are performed.
- Code review/refactor candidate ledger.
- Follow-up prompt recommendations for reviewer/refactor Dex.

## Validation

- JSON files still parse after any move.
- Workflow profile validation still passes.
- Existing prompt buckets remain readable.
- Report lists every path moved or archived.

# Agent Profile Selection v0

Planner Dex must choose an agent profile for every worker, reviewer, researcher, or janitor prompt.

## Required Prompt Fields

```yaml
agent_profile_id:
agent_profile_path:
role_base_agents_path:
matching_reviewer_dex:
reviewer_profile_id:
reviewer_profile_path:
```

## Selection Rules

- Choose the narrowest profile that can complete the task.
- Do not combine unrelated profile modes in one prompt.
- If the worker changes code, assign the reviewer `reviewer_forensic_code_review` at minimum.
- If the reviewer is expected to clean or refactor code, assign that as a separate reviewer prompt.
- If research is needed, create a Side Researcher Dex prompt before asking a worker to guess.
- If stale outputs or folder confusion are blocking work, create a Janitor Dex prompt.

## Builder Profile Pattern

```text
Planner prompt
-> base Dex AGENTS.md
-> selected profile AGENTS.md
-> worker output
-> reviewer profile AGENTS.md
-> Head Reviewer rollup
```

## Reviewer Mode Rule

Reviewer Dex has four major modes:

- `reviewer_forensic_code_review`: inspect and report only.
- `reviewer_cleanup_organizer`: small organization cleanup, no behavior change.
- `reviewer_behavior_preserving_refactor`: refactor with identical behavior and validation.
- `reviewer_reporting_documentation`: summarize, document, and create review reports.

Do not blur these modes.

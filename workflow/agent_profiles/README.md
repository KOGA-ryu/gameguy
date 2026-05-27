# Agent Profiles

Agent profiles are task-mode instructions.

A Dex has a base `AGENTS.md` in its role folder. Planner Dex then selects one profile `AGENTS.md` for the specific job.

The prompt must name:

- `agent_profile_id`
- `agent_profile_path`

This prevents a specialist Dex from guessing which operating mode it should use.

## Rule

Base role file answers:

```text
Who am I?
Who do I report to?
What must I never do?
```

Profile file answers:

```text
What exact kind of task am I doing this time?
What inputs do I consume?
What outputs do I create?
What validation matters for this mode?
```

## Profile Families

- `command_center`: Planner and Head Reviewer modes.
- `worker`: builder modes.
- `reviewer`: code review, cleanup, refactor, and documentation modes.
- `side_roles`: research and janitor modes.

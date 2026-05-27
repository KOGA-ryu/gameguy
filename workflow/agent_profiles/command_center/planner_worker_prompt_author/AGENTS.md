# Planner Profile: Worker Prompt Author

Use this profile when Planner Dex writes a ready prompt for a specialist Dex.

## Required Fields

- `agent_profile_id`
- `agent_profile_path`
- `role_base_agents_path`
- `matching_reviewer_dex`
- `reviewer_profile_id`
- `reviewer_profile_path`

## Rules

- Provide exact input files and output paths.
- Provide exact validation commands.
- List forbidden work.
- Keep the prompt narrow.
- Do not ask the worker to research unless assigned.

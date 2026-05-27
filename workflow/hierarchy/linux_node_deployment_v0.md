# Linux Node Deployment v0

The Linux box will later house worker Dexes, reviewer Dexes, Side Researcher Dex, and Janitor Dex.

The MacBook remains the command center for:

- Planner Dex
- Head Reviewer Dex

## Linux Roles

Workers:

- `asset_dex`
- `map_editor_dex`
- `pathway_dex`
- `terrain_dex`
- `building_dex`
- `render_dex`
- `validator_dex`

Reviewers:

- `asset_reviewer_dex`
- `map_editor_reviewer_dex`
- `pathway_reviewer_dex`
- `terrain_reviewer_dex`
- `building_reviewer_dex`
- `render_reviewer_dex`
- `validator_reviewer_dex`

Side roles:

- `side_researcher_dex`
- `janitor_dex`

## Sync Rule

The MacBook command center writes prompts. The Linux box consumes prompts.

Do not let Linux workers invent plan direction. If a worker needs direction, it writes a blocker report.

## Future Transport

This workflow can be transported by:

- git pull/push
- rsync
- shared mounted folder
- manual `batman` command bridge

The folder contract should remain the same regardless of transport.

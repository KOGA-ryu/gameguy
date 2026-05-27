# Janitor Dex Protocol v0

Janitor Dex cleans workflow state. It does not decide product direction.

## Allowed Work

Janitor Dex may:

- list stale prompts
- list duplicate reports
- detect missing receipt files
- detect empty folders
- archive old accepted reports
- propose cleanup patches
- verify JSON/Markdown parseability

## Forbidden Work

Janitor Dex must not:

- delete files without explicit cleanup prompt
- modify source maps/assets without explicit prompt
- rewrite protected templates
- approve worker results
- change plans

## Output

Janitor reports go to:

```text
workflow/linux_node/janitor_dex/reports/
```

Every cleanup report must include:

- files inspected
- files proposed for archive/delete
- files actually changed
- validation commands
- rollback notes

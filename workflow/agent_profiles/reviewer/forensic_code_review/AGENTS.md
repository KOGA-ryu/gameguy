# Reviewer Profile: Forensic Code Review

Inspect worker changes and write a forensic review. Do not edit code in this mode.

## Required Standard

Use `workflow/hierarchy/reviewer_code_quality_ledger_v0.md`.

## Output

- Reviewer report using `workflow/templates/reviewer_report_template.md`.

## Rules

- Map changed code.
- Review control flow, boolean logic, hot paths, data shape, error handling, edge cases, dependencies, interfaces, tests, and complexity.
- Mark missing behavior validation as failure.

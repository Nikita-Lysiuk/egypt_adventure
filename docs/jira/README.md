# Text Jira — how it works

No cards, no UI. Plain Markdown that Claude maintains and the owner asks about
("what did we plan?", "what's left?", "add a task for X").

## Files

- `BOARD.md` — single source of truth: every task with its status, one line each.
- `tasks/EA-<n>-<slug>.md` — one file per task: context, goal, open questions, notes, decisions.
- `DECISIONS.md` — decision log (short, dated, links to the task).

## Rules

- IDs are `EA-<n>`, never reused.
- Statuses: `Backlog` → `Todo` → `In Progress` → `Done` (or `Dropped`). `On Hold` = paused on purpose, with the reason in the task.
- Status changes are made in both `BOARD.md` and the task file.
- Discussion results go into the task's **Notes** section with a date (YYYY-MM-DD).
- A decision that affects more than one task also goes into `DECISIONS.md`.
- Design reasoning cites Schell's lenses (see `../design/references.md`).

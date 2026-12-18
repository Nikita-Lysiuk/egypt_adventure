# Egypt Adventure — working with Claude

A roguelike about archaeologist Piter Miller in Tutankhamun's pyramid.
v1 is a finished university project; v2 is a rewrite meant to become a good game.

## Branches

- `genesis` — frozen v1 (C++17, console ASCII). Never changed.
- `genesis-web` — v1 compiled to wasm for the portfolio. Only browser fixes, never gameplay.
- `main` — v1 code + `docs/`. v2 work starts from here.

## Planning lives in `docs/`

- Everything in `docs/` is in English. Chat can be in any language.
- Tasks: `docs/jira/` (see its README). When asked "what did we plan / what's left / add a task", read and update
  `BOARD.md` and the task files. Record discussion results in the task's Notes with a date.
- Design: `docs/design/`. Design reasoning names the Schell lens it relies on (`docs/design/references.md`).
- Portfolio site topics do not belong here; they live in `~/dev/island-portfolio`.

## The developer must know every line

The game is the developer's own work and a hard program. Understanding beats speed.

- Discuss before code: options, trade-offs, a recommendation. Wait for agreement.
- Small steps: one step touches one or two files. Show the code, explain why it looks that way, stop.
- The developer often points at the exact place and what to do there. Do that, not more: no drive-by refactors,
  no extra features, no "while I'm here".
- When a Rust or Bevy concept appears for the first time (ownership trick, system ordering, queries, events,
  states, plugins), explain it briefly in chat.
- When the developer pushes back or asks "why?", answer fully before moving on. Disagree openly when something
  will break.

## Code rules

- **No comments.** Names, small functions and types explain the code. If something is truly non-obvious, say it in
  chat or in `docs/`, not in the source.
- **Few tests.** Test only logic that is easy to break and hard to see while playing: damage and hit formulas,
  turn order, generation invariants (every room reachable, stairs exist), save/load. No tests for trivial code
  or engine plumbing. Never add tests nobody asked for just to raise coverage.
- v2 (Rust): `cargo fmt` and `cargo clippy` clean before a step is done.
- Game numbers (stats, drop chances, durations) live in data files, not hard-coded, so balancing does not need code.

## Commits

- Commit only when asked. One focused change per commit, message in English.

# EA-1 — Web build of `genesis` for the portfolio

- **Status:** Done (2026-12-18)
- **Created:** 2026-12-18
- **Blocks:** EA-2 (game v2 is discussed after this)

## Context

The owner's portfolio (separate repo, `~/dev/island-portfolio`) will have a room with a computer whose screen
runs Egypt Adventure in the browser. Only the game side is handled here; everything about the portfolio
itself is out of scope for this repo.

The original v1 game (branch `genesis`) is a blocking console loop:
- Output: `std::cout` with ANSI colors, `system("clear")` / `system("cls")`.
- Input: `getchar` + `termios` (`_getch` on Windows), `getline(std::cin)` in inventory/amulet menus, `sleep(3)`.
- Config is read from `../assets/configs/config.json` at runtime.

## Goal

A browser build of the original game that renders in a terminal widget, with as few changes to the
original code as possible, so the portfolio can embed it.

## Decisions

- Compile the original C++ with **Emscripten** to wasm.
- Render in **xterm.js** (understands ANSI escape codes). The portfolio's computer is decoration; its screen is the terminal.
- Work happens on branch **`genesis-web`**, created from `genesis`. `genesis` itself stays frozen.
- The result is later copied into the portfolio repo.

## Decisions (2026-12-18, after discussion)

1. **ASYNCIFY** for blocking input: the original loop keeps calling `getchar`/`getline`/`sleep`;
   Emscripten pauses wasm while waiting for a key. No rewrite into `tick(input)`.
2. **Key bridge:** xterm.js pushes keys into a JS queue; the web build reads it via `EM_ASYNC_JS`.
   Output goes `Module.print` → `term.write`. Screen clear becomes `\033[2J\033[H`. Desktop build unchanged.
3. **Config:** `assets/configs` is preloaded into the wasm virtual FS; the `../assets/...` path resolves from `/`.
4. **No gameplay changes.** The point is authenticity: "my first game", rough and crooked as it was.
   Only changes needed to run in a browser are allowed.
5. **Game over → "press any key" → restart** (JS re-creates the wasm module, so the `GameState` singleton is fresh).
   This was missing in v1.
6. **Test page** `web/index.html` with xterm.js in the branch, to play locally now.

## Notes

- 2026-12-18 — First browser run showed a black screen: `.data` was requested next to the page, not in `dist/`.
  Fixed with `locateFile`; load errors now print in the terminal. Owner confirmed it works. Branch pushed.
- 2026-12-18 — Implemented on `genesis-web` (commit fc17e40). wasm ≈ 900 KB. Also fixed two missing includes
  (`<sstream>` in GameView.hpp, `<cstdlib>` in BSPTree.cpp) that only stricter compilers reject.
  Arrow keys are filtered in JS (their ESC byte would quit the game). Details: `web/README.md` on that branch.
- 2026-12-18 — `genesis` pushed to GitHub.
- 2026-12-18 — Task rescoped from "discuss the portfolio world" to "web build of the game". Portfolio notes moved to
  `~/dev/island-portfolio/docs`.

## Subtasks

- [x] Branch `genesis-web` from `genesis`
- [x] Terminal abstraction (native = original behavior, web = JS bridge)
- [x] Emscripten target in CMake (ASYNCIFY, exceptions, preload config, MODULARIZE)
- [x] `web/index.html` test page with xterm.js
- [x] Game over → press any key → restart
- [x] Headless test in Node (moves, inventory, amulets, invalid input, game over, 3 restarts)
- [x] Play-test in a real browser (owner)
- [x] Push `genesis-web`

## Follow-up tasks

_None yet._

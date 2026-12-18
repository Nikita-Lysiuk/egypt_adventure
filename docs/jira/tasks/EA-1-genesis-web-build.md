# EA-1 — Web build of `genesis` for the portfolio

- **Status:** In Progress (discussion)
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

## Open questions

- Blocking input: Emscripten **ASYNCIFY** (minimal code changes, bigger/slower wasm) vs rewriting the loop as
  `tick(input)` (cleaner, but changes more original code)?
- How keys from xterm.js reach the game (stdin shim vs a small JS→C++ bridge).
- Config file: `--preload-file` / `--embed-file` into the virtual FS, fix the relative path.
- Game over / restart: v1 ends the loop on game over — what does the screen show then?
- Should the web build fix gameplay bugs, or ship v1 exactly as it was ("a relic")?
- Standalone demo page in this repo (`web/index.html` + xterm.js) to test before handing over?

## Notes

- 2026-12-18 — Task rescoped from "discuss the portfolio world" to "web build of the game". Portfolio notes moved to
  `~/dev/island-portfolio/docs`.

## Follow-up tasks

_None yet._

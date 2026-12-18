# EA-1 — Discuss and plan the portfolio world

- **Status:** In Progress
- **Created:** 2026-12-18
- **Blocks:** EA-2 (game v2 is discussed after this)

## Context

A portfolio site in the form of a game, inspired by Bruno Simon's portfolio (drive a car around a 3D world).

The owner's idea:
- The player sails a **boat on the sea** between **islands**.
- **Each island is unique**, designed separately, and carries its own information (about the owner, skills, projects, contacts…).
- One island has a **hut** you can enter. Entering leads to a **separate page / room** with the owner's early projects.
- In the hut stands a **desk with a computer** on which you can **play Egypt Adventure** in the browser.
  - Output in the game is already separated from logic, so the console renderer can be replaced by a canvas renderer.
  - Options considered: compile C++ to WebAssembly and render the ASCII to a canvas; rewrite in TypeScript; rewrite in Rust (wgpu / Bevy) which also targets wasm.

## Goal

Agree on: what the portfolio must achieve, the experience, the tech stack, scope of v1 of the portfolio, and how the game gets embedded. Output is a set of follow-up tasks.

## Open questions

- Who is the audience (recruiters, studios, clients)? What must they learn in under a minute?
- What islands exist and what is on each?
- Fallback for visitors who don't want to play (mobile, slow devices, "just show me the CV")?
- 3D (Three.js / Rapier like Bruno Simon) or something else?
- Which version of Egypt Adventure runs in the hut: `genesis` (v1 ASCII) or v2?
- How is the game compiled for the web (Emscripten C++ → wasm, TS rewrite, Rust)?
- Hosting, domain, deadline.

## Notes

_Discussion notes go here, dated._

## Follow-up tasks

_None yet._

# EA-2 — Discuss and plan Egypt Adventure v2

- **Status:** In Progress (discussion)
- **Created:** 2026-12-18
- **Blocked by:** EA-1 (discussed after the portfolio)

## Context

v1 (branch `genesis`) is a university project: ~7k lines of C++17, console ASCII, turn-based roguelike, 3 floors.
Known problems: no balance, no final boss (Tutankhamun), many GDD features unfinished.
Limits at the time: university deadline, terminal rendering, the owner's knowledge.

The goal of v2: replace the console with proper 2D (pixel tiles), rework and add mechanics, make the game
complete and fun, and add the ending with the final boss.

## Open questions

- Stay on C++ or rewrite in Rust (Bevy)? What do we gain or lose either way?
- Does v2 also need to run in the browser (second screen in the portfolio, see EA-1)?
- What is the essential experience (Schell, Lens of Essential Experience)? Survival horror? Tactics?
- What from the v1 GDD stays, changes or goes? (`docs/design/gdd-v1.md`)
- Art: who makes the pixel art, what style?
- Final boss design.

## Notes

### 2026-12-18 — first round

Owner's input:
- Wants Rust + Bevy (long-standing wish). v2 is a desktop game, **not** for the browser. Steam is a maybe, not a goal.
- Genre: **survival horror roguelike** first — atmosphere, fear, panic.
- Visual target: high-resolution pixel art with dust, fire, particles. Two AI mockups: isometric ("2.5D", preferred)
  and top-down 3/4. Their UI will not be used; Piter's look is undecided.
- Art without an artist, generated with nano-banana. A skeleton sprite and an attack strip came out well.
  Idea: the skeleton loses a rib, then an arm, then a leg, then crumbles.
- Almost everything gets redesigned: enemies, Piter, map, generation, loot/drop, chests, stairs.
  The console version is the prototype. Some talking (barks), no dialogues.
- No milestones with dates; order by importance. First steps likely like v1: a hand-made map, then the character.
- Do not port v1 line by line: OOP → ECS, new visuals, new mechanics.

Claude's position (to be confirmed by the owner):
- Bevy is a reasonable choice for a turn-based 2D roguelike and for learning, with known costs: breaking releases
  (pin a version, upgrade only between stages), no editor, immature UI, 2D lighting not built in (and lighting is
  core here). Godot would ship faster; Bevy is chosen for learning and enjoyment.
- Both mockups are 2D pixel art; isometric does not need 3D models. But isometric costs more everywhere:
  depth sorting, walls hiding the player, 4–8 sprite directions, seamless iso tiles from AI, lighting.
  Recommendation: top-down 3/4.
- AI art problem is consistency, not single images: fake pixel grid, drifting palette, frames that don't match.
  Pipeline needed: fixed tile size, downscale to a true grid, quantize to one palette, clean up by hand.
- Skeleton: damage states + bone particles instead of long hand-drawn animations.
- Key open decision: stay turn-based? Turn-based removes panic; pressure must come from the torch as a clock,
  ammo, sound and the unknown.
- Steam requires disclosing AI-generated content; some players avoid such games.
- First code: hand-made room, grid movement, pixel-perfect camera **and torch light/darkness** — light is the core
  of the horror, so prove it first.

## Follow-up tasks

_None yet._

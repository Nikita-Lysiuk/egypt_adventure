# EA-2 — Discuss and plan Egypt Adventure v2

- **Status:** On Hold (until ~summer 2027)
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

### 2026-12-18 — second round: decisions

- **Engine: Rust + Bevy.** Godot is disliked; Unity/UE5 are heavy and 3D-oriented. No editor is fine: Claude helps
  more through code than a human-oriented editor would. Shipping fast is not a goal.
- **Perspective: top-down 3/4** (the second mockup). Isometric dropped.
- **Own 2D lighting** is a feature, not a risk: a unique light system built around torches.
- **Real-time, not turn-based.** Turn-based was a terminal limitation (no 60 fps in a console), not a design choice.
  Real-time brings back tension. Movement feel close to *The Escapists 2*: tile world, free-ish movement.
- **Essential experience (Schell, Lens of Essential Experience):** *the player worries about the torch, and is
  afraid when it gets dark.* Reference: *Amnesia* (matches → torch here).
- Every mechanic is redesigned from scratch, one at a time; many v1 decisions came from console limits.
  Monster variety, VFX, outlines and effects can finally be shown.
- **Art: nano-banana (already paid for)**, not dedicated pixel-art generators (too "pure pixel", paid).
  The look is "high-res pixel-ish", not strict pixel art, so no strict grid/palette pipeline. Needs a reusable
  prompt workflow/skill instead of describing the style every time.
- Second skeleton strip is consistent enough. Note: the last frame regrows the thrown arm; with the v1 rule
  "skeleton damages itself when attacking" it could stay one-armed instead.
- First Bevy step when work starts: only the hero walking in a hand-made room (no monsters).

### 2026-12-18 — timing

The owner has ~8 h/day split between university and another game (*Nocturne*, UE5 co-op puzzle). Starting a big
game now looks risky; Bevy is still pre-1.0. Possible alternatives later: wait for summer, or Godot with a friend.

Claude's view: a full roguelike in a month of vibe-coding is unrealistic; a vertical slice (one room/floor, torch,
darkness, one enemy) is roughly a month of focused work. Parking the code until summer is sensible. Engine-free
work can continue in small sessions without hurting Nocturne: the v2 design doc (EA-3) and the art workflow (EA-4).
Re-decide engine and start in summer.

## Follow-up tasks

- EA-3 — v2 design document (engine-agnostic)
- EA-4 — nano-banana asset workflow (reusable skill)
- EA-5 — Bevy prototype: hero walks in a hand-made room

# Egypt Adventure — Game Design Document (v1)

> Original university GDD, converted from `docs/archive/gdd-v1.docx`.
> This describes the design of the **v1 / `genesis`** version (console, ASCII).
> Content is kept as written; only formatting and obvious typos were fixed.
> Parts of it were never implemented (final boss, letters, experience, bats).
> The v2 design will live in a separate document.

**Design by:** Nikita Lysiuk
**Platforms:** PC (Windows and Linux)
**Rating:** T

---

## Game story

Archaeologist Piter Miller has been teaching history and archaeology for over 15 years. From time to time, the university also sends him on dangerous journeys to collect artifacts. One of these trips awaits him in Egypt. He has already visited hundreds of temples, mines and dungeons and has never seen anything out of the ordinary, except for old ruined places that are only valuable to historians. But this trip will change Piter's view of the world.

What can he expect in the ancient pyramid of Tutankhamun? Skeletons of dead Egyptians, mummies, bats and a lot of unknown mysticism, after which Piter's life will never be the same. Will Piter be able to find the artifact and not get lost forever in the pyramid?

## Gameplay

Piter explores Tutankhamun's pyramid. The pyramid consists of 3 floors; on the top floor waits the biggest threat, Tutankhamun himself, who protects the crown the hero came for.

The game is a roguelike: each floor is randomly generated, and the location of rooms, monsters, chests and stairs is unique for each session. Although Piter has never encountered mysticism before, bandits have taught him to carry a weapon, so he takes his revolver from the box under his bed. The pyramid is dark and torches are not burning everywhere, so the player has to be careful.

The player explores the floors, finds things in chests, fights enemies and searches for the crown of Tutankhamun.

## Game flow

While exploring, the player can search chests and pick up loot from dead enemies. At the start Piter has only a revolver and a torch. During the journey he meets mystical creatures that use ancient magic. The player has to find amulets, jewelry and rings that the ancient Egyptians made to protect themselves from magical forces.

The torch is not eternal: the player needs to find others to renew it. Other tomb robbers left their resources after a horrible death in the pyramid, so Piter can restock ammunition for the revolver.

## Character and control

The player is an archaeologist who has visited more than one tomb. Piter's story is difficult: he had a family, but after the death of his son his wife could not survive the loss and left him. After that he became completely immersed in his work.

- Basic movement (walking).
- A revolver that can shoot and must be reloaded.
- Picking up items from chests that improve stats or give shields.

Combat is turn-based: every entity can attack on its turn. Piter has a base step/wait speed of 10. Some creatures are faster, slower or the same.

## Enemies

The enemies fit the pyramid setting.

**Legend**

- **Health (HP)** — health of the entity.
- **Damage** — two types: physical and magical.
- **Defense** — decreases damage taken.
- **Priority** — value for the priority queue. Cooldown resets from priority. The entity with the smaller priority/cooldown acts first.
- **Dodge chance** — chance to avoid damage.

| # | Enemy | Symbol | HP | Damage (phys, mag) | Defense | Priority | Dodge |
|---|-------|--------|----|--------------------|---------|----------|-------|
| 1 | Scarab | `S` | 15 | 5.0, 0.0 | 0.1 | 1.0 | 0.05 |
| 2 | Skeleton | `K` | 30 | 20.0, 0.0 | 0.2 | 1.5 | 0.10 |
| 3 | Mummy | `M` | 50 | 30.0, 15.0 | 0.3 | 2.0 | 0.15 |
| 4 | Pharaoh's Phantom | `P` | 60 | 30.0, 15.0 | 0.4 | 3.0 | 0.25 |
| 5 | Sand Golem | `G` | 60 | 30.0, 15.0 | 0.4 | 3.0 | 0.25 |

### 1. Scarab
Small animals that bred while the pyramid stood still. Are they as safe as they look? They can only run and bite.
- In a group they deal more damage: +1.1 bonus damage per nearby scarab.

### 2. Skeleton
Ordinary skeletons, except they are alive. They were thieves who died in the pyramid searching for treasure.
- Damages itself when attacking (uses its own bones).
- Cannot heal; only takes damage.
- After death can resurrect once with half health.

### 3. Mummy
Ritually embalmed bodies brought to life by magic. They use magic to protect themselves or damage the hero.
- Regenerates 1.0 HP every turn.
- Can summon minions — little mummies (`m`) with weaker stats.

### 4. Pharaoh's Phantom
Ancient cursed creatures that must wander forever; their only goal is to protect the pyramid and drive people mad.
- Reduced physical damage taken; can be hurt only by magical damage.
- 25% chance to cast a curse (Fear effect).

### 5. Sand Golem
An ancient colossus of sand and stone that guards the desert ruins. Its body constantly shifts, raising storms; its blows are like a collapse.
- Can activate a sand shield (SandShield effect); the player has to break it first.
- Can cover the floor with sand. If it has a shield and stands on sand, the shield recovers 15 HP, once per 3 turns.

## Battle system

- **Type:** turn-based.
- **Key mechanic:** a priority queue decides the order of turns.
- **Participants:** creatures that can fight (a creature can leave the battle radius or die).

On their turn the player chooses one action: attack, use an ability or use an item. The hero aims by choosing the bullet's direction; if an enemy is within range on that vector, it is hit.

### Attack resolution

Combat uses roll-to-hit and damage rolls, influenced by the hero's attributes, equipment and the enemy's defenses.

**Hit chance**
- The attacker rolls a d20.
- The target's dodge chance is subtracted. If the result ≥ the target's armor class, the attack hits.
- Modifiers: equipped amulets (e.g. +2 to hit), target traits that change dodge chance.

Example: the hero rolls d20 with +3 from stats and amulet; the enemy has AC 15 and dodge 2.
`d20 + 3 − 2 ≥ 15` → hit.

**Damage**
- On hit, roll damage based on the weapon's range (e.g. 1d20 for 10–30 damage).
- Modifiers from amulets or weapon effects:
  - Poison: +5 damage per turn for 3 turns.
  - Fire: +1d6 damage on hit.
- `Damage = Weapon roll + Effects − Defense`

### Status effects
- Targets can have status effects (Poison, Burn).
- **Poison:** −5 HP at the start of the target's turn for 3 turns.
- **Burn:** −1 attack for the duration.
- Effects stack, each with its own timer.

### Experience points
_Not designed._

## Items and effects

| Item | Symbol | Description |
|------|--------|-------------|
| Heal potion | `p` | An ancient decoction that magically heals wounds. Heals the player over turns. |
| Bullet | `b` | Bullets for Piter's revolver. Physical and magical damage, can be increased by amulets. |
| Torch | `t` | Made by Egyptians a thousand years ago. Lighting it increases visibility range. |
| Amulets | — | Magical amulets, a gift for a pharaoh who never wore them. Damage (phys/mag), Health (max HP), Armor (defense and dodge). |
| Grenade | `g` | Handmade nail grenades. Thrown at enemies to deal damage. |
| Letter | `l` | A piece of paper with someone's story. Reveals lore. |

**Effects**
- **Fear** — phantoms scare the hero. Resets the entity's cooldown and increases priority.
- **Heal** — heals an entity by some points per turn.

## Main gameplay concepts

### 1. Core gameplay elements
The player controls Piter Miller exploring Tutankhamun's pyramid in search of an ancient artifact.
- **Genre:** roguelike, dungeon crawler, adventure.
- **Core mechanics:** exploring random levels, finding treasure, fighting enemies (mummies, skeletons, bats), collecting weapons and survival items.
- **Levels:** three floors; the final floor holds the main boss, Tutankhamun.

### 2. Game structure
- **Levels:** each level is generated anew with rooms, hidden rooms, loot and weapons.
- **Progression:** a level ends when the player finds the stairs. On the final floor the player must defeat Tutankhamun.
- **Death:** the game resets with new levels and enemies.

### 3. Unique elements
- **Random generation** for replayability and challenge.
- **Light system:** the pyramid is mostly dark; visibility is limited to lit areas. Adds a stealth element — avoid enemies in the dark.
- **Combat:** limited revolver ammo forces the player to conserve bullets and find other means of defense.

## Game world

### Pyramid of Tutankhamun
The whole game takes place inside the pyramid: three floors, each with its own atmosphere and challenges.

- **Floor 1 — Entrance Halls.** Outer chambers: narrow corridors and small rooms. Few light sources; the player relies on torches.
- **Floor 2 — Ancient Catacombs.** A maze of tombs, traps and forgotten burial chambers. Claustrophobic, with skeletons and mummies in the shadows. Rooms are larger and more complex.
- **Floor 3 — King's Chamber.** Tutankhamun guards his most prized artifact, his crown. Grand and imposing: larger rooms, elaborate traps, mystic energy.

### Connection and navigation
Linear: each floor must be completed to reach the next via stairs. No hub. The game flows from the entrance to the final showdown with Tutankhamun.

## Interface

### General layout
Entirely ASCII in the console. Arrow keys for movement, dedicated keys for interaction and inventory. Focus on clarity, simplicity and a sense of mystery.

### Game world view (center)
| Symbol | Meaning |
|--------|---------|
| `#` | Wall |
| `>` / `<` | Stairs up / down |
| `T` | Torch tile |
| `@` | Piter |
| `M` / `m` | Mummy / mummy minion |
| `K` | Skeleton |
| `S` | Scarab |
| `P` | Pharaoh's phantom |
| `G` | Sand golem |
| `b` `t` `p` `g` | Bullets, torches, heal potion, grenades |

Only areas lit by the torch are visible. The rest stays dark, shown as `.`. Explored areas light up as the player moves; others fade into shadow.

### Player stats bar (top or bottom)

```
HP: 85/100 | Ammo: 6/6 | Torch Time: 3:45
```

- **HP** — remaining health.
- **Ammo** — bullets left in the revolver.
- **Torch time** — time left before the torch burns out.

### Inventory (side panel or toggle, key `I`)
Lists everything found: relics (lore, buffs, abilities), spare torches (`Torch x3`).

```
Inventory:
1. Revolver Ammo: 6
2. Torches: 2
3. Relic: Ancient Scarab
4. Relic: Tutankhamun's Ring
```

### Text log / notes
Narrative text: notes, journal entries, Piter's thoughts, and game messages:

> "You found an old scroll! It describes a secret passage in the pyramid."
> "The torch flickers... it might burn out soon."

## Mechanics and power-ups

### Gameplay mechanics
- **Randomized dungeon layout** — new rooms, enemies and items every session.
- **Combat** — limited ammo; decide when to fight and when to avoid.
- **Torch and darkness** — torches burn out; darkness makes navigation and combat harder. Find torches or fuel.
- **Relic collection** — bonuses such as movement speed, extra ammo, or slowing enemies.

### Power-ups
- **Health potions** — restore HP.
- **Ammo pickups** — refill the revolver.
- **Torch refills** — extend the torch or give new ones.

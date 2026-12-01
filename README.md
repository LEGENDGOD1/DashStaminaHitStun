# DashStaminaHitStun

DashStaminaHitStun is a small demo showcasing my work in prototyping game mechanics. It explores dash mechanics and edge cases around energy costs, i-frame windows, and state transitions.

## Edge Cases & C++ Lessons Learned

While building the combat state and stamina C++ foundation, I ran into and resolved several state, timing, and resource edge cases:

- **Mutual-Exclusion State Gating:** Routed state changes through `TrySetState` instead of direct overwrites so actions cannot overlap illegally (such as dashing or attacking while already `Dashing` or `Staggered`), and allowed direct `Staggered -> Idle` player recovery.
- **Dash vs. Hitstun Priority & Operator Precedence:** Fixed compound `&&` / `||` transition conditions so `Dashing -> Staggered` only triggers when `!bIsInvulnerable`—keeping i-frame windows immune to hits while leaving unprotected frames interruptible.
- **Timer Cleanup on Interrupts:** Cleared active `FTimerHandle` callbacks whenever states end early or stamina reaches capacity so leftover invulnerability flags or regen timers never bleed into later states.
- **Atomic Stamina Validation & Frame Independence:** Validated and clamped deductions inside `UseEnergy` before committing actions so blocked inputs never drain stamina, initialized defaults in `BeginPlay()`, and scaled regeneration by `DeltaTime`.
- **Unreal C++ & UHT Hygiene:** Separated state authority and timers in C++ (`BlueprintCallable` for mutations, `const` `BlueprintPure` for read-only queries) from action execution, while avoiding variable/function identifier collisions.

## Engine & Blueprint Integration

Wired `CombatComponent` and `StaminaComponent` into the character, input, hazard, and overhead stamina bar Blueprints with AI guidance to test dashing, stamina drain/regen, hitstun, and i-frames in-engine.

CHECK THE OUTPUT RECORDING:

https://github.com/LEGENDGOD1/DashStaminaHitStun/raw/main/DashStaminaHtStun.mp4

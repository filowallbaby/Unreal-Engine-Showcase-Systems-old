# Madhorse Unreal Gameplay Showcase

C++ gameplay code for Unreal Engine 5.7 that I made for my portfolio. The `MadhorseGameplay` plugin has a melee combat component with combos, block and dodge, an AI controller for enemies and a base class for the combat HUD. The logic is in C++ and it sends events to Blueprint, where the animations, effects and UI are hooked up.

There is no map and no art in the repo, only the code and a small project to build it.

## Files

The code is in `Plugins/MadhorseGameplay/Source/MadhorseGameplay/` (headers in `Public`, cpp files in `Private`).

| File | What's in it |
| --- | --- |
| [MHComboSequence.cpp](Plugins/MadhorseGameplay/Source/MadhorseGameplay/Private/Combat/MHComboSequence.cpp) | combo logic: one buffered input, combo window and cooldown |
| [MHCombatComponent.cpp](Plugins/MadhorseGameplay/Source/MadhorseGameplay/Private/Combat/MHCombatComponent.cpp) | health, stamina, block, dodge, melee trace and damage |
| [MHCombatAnimNotifies.cpp](Plugins/MadhorseGameplay/Source/MadhorseGameplay/Private/Combat/MHCombatAnimNotifies.cpp) | the notifies that go in the attack montages |
| [MHEnemyAIController.cpp](Plugins/MadhorseGameplay/Source/MadhorseGameplay/Private/AI/MHEnemyAIController.cpp) | enemy sight and Blackboard keys |
| [MHCombatStatusWidget.cpp](Plugins/MadhorseGameplay/Source/MadhorseGameplay/Private/UI/MHCombatStatusWidget.cpp) | HUD widget base class |
| [Tests](Plugins/MadhorseGameplay/Source/MadhorseGameplay/Private/Tests) | automation tests |

## How it works

`FMHComboSequence` is a plain C++ class, so it doesn't need a world or a UObject. You pass it the current time and whether the attack is allowed, which means the tests can call it directly.

`UMHCombatComponent` keeps health and stamina and deals damage with `UGameplayStatics::ApplyDamage`. The melee trace only runs while an anim notify has the hit window open, and the same target can only be hit once per attack. Every attack that starts has to be finished or cancelled from the animation side (see the setup doc).

`AMHEnemyAIController` runs the Behavior Tree you give it and writes the target and its last known location to the Blackboard. For teams or factions you can override `IsHostileTarget` on the controller and `CanDamageActor` on the combat component in Blueprint.

`UMHCombatStatusWidget` binds to the combat component of the owning pawn when it's constructed and unbinds when it's destructed. If the pawn changes, call `BindToCombatComponent` again.

Blueprint setup is in [Docs/BLUEPRINT_INTEGRATION.md](Docs/BLUEPRINT_INTEGRATION.md).

## Requirements

- Unreal Engine 5.7
- Visual Studio 2022 with the Desktop development with C++ and Game development with C++ workloads
- Windows 10 or Windows 11 SDK

## Build

Open `MadhorseUnrealShowcase.uproject` and let the editor build the modules when it asks.

Engine plugins are disabled by default in the .uproject (`DisableEnginePluginsByDefault`), so the engine plugins you have installed don't get loaded unless you enable them.

To build from the command line, open PowerShell in the repo root and set the path to your engine install:

```powershell
$Env:UE_ROOT = 'C:\Program Files\Epic Games\UE_5.7'
```

Editor:

```powershell
& "$Env:UE_ROOT\Engine\Build\BatchFiles\Build.bat" MadhorseShowcaseEditor Win64 Development "$PWD\MadhorseUnrealShowcase.uproject" -WaitMutex
```

Game:

```powershell
& "$Env:UE_ROOT\Engine\Build\BatchFiles\Build.bat" MadhorseShowcase Win64 Development "$PWD\MadhorseUnrealShowcase.uproject" -WaitMutex
```

## Tests

Build the Editor target first, then run the `Madhorse.Gameplay` automation group. There are 8 tests for the combo logic (buffered and duplicate input, combo window, cooldown, max combo length and a few invalid cases) and 1 for the combat component, which checks that calling `StartBlocking` while already blocking returns false and keeps the block on. None of them need animations or a map.

```powershell
& "$Env:UE_ROOT\Engine\Binaries\Win64\UnrealEditor-Cmd.exe" "$PWD\MadhorseUnrealShowcase.uproject" -unattended -nop4 -NullRHI -NoSound -NoSplash '-ExecCmds=Automation RunTests Madhorse.Gameplay' '-TestExit=Automation Test Queue Empty'
```

Last run on Windows with UE 5.7 (15/09/2026): the Editor and Game Development builds compile and all 9 tests pass.

## Limitations

- No network replication.
- No character models, animations, sounds or Behavior Tree assets in the repo.
- The melee trace only looks for Pawn collision.
- By default `IsHostileTarget` accepts any valid actor except the enemy's own pawn, so enemies can also target each other until you override it.
- `TryDodge` only takes care of the stamina cost and the damage immunity. The dodge movement and animation have to be done in the character Blueprint.

## TODO

- More tests for the combat component (stamina, damage, `CancelAttack`)
- A small demo map and a short video of it

## Author

Filippo Franchini, junior Unreal Engine developer (C++ and Blueprints)

- Portfolio: https://filippo-franchini-portfolio.pages.dev/
- Madhorse Studio: https://www.madhorse.studio

## License

All rights reserved. You can look at the code, but you can't use it in your own projects without my written permission. See [LICENSE](LICENSE).

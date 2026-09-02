# Madhorse Unreal Gameplay Showcase

Unreal Engine 5.7 C++ project with some gameplay systems you can use from Blueprint: melee combat, an enemy AI controller and a combat HUD widget.

Only source code, there are no art assets or Marketplace plugins in the repo.

## Systems

### Combat

- Combo logic with buffered input, combo window and cooldown
- Health, stamina, block and dodge
- Damage goes through `UGameplayStatics::ApplyDamage`
- Melee sphere trace between two weapon sockets, a target can't be hit twice in the same swing
- Hit windows and the end of the attack come from anim notifies
- Blueprint events for animation, sound, VFX and UI

### Enemy AI

- `AAIController` subclass that uses AI Perception for sight
- Sight radius, peripheral vision and how long a lost target is remembered can be changed
- Starts the Behavior Tree from C++
- Writes the target, its last known location and `HasTarget` to the Blackboard
- Hostility check you can override in Blueprint

### UI

- Base widget class that listens to the combat component
- Blueprint events for health, stamina, attacks and death
- Binds to the owning pawn by itself, or you can bind it by hand

## How it works

`FMHComboSequence` is a plain C++ class with the combo logic, it doesn't need a world or a UObject. `UMHCombatComponent` has health, stamina, the timers, the melee trace and the damage. The hit windows and the end of each attack come from anim notifies (`UMHAnimNotifyState_MeleeWindow` and `UMHAnimNotify_AttackFinished`).

`AMHEnemyAIController` does the sight perception and writes the target to the Blackboard, the decisions are up to the Behavior Tree. `UMHCombatStatusWidget` passes health, stamina, attack and death events from the combat component to Blueprint.

## Blueprint setup

See [Docs/BLUEPRINT_INTEGRATION.md](Docs/BLUEPRINT_INTEGRATION.md).

## Requirements

- Unreal Engine 5.7
- Visual Studio 2022 with the Desktop development with C++ and Game development with C++ workloads
- Windows 10 or Windows 11 SDK

## Build

Open `MadhorseUnrealShowcase.uproject` in Unreal Engine and let the editor compile the modules.

Editor build from the command line:

```powershell
& "$Env:UE_ROOT\Engine\Build\BatchFiles\Build.bat" MadhorseShowcaseEditor Win64 Development "$PWD\MadhorseUnrealShowcase.uproject" -WaitMutex
```

Game build:

```powershell
& "$Env:UE_ROOT\Engine\Build\BatchFiles\Build.bat" MadhorseShowcase Win64 Development "$PWD\MadhorseUnrealShowcase.uproject" -WaitMutex
```

## Tests

The `Madhorse.Gameplay` automation group has tests for combo queueing, the combo window, window expiry, cooldown and max combo length.

```powershell
& "$Env:UE_ROOT\Engine\Binaries\Win64\UnrealEditor-Cmd.exe" "$PWD\MadhorseUnrealShowcase.uproject" -unattended -nop4 -NullRHI -NoSound -NoSplash '-ExecCmds=Automation RunTests Madhorse.Gameplay; Quit' '-TestExit=Automation Test Queue Empty'
```

Tested locally on Windows with UE 5.7: the Editor and Game Development builds compile and the 4 tests pass.

## Links

[Madhorse Studio](https://www.madhorse.studio)

## License

All rights reserved. You can look at the code, but you can't use it in your own projects without my written permission. See [LICENSE](LICENSE).

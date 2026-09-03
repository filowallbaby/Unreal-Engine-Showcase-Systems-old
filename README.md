# Madhorse Unreal Gameplay Showcase

Unreal Engine 5.7 C++ project I made to practice keeping the gameplay logic in C++ and exposing to Blueprint only what a designer needs. All the gameplay code is in the `MadhorseGameplay` plugin, the game module is basically empty.

Only source code, there are no art assets or Marketplace plugins in the repo.

## Systems

### Combat

- Combo logic with buffered input, combo window and cooldown
- Health, stamina, block and dodge
- Damage goes through `UGameplayStatics::ApplyDamage`
- Melee sphere trace between two weapon sockets, each target is hit at most once per attack
- Hit windows and the end of the attack come from anim notifies
- `CancelAttack` for montages that get interrupted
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

`FMHComboSequence` is just the combo logic, without UObject or world, so buffering and cooldown can be tested with simple automation tests.

`UMHCombatComponent` has health, stamina, the timers, the melee trace and the damage. The animation decides when damage can happen: `UMHAnimNotifyState_MeleeWindow` opens the hit window and `UMHAnimNotify_AttackFinished` ends the attack and starts the buffered one if there is one.

`CanDamageActor` and `IsHostileTarget` are BlueprintNativeEvents, so you can add teams or factions in Blueprint without touching the C++.

Blueprint setup and how to end attacks correctly: [Docs/BLUEPRINT_INTEGRATION.md](Docs/BLUEPRINT_INTEGRATION.md)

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

The `Madhorse.Gameplay` automation group has 8 tests for the combo logic: first attack, buffered and duplicate input, combo window, cooldown, max combo length and a few invalid cases.

```powershell
& "$Env:UE_ROOT\Engine\Binaries\Win64\UnrealEditor-Cmd.exe" "$PWD\MadhorseUnrealShowcase.uproject" -unattended -nop4 -NullRHI -NoSound -NoSplash '-ExecCmds=Automation RunTests Madhorse.Gameplay; Quit' '-TestExit=Automation Test Queue Empty'
```

Tested locally on Windows with UE 5.7: the Editor and Game Development builds compile and all 8 tests pass.

## Limitations

- No network replication yet.
- No models, animations, sounds or Behavior Tree assets in the repo.
- The melee trace only hits Pawn collision.
- Every attack has to end with `Notify Attack Finished` or `Cancel Attack` (see the setup doc).
- By default `IsHostileTarget` returns true for any valid actor that isn't the enemy's own pawn, so override it if you have teams.

## TODO

- Tests for the combat component (stamina, damage, cancel)
- Debug draw for the melee trace
- A small demo map and a short video of it
- Maybe try replication later

## Author

Filippo Franchini ([Madhorse Studio](https://www.madhorse.studio))

## License

All rights reserved. You can look at the code, but you can't use it in your own projects without my written permission. See [LICENSE](LICENSE).

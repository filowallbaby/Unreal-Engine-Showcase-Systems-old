# Madhorse Unreal Gameplay Showcase

A small C++ gameplay plugin from my portfolio, built for Unreal Engine 5.7. It has melee combos, stamina, blocking and dodging, an enemy AI controller and a combat HUD base. The repo contains the plugin and a project to build it. There isn't a demo level or an animation pack.

## Follow a second attack through the code

Start with [the queued-combo test](Plugins/MadhorseGameplay/Source/MadhorseGameplay/Private/Tests/MHComboSequenceTests.cpp). It starts an attack at 10.0 seconds, presses attack again at 10.1 and finishes the first one at 10.4. That second press has been saved, so the combo moves to index 1. A second buffered press wouldn't add a third attack.

[MHComboSequence.cpp](Plugins/MadhorseGameplay/Source/MadhorseGameplay/Private/Combat/MHComboSequence.cpp) makes that decision. It takes the current time as an argument, which is why the test can run without a world or a character. [MHCombatComponent.cpp](Plugins/MadhorseGameplay/Source/MadhorseGameplay/Private/Combat/MHCombatComponent.cpp) handles the part that needs a pawn: stamina, damage and the events a Character Blueprint listens for.

In Blueprint, play the montage section on **On Attack Started**. A successful **Request Attack** can mean the input was only queued. The [animation notifies](Plugins/MadhorseGameplay/Source/MadhorseGameplay/Private/Combat/MHCombatAnimNotifies.cpp) mark the frames that can deal damage and tell the component when the attack ends. If the montage gets interrupted, call **Cancel Attack**. The [Blueprint guide](Docs/BLUEPRINT_INTEGRATION.md) shows where each node and notify goes.

The [enemy controller](Plugins/MadhorseGameplay/Source/MadhorseGameplay/Private/AI/MHEnemyAIController.cpp) tracks sight and updates the Blackboard; the Behavior Tree in your project decides what the enemy does with that information. The [HUD widget](Plugins/MadhorseGameplay/Source/MadhorseGameplay/Private/UI/MHCombatStatusWidget.cpp) listens to the owning pawn's combat events. After a respawn, bind it to the new pawn's component.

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

The recorded Windows run on 15 September 2026 used UE 5.7: both Development targets built and all nine tests passed.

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

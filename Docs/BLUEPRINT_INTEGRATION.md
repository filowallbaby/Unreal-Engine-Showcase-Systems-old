# Blueprint Integration

## Combat character

1. Add `MHCombatComponent` to a Character Blueprint.
2. Make a montage section for each attack in the combo.
3. Bind `On Attack Started` and play the section that matches `ComboIndex`.
4. Put a `Madhorse Melee Window` notify state over the frames where the attack should do damage.
5. Put a `Madhorse Attack Finished` notify at the end of each attack.
6. Attack input goes to `Request Attack`.
7. Block press goes to `Start Blocking`, release to `Stop Blocking`.
8. Dodge input goes to `Try Dodge`.

By default the trace goes from the `weapon_base` socket to `weapon_tip`. You can change the socket names, the fallback trace length and the radius on the component.

Override `Can Damage Actor` in Blueprint if you need teams, factions, invulnerability or friendly fire.

### Ending an attack

`On Attack Started` fires with the combo index (starting at 0) every time an attack starts. If `Request Attack` only buffers the input it fires `On Attack Queued` instead, and the attack starts when the current one ends, if there's enough stamina. After an attack starts one of these has to happen:

- the montage ends normally and `Notify Attack Finished` gets called once (the `Madhorse Attack Finished` notify from step 5 already does this)
- the montage gets interrupted (hit reaction, state change, another montage) and you call `Cancel Attack`

If neither is called the component stays stuck in the attack. Damage is only checked between the begin and end of `Madhorse Melee Window`.

## Behavior Tree AI

1. Make a Blackboard with `TargetActor` (Object), `LastKnownLocation` (Vector) and `HasTarget` (Bool).
2. Make a Behavior Tree that uses it.
3. Make a Blueprint child of `MHEnemyAIController` and set the Behavior Tree on it.
4. Set that controller on the enemy Character Blueprint.
5. Override `Is Hostile Target` if you have teams or factions.

The controller updates all three keys from AI Perception. After losing sight it keeps the target for `ForgetTargetDelay` seconds, so the Behavior Tree can go and check the last known location.

## Combat HUD

1. Make a Widget Blueprint with `MHCombatStatusWidget` as parent class.
2. Implement `Health Changed`, `Stamina Changed`, `Attack Started` and `Death`.
3. Create the widget with the player controller as owner.

The widget binds to the combat component on the owning pawn by itself. If the pawn changes, call `Bind To Combat Component` again.

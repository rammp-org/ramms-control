# RammsControl

The control-surface model the rest of RAMMS speaks: how a robot **describes**
the controls it offers, and how any input source **drives** them.

```
RammsControl  <-  RammsCore (robot base, controllers, contributors)
              <-  RammsUI (panels, joysticks)
              <-  RammsAccess (alternative-access input; also uses RammsCore)
              <-  RammsMujocoSupport
```

It is deliberately dependency-light — `Core`, `CoreUObject`, `Engine`,
`EnhancedInput`, and nothing else. No UMG, no physics, no robot. A project can
implement a control surface without pulling in a renderer, and render one
without pulling in a simulator.

## What is in here

| file | what it is |
| --- | --- |
| `RammsControlTypes.h` | `FRammsControlAxis`, `FRammsControlSurface`, `ERammsControlKind / Units / Source` — one control, and everything a generic panel needs to render or drive it |
| `RammsControlSurfaceProvider.h` | `IRammsControlSurfaceProvider` — "here is what I offer", plus a version that changes when the answer does |
| `RammsControlSink.h` | `IRammsControlSink` — "drive this control", with source arbitration; and, C++ only, `TriggerActionAtControls` / `TriggerAtControls`: an action pressed at the robot's own controls (see below) |
| `RammsControlIds.h` | the shared Id vocabulary (`drive.forward`, `linkage.<name>.height`, …), so nobody spells them as literals |
| `RammsControlInputMap.h` | `URammsControlInputMap` — Enhanced Input actions bound to control Ids |
| `RammsControlSurfaceRegistry.h` | a world subsystem robots register with, so panels and input components find every controllable robot without naming one |

## Why it is its own plugin

It used to be a module inside the RammsUI plugin. Unreal declares plugin
dependencies per *plugin*, not per module, so every consumer of these types —
RammsCore included — had to take the whole UI plugin, its Slate surface and its
streaming dependency, to get five structs and a handful of interfaces. Nothing
in RammsCore draws a widget.

## If the editor refuses to start after this move

```
LogInit: Warning: Still incompatible or missing module: RammsControl
```

means a stale module manifest. `RammsControl` used to build into the RammsUI
plugin, and `Plugins/RammsUI/Binaries/<Platform>/UnrealEditor.modules` still
lists it after the move while the dylib it names is gone, so the engine
resolves the module to a file that no longer exists. Delete the plugin's build
output and rebuild:

```sh
rm -rf Plugins/RammsUI/Binaries Plugins/RammsUI/Intermediate
```

A clean checkout never sees this; only trees that built the old layout do.

## Using it

A robot exposes controls by implementing the provider and sink (in RAMMS,
`URammsRobotControlSurfaceComponent` does this and gathers per-component
contributors). Anything that drives a robot — a panel, a keyboard, an autonomy
client — talks to the sink by Id and never names a controller class.

### Who is at the controls

Every reflected call names its own source (`ERammsControlSource`): a Blueprint
node, a Remote Control request or a remote tool can say `Gamepad` as easily as a
gamepad can. A sink that must know a person is at the robot's own controls (in
RAMMS: only a person may undo the stop a person set) therefore does not take the
source's word for it. The robot's own controls in this process use the C++-only
entry instead:

```cpp
// A key, a gamepad button (an input component), a panel's button (a HUD):
IRammsControlSink::TriggerAtControls(Sink, Id, ERammsControlSource::Keyboard);
```

`TriggerAtControls` calls `TriggerActionAtControls` on a sink implemented in
C++ and falls back to `TriggerAction` for one implemented only in Blueprint;
`TriggerActionAtControls` forwards to `TriggerAction` unless the sink overrides
it. Neither is reflected, so nothing outside the process reaches them.

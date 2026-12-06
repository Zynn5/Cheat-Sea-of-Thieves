# 🏴‍☠️ PrivateCheat

Selected feature implementations, hooks, and cosmetic presets from a private *Sea of Thieves* internal project (`Xore`).

> [!IMPORTANT]
> **All features included in this repository are fully working and functional.**
>
> However, **these are not all the features or hooks** from the full project — only a subset is published here, and core framework/SDK/renderer files are not included, so this repository cannot be compiled standalone as-is. No setup support or implementation assistance will be provided.

> [!WARNING]
> **Disclaimer:** This repository is provided **solely for educational and reference purposes**. I take **no responsibility or liability** for how this code is used, nor for any consequences, account bans, or damages resulting from its use.

---

## 🎥 Showcase

[![Watch the showcase on YouTube](https://img.youtube.com/vi/KtD8QvTKaH0/maxresdefault.jpg)](https://www.youtube.com/watch?v=KtD8QvTKaH0)

> ▶️ [Watch on YouTube](https://www.youtube.com/watch?v=KtD8QvTKaH0)

---

## About this Project

### Architecture & Module Lifecycle
All features inherit from the `Xore::Module` base class and follow a clean, tick-driven lifecycle:

- `OnExecute(float deltaTime)` — called when the module is active and `CanExecute()` returns `true`.
- `OnDiscard(float deltaTime)` — called when `CanExecute()` returns `false` to reset or clean up state.
- `CanExecute()` — evaluated to determine whether the module should run in the current state.
- `Tick()` — drives the module's per-frame/engine tick update cycle.

### Hooks
A subset of the game hooks used to intercept and handle movement, actions, and RPCs (`Hooks/`):

- **`ActionStateMachine`** — `OnSendActionState`, `OnSendRequestAction`
- **`BoxedRpcDispatcherComponent`** — `OnSendRpc`, `OnSendClientRpc`
- **`ServerMove`** — `OnProcessEvent`

*(Additional hooks exist in the full project and are omitted from this release.)*

---

## Included Features

> [!NOTE]
> Every feature listed below is implemented and working in the codebase, though this list represents only part of the full feature set.

<details>
<summary><b>🎯 Aimbot</b> (2 modules)</summary>

- `LegitBot`
- `PlayerAimbot`

</details>

<details>
<summary><b>👁️ ESP</b> (9 modules)</summary>

- `PlayerESP`
- `ShipESP`
- `ShipwreckESP`
- `RowboatESP`
- `MermaidESP`
- `SirenESP`
- `SharkESP`
- `MobESP`
- `AnimalESP`

</details>

<details>
<summary><b>⚡ Exploits</b> (6 modules)</summary>

- `AirFreeze`
- `CannonMomentum`
- `ForceMove`
- `SkyFall`
- `SlowMotion`
- `UnderwaterWalk`

</details>

<details>
<summary><b>🛠️ Misc</b> (14 modules)</summary>

- `AnchorDropper`
- `AntiStun`
- `AutoAmmo`
- `AutoSwap`
- `ClothesSkins`
- `GrassRemoval`
- `MagicTrident`
- `NoTurbulence`
- `OldHitMarker`
- `SkinChanger`
- `Weapon`
- `WeaponsSensRemoval`
- `WireframeSails`
- `WireframeWeapons`

</details>

<details>
<summary><b>🖥️ View</b> (2 modules)</summary>

- `Fov`
- `PlayerList`

</details>

<details>
<summary><b>🌍 World</b> (13 modules)</summary>

- `FogColor`
- `MoonColor`
- `NoClouds`
- `NoFog`
- `NoFogUnderwater`
- `NoStorm`
- `PerfMode`
- `SkyColor`
- `SkyShaders`
- `SunColor`
- `TimeChanger`
- `WaterColor`
- `WireframeWater`

</details>

---

## Repository Structure

```text
PrivateCheat/
├── Features/
│   ├── Aimbot/
│   ├── ESP/
│   ├── Exploits/
│   ├── Misc/
│   ├── View/
│   └── World/
├── Hooks/          # Selected UFunction / ProcessEvent hooks
├── Other/          # Shared helpers (Aim.h, RenderBox.h)
└── Skins/          # JSON cosmetic definitions (Clothes & Guns)
```

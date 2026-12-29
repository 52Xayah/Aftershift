# Aftershift — Sunset Run

**[Download Windows x64](https://github.com/52Xayah/Aftershift/releases/tag/v0.1.0)** · **[Play in your browser](https://52xayah.github.io/Aftershift/)** · [Download the source](https://github.com/52Xayah/Aftershift/archive/refs/heads/main.zip) · [中文说明](#中文说明)

![Aftershift title screen, captured from the browser build](docs/menu.png)

Race 4.2 km before the 78-second clock runs out. The car accelerates automatically. Steer against the pull of each curve, collect cyan diamonds for boost, and avoid striped barriers. A hit costs 57% of your current speed. Running onto the shoulder limits your speed and cuts boost.

| Action | Keyboard |
| --- | --- |
| Start or retry | Enter |
| Steer | A / D or ← / → |
| Brake | S or ↓ |
| Spend boost | Hold Space |
| Pause / restart | P / R |
| Mute / fullscreen (web) | M / F |

![Seven seconds of gameplay captured from the WebAssembly version](docs/run.gif)

## Engineering

- [Race.h](Source/Aftershift/Race.h) advances steering, lateral drift, acceleration and collision checks at 120 Hz. Input edges handle restarts and pausing. Frame time is capped at 100 ms so a long stall cannot jump through a sequence of obstacles. The timer uses simulation time.
- [View.h](Source/Aftershift/View.h) projects road strips and objects with an inverse-depth scale. A quadratic bend offsets the road center at the horizon. The skyline, palms, car and HUD are drawn from primitives in a 1280 × 720 coordinate system.
- [Unreal host](Source/Aftershift/Aftershift.cpp) maps player input in an AHUD tick and batches colored triangles for UCanvas, flushing before text to preserve draw order. A custom game mode runs on the engine Entry map. No third-party art or project-specific map is needed.
- [Browser host](web/bridge.cpp) compiles the same C++ simulation and drawing routines to WebAssembly. Canvas 2D handles rasterization. The browser shell adds synthesized sound and touch input. The web build runs independently of the Unreal runtime.

## Run locally

**Windows** — Download `Aftershift-Win64.zip` from the release above, extract the whole archive, and launch `Aftershift.exe`. Leave the Engine and Aftershift folders beside it. The unsigned UE 5.7.4 Shipping build was launched on Windows with an RTX 4060 Laptop GPU. Press Alt+F4 to exit.

**Web** — Open the checked-in [index.html](index.html) directly in a desktop browser. The WASM binary is embedded. To rebuild with Python 3 and Zig 0.13 on PATH, run `python web/build.py`.

**Unreal Engine** — The project targets UE 5.7 on Windows with the Visual Studio C++ toolchain and Windows SDK. Right-click `Aftershift.uproject`, generate Visual Studio project files, then build **Development Editor / Win64**. Open the project, press Play and click inside the viewport before pressing Enter.

Alternatively, run `.\Run-Unreal.ps1` in PowerShell to build the editor target and play in a standalone game window. Add `-Editor` to open the editor instead. Supply `-EngineRoot "D:\EpicGames\UE_5.7"` for a custom install. The editor build also requires the .NET Framework SDK. This test machine used the 4.8.1 Developer Pack.

## Unreal Engine capture

![Aftershift running in Unreal Engine 5.7.4 on Windows](docs/ue57.png)

The UE 5.7.4 Development Editor target built on Windows with MSVC and Windows SDK 10.0.26100.0. In UnrealEditor game mode, Enter started the race, collisions registered and P opened the pause panel. The image above was captured with Unreal's F9 screenshot command. The title screen and GIF at the top are from the separate browser build tested in Edge.

## Tests

From the repository root, run the following in a Visual Studio x64 developer prompt.

```bat
cl /std:c++17 /EHsc /W4 tests\race.cpp /Fe:race.exe
race.exe
```

The [test driver](tests/race.cpp) checks pause and resume, boost consumption, reset, timeout, a scripted finish, collision response and travel distance at two render rates. In the MSVC run the scripted driver finished in **52.95 s** with **19 pickups** and **0 hits**. It reads the upcoming lane directly from the simulation. This is a repeatable test case, not a player record.

## 中文说明

《Aftershift》是一款复古伪 3D 公路计时赛。按 Enter 发车，A / D 转向，S 刹车，按住空格消耗氮气。收集青色菱形补能，避开红白路障。P 暂停，R 重开。

Windows 独立版可从页面顶部下载。完整解压 Aftershift-Win64.zip，双击 Aftershift.exe 即可启动。仓库包含 UE5 C++ 工程和可离线打开的网页试玩版。两端共用比赛逻辑和画面绘制代码，网页端单独提供音效与触控。已在 Windows 上用 UE 5.7.4 编译并启动游戏，验证了发车、碰撞和暂停。上方 UE 实机截图来自游戏窗口，页面开头的动图来自 Edge 网页版。

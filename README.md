# Shard Launcher

A lightweight, customizable **Minecraft: Java Edition** launcher and **Shard Client** ecosystem for **PC (Windows/Linux)** and **Android (`arm64-v8a` & `armeabi-v7a`)**, powered by a shared C++20 core.

## Features
- **3 Login Systems:** Microsoft (OAuth2 Device Code), Ely.by (`authlib-injector`), and Local (offline)
- **Volt Plus–Style Home Screen:** 3D custom skin & cape viewer with raised 3D skin layers and `.png` upload
- **Black & White Customizable Theme:** Driven by `config/colors.json` (Dark B&W and Light B&W presets)
- **Shard Client Modpack (`config/mods.json`):** Fabric FPS boost mods (Sodium, Lithium, FerriteCore, ImmediatelyFast, Entity Culling, ModernFix, Dynamic FPS) plus PvP/HUD mods (AxolotlClient, Durability Viewer, Custom Crosshair, Zoomify, Gamma Utils, MotionBlur Plus, Iris Shaders)
- **RAM Presets:** `2, 3, 4, 5, 6, 7, 8, 9, 12, 16 GB` with safe OS RAM clamping
- **Power Modes:** **Performance Mode** (tuned G1GC, full heap) and **Battery Mode** (reduced GC threads, lower initial heap)
- **Custom Mobile Controls (`config/mobile_controls.json`):** MojoLauncher-style customizable touch buttons, opacity, scaling, and joystick/D-pad layout

## Build Targets (GitHub Actions)
- **Windows x64:** `ShardLauncher-windows-x64` (`.exe`)
- **Linux x64:** `ShardLauncher-linux-x64`
- **Android 64-bit:** `ShardLauncher-android-arm64-v8a` (`libshard_core.a`)
- **Android 32-bit:** `ShardLauncher-android-armeabi-v7a` (`libshard_core.a`)

Open the **Actions** tab → click the latest green run → download your build under **Artifacts**.

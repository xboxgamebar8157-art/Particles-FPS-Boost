# Android Shader FPS Boost

A lightweight **Geode** mod for **Geometry Dash (Android 2.2081)** designed to boost FPS and eliminate frame drops in shader-heavy and Mythic levels (such as *Rage Quit* and *Imagine*).

## Features
* **Significant GPU Load Reduction:** Downscales the internal resolution of the shader render texture to `0.5x` (50%), cutting GPU workload by up to 75% during intense transitions.
* **Crisp Gameplay Visuals:** Only downscales background shader effects; your player icon, blocks, and spikes remain 100% sharp.
* **No Black Screen Issues:** Preserves the game's native shader compilation pipeline, ensuring full compatibility with Android OpenGL ES drivers.
* **Safe Mode Friendly:** Purely visual optimization—allows normal level verification and star/orb progression.

## Installation
1. Download the `.geode` file from **Releases** or the **GitHub Actions** build artifacts.
2. Launch **Geometry Dash** with [Geode](https://geode-sdk.org) installed.
3. Tap the orange **Geode** button > go to **Installed** > import/install the `.geode` file from your local storage.
4. Restart the game to apply changes

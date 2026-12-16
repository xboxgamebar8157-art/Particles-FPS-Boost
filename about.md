# Particle FPS Boost

A lightweight **Geode** mod for **Geometry Dash 2.2081** that lets you dynamically scale down particle counts to reduce particle!

## Features
* **Customizable Particle Amount (`5% - 100%`):** Scale down particle emitter counts (default `20%`) directly from the in-game settings slider without restarting the game.
* **Particle Size Scaling (`10% - 300%`):** Adjust the visual size of particles (default `100%`) so effects still look rich and visible even at lower particle counts.
* **Complete Particle Toggle:** Includes a **Disable Particles** option to completely hide all particles for maximum FPS in extreme Mythic levels.
* **Zero-Overhead Performance:** Uses cached setting listeners (`listenForSettingChanges`) to ensure zero lookup lag during gameplay.
* **Safe & Compatible:** Preserves all shaders, lighting, and level geometry with zero screen distortion.

## Installation
1. Download the `.geode` file from **Releases** or the **GitHub Actions** build artifacts.
2. Launch **Geometry Dash** with [Geode](https://geode-sdk.org) installed.
3. Tap the orange **Geode** button > go to **Installed** > import/install the `.geode` file from your local storage.
4. Restart the game, then open the mod's settings gear to adjust your preferred particle percentage.

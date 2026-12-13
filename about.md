# Android Particle FPS Boost

A lightweight **Geode** mod for **Geometry Dash (Android 2.2081)** that lets you dynamically scale down particle counts to reduce CPU lag spikes and boost FPS in effect-heavy and Mythic levels.

## Features
* **Customizable Particle Scaling:** Adjust the total particle count from `5%` to `100%` (default `20%`) directly from the in-game mod settings slider without restarting the game.
* **Global Particle Optimization:** Hooks into `CCParticleSystem` to reduce both standard particles (orbs, portals, player trails) and custom 2.2 particle triggers.
* **Preserves Gameplay & Visuals:** Keeps all shaders, lighting, and level geometry 100% intact with zero screen distortion.
* **Lightweight & Stable:** Minimalist implementation with virtually no memory overhead.

## Installation
1. Download the `.geode` file from **Releases** or the **GitHub Actions** build artifacts.
2. Launch **Geometry Dash** with [Geode](https://geode-sdk.org) installed.
3. Tap the orange **Geode** button > go to **Installed** > import/install the `.geode` file from your local storage.
4. Restart the game, then open the mod's settings gear to adjust your preferred particle percentage.

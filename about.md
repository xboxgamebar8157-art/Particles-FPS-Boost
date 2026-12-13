# Android Particle & FPS Boost

A lightweight **Geode** mod for **Geometry Dash (Android 2.2081)** designed to boost FPS and reduce CPU lag spikes in effect-heavy and Mythic levels (such as *Rage Quit* and *Imagine*).

## Features
* **80% Particle Load Reduction:** Automatically scales down particle emitter counts to `20%` (`1/5` of the original amount), significantly reducing CPU workload during intense transitions.
* **Preserves Level Aesthetics:** Keeps essential visual cues and 100% of the level's shaders, lighting, and objects intact without shrinking or distorting the screen.
* **No Black Screen or Glitches:** Works safely on top of Android OpenGL ES without modifying shader pipelines.
* **Lightweight & Stable:** Minimalist hook with virtually zero memory overhead.

## Installation
1. Download the `.geode` file from **Releases** or the **GitHub Actions** build artifacts.
2. Launch **Geometry Dash** with [Geode](https://geode-sdk.org) installed.
3. Tap the orange **Geode** button > go to **Installed** > import/install the `.geode` file from your local storage.
4. Restart the game to apply changes.

# Particle FPS Boost

A lightweight **Geode** mod for **Geometry Dash 2.2081** that lets you customize particle rendering to reduce lag in effect-heavy levels.

## Features
- **Particle Amount:** Scale down spawned particles from 5% to 100% (20% by default).
- **Max Global Particles:** Caps total active level particles on screen (`100` to `2000`) to prevent sudden lag spikes.
- **Particle Size:** Resize particles from 10% to 150%.
- **Particle Lifetime:** Make particles disappear faster (20% to 100%).
- **Keep Player Particles:** Keeps your icon's own particles visible.
- **Keep Orb & Portal Particles:** Keeps particles on orbs, pads, and portals visible for clear gameplay cues.
- **Disable Particle Glow:** Turns off additive blending on particles to reduce GPU overdraw.
- **Auto-Hide on Lag:** Smoothly hides level particles when FPS drops below your threshold.
- **Disable Particles:** Completely hides level particles.

## Compatibility
Avoid using this alongside other particle-modifying mods (such as *Infinity Particles*, *Smooth Particles*, or *No Particles* toggles in mod menus) to prevent conflicts.

## Installation
1. Download the `.geode` file from **Releases** (or the **GitHub Actions** build artifacts).
2. Launch **Geometry Dash** with [Geode](https://geode-sdk.org) installed.
3. Open the **Geode** menu > go to **Installed** > import/install the `.geode` file from your local storage.
4. Restart the game, then tap the mod's settings icon to customize your particle preferences.

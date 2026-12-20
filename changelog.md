# v1.0.4
- **Show Particle Count:** Added a live on-screen particle counter in the top-left corner during gameplay with color-coded cap warnings.
- **Particle Opacity (`10%` - `100%`):** Added slider to adjust level particle transparency for clearer gameplay visibility.
- **Disable in Level Editor:** Automatically disables particle reductions while editing levels in the Level Editor.

# v1.0.3
- **Max Global Particles (`100` - `2000`):** Caps total active level particles on screen at once to prevent sudden lag spikes in effect-heavy levels.
- **Keep Orbs, Pads and Portals Particles:** Keeps particles from orbs, pads, and portals visible even when level particles are reduced or disabled.
- **Disable Particle Glow:** Switches particles from additive glow blending to normal blending to reduce GPU overdraw on lower-end devices.

# v1.0.2
- Added Keep Player Particles option.
- Added Particle Lifetime slider (`20%` - `100%`).
- Added Auto-Hide on Lag with FPS threshold slider.

# v1.0.1
- Added Disable Particles toggle.
- Added Particle Size slider (`10%` - `150%`).
- Fixed particles staying hidden when toggling Disable Particles mid-level.

## v1.0.0
- Initial release with Particle Amount slider.

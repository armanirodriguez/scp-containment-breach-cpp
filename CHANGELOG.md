# Changelog

Changes to gameplay and presentation relative to SCP - Containment Breach v1.3.11. Code restructuring that keeps the game the same is not listed.

## Unreleased

### Fixed

- **Smoke and gas are visible again.** In v1.3.10 an automatic PNG optimisation re-saved seven images in greyscale or palette form. The game's image loader drops the transparency of those formats, which made the dark gas from leaking pipes and vents, SCP-106's smoke and bullet puffs invisible. The steam came out dimmer and the coin opaque. The original RGBA images are restored (`GFX/smoke.png`, `smoke2.png`, `blooddrop1.png`, `blooddrop2.png`, `items/coin.png`, `menu/QuickLoading.png`, `map/Logo_of_the_SCP_Foundation.png`); their visible pixels are identical to the re-saved ones.
- **Taking off night vision goggles brings the normal darkness back after switching goggle types.** Putting on one type of goggles while wearing another saved the goggles' fog distance as the normal one, so after taking them off the fog stayed far out for the rest of the game, saves included. Switching now restores the normal fog distance first, as the gas mask, the hazmat suit and SCP-1499 already did.
- **SCP-1025's asthma slows an exhausted player down instead of speeding them up.** While the stamina was negative after running out, the slowdown's smoothing value went negative, so walking sped up and the player lurched forward just before the stamina recovered. Exhaustion now gives the strongest slowdown.

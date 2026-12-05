# Changelog

Changes to gameplay and presentation relative to SCP - Containment Breach v1.3.11. Code restructuring that keeps the game the same is not listed.

## Unreleased

### Fixed

- **Smoke and gas are visible again.** In v1.3.10 an automatic PNG optimisation re-saved seven images in greyscale or palette form. The game's image loader drops the transparency of those formats, which made the dark gas from leaking pipes and vents, SCP-106's smoke and bullet puffs invisible. The steam came out dimmer and the coin opaque. The original RGBA images are restored (`GFX/smoke.png`, `smoke2.png`, `blooddrop1.png`, `blooddrop2.png`, `items/coin.png`, `menu/QuickLoading.png`, `map/Logo_of_the_SCP_Foundation.png`); their visible pixels are identical to the re-saved ones.
- **SCP-966's exhaustion messages show again.** When an instance's echo starts to drain your stamina, you now get one of its four messages ("You feel exhausted." and the like). The code set the stamina effect to 2.0 on the line before testing whether it was below 1.5, so they could never appear.

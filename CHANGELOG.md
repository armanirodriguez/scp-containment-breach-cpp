# Changelog

Changes to gameplay and presentation relative to SCP - Containment Breach v1.3.11. Code restructuring that keeps the game the same is not listed.

## Unreleased

### Fixed

- **Smoke and gas are visible again.** In v1.3.10 an automatic PNG optimisation re-saved seven images in greyscale or palette form. The game's image loader drops the transparency of those formats, which made the dark gas from leaking pipes and vents, SCP-106's smoke and bullet puffs invisible. The steam came out dimmer and the coin opaque. The original RGBA images are restored (`GFX/smoke.png`, `smoke2.png`, `blooddrop1.png`, `blooddrop2.png`, `items/coin.png`, `menu/QuickLoading.png`, `map/Logo_of_the_SCP_Foundation.png`); their visible pixels are identical to the re-saved ones.
- **SCP-966 can follow you through the maintenance tunnels.** When the tunnel waypoints were linked, the link back from each neighbour was written into the wrong slot and overwrote one of the neighbour's other links, so about a third of the routes between two tunnel points were missing. A 966 chasing a player it could not see found no route and stood still; now every link goes both ways. Custom maps' tunnels had the same slip.
- **Ulgrin's "escort terminated" line plays when his squad shoots you in the intro.** A 2016 update renumbered the guards' kill state from 1 to 11 but left the check for this voice line testing 1, so it never played. It now plays when you are shot for refusing the escort or for refusing to enter the chamber.

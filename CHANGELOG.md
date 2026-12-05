# Changelog

Changes to gameplay and presentation relative to SCP - Containment Breach v1.3.11. Code restructuring that keeps the game the same is not listed.

## Unreleased

### Fixed

- **Smoke and gas are visible again.** In v1.3.10 an automatic PNG optimisation re-saved seven images in greyscale or palette form. The game's image loader drops the transparency of those formats, which made the dark gas from leaking pipes and vents, SCP-106's smoke and bullet puffs invisible. The steam came out dimmer and the coin opaque. The original RGBA images are restored (`GFX/smoke.png`, `smoke2.png`, `blooddrop1.png`, `blooddrop2.png`, `items/coin.png`, `menu/QuickLoading.png`, `map/Logo_of_the_SCP_Foundation.png`); their visible pixels are identical to the re-saved ones.
- **SCP-966's exhaustion messages show again.** When an instance's echo starts to drain your stamina, you now get one of its four messages ("You feel exhausted." and the like). The code set the stamina effect to 2.0 on the line before testing whether it was below 1.5, so they could never appear.
- **SCP-106 no longer vanishes right in front of you at the end of a long chase.** v1.3.11 meant to stop him disappearing while the player is close, but Blitz's `Not` applies to the whole `Not EntityInView(...) And dist > 5`, so he vanished whenever he was out of view or within 5 units. He now gives up only when he is out of view and more than 5 units away.
- **SCP-096 reacts before it starts crying when you see its face while it stands or walks.** v1.3.11 renumbered 096's animation frames, and this trigger still pointed at the crying loop, which skipped the reaction animation (frames 677-736) and made 096 charge about 2.8 seconds sooner. The trigger now goes through the get-up state, as the room2servers event already does.
- **SCP-939 gives up on your last known position after a second at any frame rate.** Its countdown was stored as a whole number, so above 140 FPS (a 144 Hz or faster monitor with vsync, the default) subtracting the frame time rounded back to the same value: a 939 that had seen you kept attacking the spot where it last saw you, hurting you anywhere in the room, and never went back to patrolling. The countdown now runs in a float; at 70 FPS nothing changes.
- **SCP-049 returns from its idle period two rooms away from you, not in your room.** Since v1.3.11, 049 comes back in a neighbour of a neighbour of your room, but the search did not skip your own room, which is every neighbour's neighbour. In many layouts 049 popped up in the middle of the room you were standing in.
- **SCP-860-2 no longer appears among the trees in plain sight.** When it shows itself briefly in the forest, it is meant to choose a spot you are not looking at. Since v1.2.4 the code tested whether the monster was in view while it was still parked far below the forest, so the test always passed. The candidate spot is now tested.

# Changelog

Changes to gameplay and presentation relative to SCP - Containment Breach v1.3.11. Code restructuring that keeps the game the same is not listed.

## Unreleased

### Fixed

- **Smoke and gas are visible again.** In v1.3.10 an automatic PNG optimisation re-saved seven images in greyscale or palette form. The game's image loader drops the transparency of those formats, which made the dark gas from leaking pipes and vents, SCP-106's smoke and bullet puffs invisible. The steam came out dimmer and the coin opaque. The original RGBA images are restored (`GFX/smoke.png`, `smoke2.png`, `blooddrop1.png`, `blooddrop2.png`, `items/coin.png`, `menu/QuickLoading.png`, `map/Logo_of_the_SCP_Foundation.png`); their visible pixels are identical to the re-saved ones.
- **Taking off night vision goggles brings the normal darkness back after switching goggle types.** Putting on one type of goggles while wearing another saved the goggles' fog distance as the normal one, so after taking them off the fog stayed far out for the rest of the game, saves included. Switching now restores the normal fog distance first, as the gas mask, the hazmat suit and SCP-1499 already did.
- **SCP-1025's asthma slows an exhausted player down instead of speeding them up.** While the stamina was negative after running out, the slowdown's smoothing value went negative, so walking sped up and the player lurched forward just before the stamina recovered. Exhaustion now gives the strongest slowdown.
- **Eyedrops can no longer be used while wearing night vision goggles, and the game says why.** The check for headgear set its message but neither showed it nor refused the item, so all three kinds of eyedrops worked with goggles on. They are now refused with "You can't use that item while wearing headgear.", like the hazmat suit and gas mask refusals. The super night vision goggles still get through, because of a separate quirk that also affects the other headgear checks.
- **SCP-1025's appendicitis warns the player.** "Your stomach is aching." and "The pain in your stomach is becoming unbearable." were never shown on their own, and for about half a minute after each threshold they replaced the text of any other message. Each now shows once, for four seconds, when the condition gets worse.
- **Trying a new cigarette no longer shows a red "Blitz3D Error!" message.** Two of the six lines throw the cigarette away, and the game then wrote to the deleted item, which showed the error message for 20 seconds instead of the line and wrote an error log. The line is shown now.
- **SCP-294 drinks with fractional injury values work as written.** The "damage" value was read as a whole number, so "Aloe Vera" and "Cactus" healed nothing, "Me" and "Myself" did no harm, and "Pain" and "Agony" gave 1 injury instead of 1.5 (and so did not make the player bleed).

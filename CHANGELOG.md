# Changelog

Changes to gameplay and presentation relative to SCP - Containment Breach v1.3.11. Code restructuring that keeps the game the same is not listed.

## Unreleased

### Fixed

- **Smoke and gas are visible again.** In v1.3.10 an automatic PNG optimisation re-saved seven images in greyscale or palette form. The game's image loader drops the transparency of those formats, which made the dark gas from leaking pipes and vents, SCP-106's smoke and bullet puffs invisible. The steam came out dimmer and the coin opaque. The original RGBA images are restored (`GFX/smoke.png`, `smoke2.png`, `blooddrop1.png`, `blooddrop2.png`, `items/coin.png`, `menu/QuickLoading.png`, `map/Logo_of_the_SCP_Foundation.png`); their visible pixels are identical to the re-saved ones.
- **SCP-966 can follow you through the maintenance tunnels.** When the tunnel waypoints were linked, the link back from each neighbour was written into the wrong slot and overwrote one of the neighbour's other links, so about a third of the routes between two tunnel points were missing. A 966 chasing a player it could not see found no route and stood still; now every link goes both ways. Custom maps' tunnels had the same slip.
- **Ulgrin's "escort terminated" line plays when his squad shoots you in the intro.** A 2016 update renumbered the guards' kill state from 1 to 11 but left the check for this voice line testing 1, so it never played. It now plays when you are shot for refusing the escort or for refusing to enter the chamber.
- **The headphone guard in the intro reacts consistently when you run past him.** He is meant to open fire when you come within 3.5 of him while both escorts are more than 5 away, but the test for the second escort had lost its "> 5", so the rounded distance itself was used as a yes or no: he only reacted while that distance was odd, even with the escort right beside him. The distance is compared again.
- **SCP-970's corridor locks its doors while an MTF unit is near you.** Every 5 s the room locks two of its doors if SCP-173 or SCP-106 is within 8 of you, and it then checks each MTF unit; but that check measured the distance to SCP-173 again, so the MTF part never did anything. It now measures the distance to the unit (dead units do not count).
- **SCP-205's big screen no longer picks up SCP-079's SCP-895 broadcast.** After you have been in SCP-895's room with its camera lever up, SCP-079 could later show the 895 feed on the chamber screen of SCP-205, with its sanity drain and the pull on your view. The regular broadcast check always left that screen (and SCP-106's) out; the check in 895's room only left out 106's. It now leaves out both.

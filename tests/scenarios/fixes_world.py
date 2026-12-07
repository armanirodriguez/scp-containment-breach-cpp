# Demonstrations of the world bug fixes in CHANGELOG.md: one segment per fix, from a new game with seed path1.
# "python tests/scenarios/fixes_world.py" writes fixes_world.txt and .ini; each segment was recorded with the build
# before its fix, so "regress.py check" shows the fix there (README: Regression checks).
from make import S

s = S('fixes_world')
s.menu()
s.new_game(name='fixes')
s.con('debughud on', 'godmode on', 'disable106')

# Maintenance tunnels: room2tunnel is at (24, 80), its tunnel grid has 2-unit cells at y 8.2. A chasing 966 is
# spawned in cell (11, 10); the player waits round the corner in cell (8, 8). Before the fix the waypoint graph
# lacked links on that route, FindPath found none (stdout "no route found") and the 966 stood still. Now it walks
# over and attacks.
s.con('teleport room2tunnel').add('wait 500')
s.con('tele 46 8.3 100', 'spawn 966 8', 'tele 40 8.3 96').log('A1 966 chasing from (46, 100), player at (40, 96)')
s.add('wait 15000').log('A1 15 s later').shot('a1_tunnel')
s.pause().click(659, 529).add('wait 900').click(659, 356).add('wait 2000')   # Quit, Quit (without saving)

# The intro (a new game with the intro ticked), escort refused: the event state skips the paper and the leaflet, the
# guard opens the cell after his line (about 11 s), the player steps out and west and waits there until Ulgrin's
# squad shoots him. Ulgrin's "EscortTerminated" line now plays on the first frame after the death (the file starts
# with 3.2 s of silence, so the sound differs from about 3.2 s after the death).
s.new_game(name='fixes2', extra=[(316, 348)])
s.add('wait 9000')
s.con('debughud on', 'seteventstate keep keep 170')
s.look(right=-60)                                     # north, the cell door
s.add('wait 11000')
s.hold(17, 2100).log('B1 out of the cell')
s.look(right=-90)
s.hold(17, 3500).log('B2 refusing the escort')
s.add('wait 34000').log('B3 shot by the squad, about 4.5 s after the death').shot('b3_dead')
s.add('wait 2500').click(659, 396).add('wait 3000')  # the death menu: Quit to Menu

# The intro again (the tick is still set), the escort started; the player waits west of the cell, then sprints west
# to the headphone guard at (-24.4, 140.3). He now opens fire as soon as the player is within 3.5 of him and both
# escorts are more than 5 away; before, the second escort's distance was used as a number, so at a rounded 14 he
# held his fire until it reached 13 (odd), about 1 s later.
s.new_game(name='fixes3')
s.add('wait 9000')
s.con('debughud on', 'seteventstate keep keep 170')
s.look(right=-60)
s.add('wait 11000')
s.hold(17, 2100)
s.look(right=-90)
s.hold(17, 3500).log('C1 west of the cell, escort starting')
s.add('wait 2500')
s.hold([42, 17], 5000, settle=0).log('C2 sprinted to the headphone guard')
s.add('wait 3000').log('C3 shot').shot('c3_shot')
s.add('wait 6000').click(659, 396).add('wait 3000')  # the death menu: Quit to Menu

# A new game without the intro (the tick is cleared). SCP-970's corridor (room2storage at (120, 120)) with an MTF
# unit spawned beside the player, who stands between doors 1 and 2 and clicks door 1. The room now locks doors 1 and
# 4 while an MTF unit is within 8 of the player ("The door appears to be locked."; the save holds the locks); before,
# the MTF test measured the distance to SCP-173 and the door opened.
s.new_game(name='fixes4', extra=[(316, 348)])
s.con('debughud on', 'godmode on', 'notarget on', 'teleport room2storage', 'spawn mtf', 'tele 117.6 0.3 120.4')
s.add('wait 1200', 'frames 3', 'mouse 1 click', 'wait 1000').log('D1 clicked door 1 with an MTF unit near').shot('d1')
s.key(63).add('wait 1000').log('D2 saved')

# SCP-895's room (its lever starts up, so 079 may broadcast the 895 feed), then SCP-205's chamber. The lever no
# longer gives room205's big screen the broadcast either, as the timed check never did: its camera stays out of the
# 079 broadcast code, which draws Rand every frame while the screen is out of sight, so the random stream differs from
# the arrival in room205 on (SCP-173's next position, the blink timer).
s.con('teleport coffin').add('wait 1500').log('E1 in the 895 room, lever up')
s.con('teleport room205').add('wait 3000').log('E2 in room205').shot('e2_room205')

# The server room with the generator (room2servers at (48, 56), angle 90), its 096 scene skipped by the event state.
# The player pulls the fuel pump lever and leaves the generator off: the hum level (the debug HUD's "state3") now
# stays at 0; before, Min instead of Max sent it below 0 at 0.156 a second, which delayed the hum once the generator
# was switched on.
s.con('teleport room2servers', 'seteventstate 3500 0 0', 'tele 44.88 0.302 52.81')
s.look(right=29, down=25)                             # the fuel pump lever, in reach (hand icon)
s.add('wait 1000', 'mouse 1 down', 'frames 2')
for y in (380, 400, 420, 440, 460):                   # drag it up
    s.add(f'mousemove {s.mx} {y}', 'frames 1')
s.add('frames 2', 'mouse 1 up')
s.my = 460
s.add('wait 1000').log('F1 fuel pump on, generator off')
s.add('wait 3000').log('F2 3 s later').shot('f2_servers')

# SCP-970's corridor again: ten times the event state is set to 1 and the player is put past local x 730, so each
# loop makes it 2, the step that empties a random inventory slot. The inventory holds the leaflet (slot 0) and
# Document SCP-173 (slot 1). The slot is now drawn from 0-9 like the step at state 30; before, Rand(10) gave 1-10, so
# slot 0 could never be emptied and slot 10, outside the inventory, was drawn one time in ten. It is the same single
# draw, now one lower, so the first draw of 0 or 1 empties a different slot (the hover names show which).
s.con('teleport room2storage').add('wait 500')
for _ in range(10):
    s.con('seteventstate 1 keep keep', 'tele 122.9 0.3 120.4').add('frames 5')
s.log('G1 ten loops through the corridor')
s.inventory(('hover', 0), ('hover', 1)).log('G2 inventory slots 0 and 1').shot('g2_inventory')
s.add('key 15 tap', 'wait 500')

# Gate B (exit1 at (88, 16), angle 180), opened as SCP-079 would ("unlockexits b"), with the warhead lever off for
# ending B3. The player stands on the surface at the point that starts the battle, then the event state skips to just
# before the warheads fail. Ending B3 now sends the MTF units to hunt the player, with the detection line when one is
# within 3; before, the unlock flag was still in the event's third state, which B3 reads as its detection timer, so
# the player froze at once and was shot 500 ticks later with no search.
s.con('notarget off', 'unlockexits b', 'toggle_warhead_lever', 'teleport exit1').add('wait 1000')
s.con('tele 71.0 42.4 10.75')
s.add('wait 2000', 'key 57 tap', 'wait 1000').log('H1 on the Gate B surface')
# The camera shakes briefly with each explosion of the battle (0.6 s, 3.2 s, 6.1 s, 10.8 s, ...) and is still in
# between. Before, a typo in the 10.8 s entry ("state < 10.8 s and state < 10.9 s" for "> 10.8 s") caught every
# moment before 10.8 s that the earlier entries missed, so the camera shook without a break from 0.7 s to 10.9 s.
s.add('wait 9000').log('H2 9 s into the battle')
s.add('wait 3000').log('H2b 12 s into the battle')
s.con('seteventstate 5200 keep keep')
s.add('wait 3000').log('H3 ending B3, MTF units out').shot('h3_b3')
s.add('wait 8000').log('H4 shot by the MTF').shot('h4_b3')
# The end screen (THE END, its statistics and buttons); until the fix of its AchievementsMenu test it showed the death
# menu here, whose Quit to Menu this segment clicked at (659, 396). Now MAIN MENU, and a key ends the credits at once:
# NEW GAME comes as many frames after the click as before ("wait 3000" took 179 here), so the games below keep their
# clock; what the random stream gives them before their seed (the access code, the custom map's seed) differs.
s.add('wait 16000').click(675, 452)                   # MAIN MENU: the credits
s.key(57).add('frames 174')                           # any key ends them: the main menu

# The airlock (room2gw; seed a has one, at (32, 128), angle 270). After the intro's wake-up the player stands at its
# trigger, looking up at the gas nozzles. The doors shut and gas sprays from 3 s; it now stops at 5.5 s and the doors
# open at 7 s. Before, the stop test read the event's first state (1 while the airlock runs) instead of its timer, so
# the gas sprayed until the doors opened.
s.new_game(seed='a', name='fixes5')
s.add('wait 9000')
s.con('debughud on', 'godmode on', 'notarget on', 'teleport room2gw', 'tele 32.0 0.302 126.66')
s.look(down=-40)
s.add('wait 500').log('I1 in the airlock, doors shutting')
s.add('wait 6000').log('I2 6.8 s in').shot('i2_airlock')
s.add('wait 2000').log('I3 doors open')

# SCP-1162 (room1162 at (16, 104), angle 0), with all five "nostalgia" items already in the facility (spawned here).
# The player holds one item (the leaflet at first) and uses 1162 a dozen times, picking up what comes out each time.
# When the drawn slot is empty, 1162 looks for the first item and may roll a nostalgia item on the way; if that item
# already exists it now gives the normal outcome for the slot (a trade for the held item). Before, the search went on
# past the item, so a later empty slot could turn the trade into 5 injuries and a free item (and, with an empty
# inventory, leave a trade pending on an empty slot, which in v1.3.11 stops the game with "Object does not exist").
s.con('spawnitem lost key', 'spawnitem disciplinary hearing dh-s-4137-17092', 'spawnitem coin', 'spawnitem movie ticket',
      'spawnitem old badge')
s.con('teleport room1162', 'tele 19.4 0.302 101.5')
s.look(right=-85, down=67)                            # facing 1162, in reach
s.add('wait 1000').log('J1 at SCP-1162')
for i in range(12):
    s.add('mouse 1 click', 'wait 700').log(f'J2 use {i + 1}')
    s.add('mouse 1 click', 'wait 700').log(f'J2 pick up {i + 1}')
s.inventory(('hover', 0), ('hover', 1), ('hover', 2)).log('J3 inventory').shot('j3_inventory')
s.add('key 15 tap', 'wait 500')

# SCP-1499's dimension after a quick load (new game, saved, "Load Game" from the pause menu). The player puts on
# SCP-1499, stands in the church aisle at (10, 8.9) and walks south into the first block of praying SCP-1499-1
# (z 3.4-7.4). Its invisible blocker (a mesh the room keeps in its lever slot 1) now stops him at its edge; before,
# loading tipped that mesh 78 degrees as if it were a lever pulled down, so he walked through the crowd.
s.pause().click(659, 529).add('wait 900').click(659, 356).add('wait 2000')   # Quit, Quit (without saving)
s.new_game(name='fixes6')
s.con('godmode on', 'notarget on')
s.key(63).add('wait 1000').log('K1 saved')
s.pause().click(659, 370, 2)                          # Load Game
s.loaded('K2 loaded')
s.con('debughud on')
s.pick('scp-1499')
s.inventory(('use', 2)).add('wait 4000').log('K3 in the SCP-1499 dimension')
s.con('tele 10 800.5 8.9').add('wait 1000').log('K4 in the church aisle')
s.look(right=-90)                                     # south
s.hold(17, 2500).log('K5 walked south into the crowd').shot('k5_crowd')

# The closet room (room2closets at (32, 128), angle 270). The player stands at the shelf with the batteries and clicks
# the nearest item. The clipboard (with the hidden SCP-1048-A report) was created at its spot for an unturned room
# and never parented to the room (the key card was parented twice), so it stayed behind when the room was turned and
# the click took a battery. They now turn with the room and lie on the shelf above the batteries, and the click
# takes the report.
s.pause().click(659, 529).add('wait 900').click(659, 356).add('wait 2000')   # Quit, Quit (without saving)
s.new_game(name='fixes7')
s.con('debughud on', 'godmode on', 'notarget on', 'teleport room2closets', 'tele 30.125 0.3 126.0')
s.look(right=-15, down=10)                            # south, the shelf
s.add('wait 1000').log('L1 facing the shelf').shot('l1_shelf')
s.add('mouse 1 click', 'wait 1000').log('L2 clicked the nearest item')
s.inventory(('hover', 2)).log('L3 the item picked up')
s.add('key 15 tap', 'wait 500')

# The maintenance tunnel elevator (room2tunnel at (24, 80), angle 0; its first cabin faces 180, the cabin at the
# tunnel end 270). The player rides down from inside the cabin (the button by the door), turns to the button in the
# tunnel cabin, rides back up and walks forward. On the way down the facing turns with the cabin (49.4 to 139.4); on
# the way back it now turns back the same way (152.9 to 62.9), so the player faces the button by the open door again
# and walks up to it (x 25.3). Before, the return used the outbound formula and turned him 180 degrees the wrong way
# (to -117.1), and he walked into the back wall (x 27.0).
s.pause().click(659, 529).add('wait 900').click(659, 356).add('wait 2000')   # Quit, Quit (without saving)
# SCP-106 is disabled: if it is within 4 m when the game is paused, STOP HIDING closes the pause menu below.
s.new_game(name='fixes8')
s.con('debughud on', 'godmode on', 'notarget on', 'disable106', 'teleport room2tunnel', 'tele 25.6 0.3 82.9')
s.look(right=115.5, down=20)                          # the cabin button
s.add('wait 1000').log('M1 in the elevator, facing its button')
s.add('mouse 1 click', 'wait 12000').log('M2 down at the tunnel')
s.look(right=-13.5)                                   # the tunnel cabin's button
s.add('wait 500', 'mouse 1 click', 'wait 12000').log('M3 back up')
s.look(down=-20)
s.hold(17, 1500).log('M4 walked forward').shot('m4_elevator')

# SCP-294 (room2cafeteria at (112, 40), angle 180), with the two quarters counted as paid (event state 2). The player
# types GIN on the keypad (alpha 0.2 in Data/SCP-294.ini), looks at the cup in the dispenser, saves, quick-loads and
# saves again. Loading now restores the liquid's alpha; before, it was read into an integer and rounded to 0, so the
# liquid vanished (14 fewer triangles drawn after the load) and the next save kept alpha 0.0.
s.pause().click(659, 529).add('wait 900').click(659, 356).add('wait 2000')   # Quit, Quit (without saving)
s.new_game(name='fixes9')
s.con('debughud on', 'godmode on', 'notarget on', 'teleport room2cafeteria', 'seteventstate keep 2 keep',
      'tele 105.8 -1.0 41.25')
s.look(right=75)                                      # west, SCP-294
s.add('wait 1000', 'mouse 1 click', 'wait 500').log('N1 using SCP-294')
for x, y in ((504, 466), (610, 430), (539, 503)):     # G, I, N on the keypad
    s.click(x, y)
s.click(681, 466)                                     # dispense
s.add('wait 6000')
s.look(down=40)                                       # the cup in the dispenser
s.add('wait 500').log('N2 a cup of gin')
s.key(63).add('wait 1000').log('N3 saved')
s.pause().click(659, 370, 2)                          # Load Game
s.loaded('N4 loaded')
s.con('debughud on')
s.add('wait 500').log('N5 the cup after loading').shot('n5_cup')
s.key(63).add('wait 1000').log('N6 saved again')

# The Map Creator's Example map (the first in the list): its lockroom2 at (144, 40), angle 270. Each of the six
# passes of the room's decal loop places a blood pool and two blood drops, and was meant to give the drops a size of
# 0.1-0.6; the drops were never assigned, so they stayed at full size (1.0) and the pool was resized instead. The
# player stands away from SCP-096 (at the centre), looks down at the floor and quick-saves (the decal sizes are in
# the save).
s.pause().click(659, 529).add('wait 900').click(659, 356).add('wait 2000')   # Quit, Quit (without saving)
s.click(252, 225).click(168, 534, 10).click(442, 302, 10)   # NEW GAME, Load map, Example.cbmap2
s.typebox(287, 285, 'fixes10')
s.click(463, 534, 2)
s.loaded('IN_GAME fixes10')
s.con('debughud on', 'godmode on', 'notarget on', 'teleport lockroom2', 'tele 145.4 0.3 41.4')
s.look(down=89)
s.add('wait 1000').log('O1 the lockroom2 floor').shot('o1_lockroom2')
s.key(63).add('wait 1000').log('O2 saved')
s.look(down=-89)

# The same map's maintenance tunnels (room2tunnel at (88, 88)): the corner piece at (1, 8) in the Map Creator is the
# tunnel cell at (122, 104). Corner lights were meant to hang at 412 like those of the generated tunnels, but the
# corridor case also caught corners and put them at 368. The player stands in the next cell, facing the corner, and
# looks up at its light.
s.con('teleport room2tunnel', 'tele 122.0 8.3 106.0')
s.look(down=-18)
s.add('wait 1500').log('O3 the light of a tunnel corner').shot('o3_corner')

s.save()

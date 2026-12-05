# Demonstrations of the NPC bug fixes (CHANGELOG.md, Unreleased / Fixed): one segment per fix, from a new game on
# seed path1. Run "python tests/scenarios/fixes_npcs.py", then record or check "fixes_npcs" with tools/regress.py.
from make import S

# Save is bound to F12 (scancode 88): the game's start message now reads "Press F12 to save.", where the key name
# table had no name for it ("Press  to save.").
s = S('fixes_npcs', **{'binds.Save key': '88'})
s.menu()
s.new_game(name='fixnpc')
s.con('debughud on', 'godmode on', 'notarget on').add('wait 6000')   # "Press F12 to save." fades out

# SCP-966's echo drains stamina: one of its exhaustion messages now shows. 1.5 units away in room2's corridor, so the
# "breathing right next to you" message (within 1 unit) does not take the message slot first.
s.con('tele 89.5 0.3 128', 'spawn 966 1', 'tele 88 0.3 128').add('wait 1500').log('966 echo').shot('966_echo')
s.add('wait 1500')

# SCP-106 at the end of a long chase (State -3600, past its Rand(-3500, -3000) give-up point) 3 units in front of the
# player, in view: it no longer vanishes while it is in view or within 5 units.
s.look(right=-105)                                                    # yaw 165 -> -90, facing +x along the corridor
s.con('tele 91.5 0.3 128', 'spawn 106 -3600', 'tele 88.5 0.3 128').add('wait 1500').log('106 in view').shot('106')
s.add('wait 1500').con('disable106')

# SCP-096 standing (State 5, faces +z) in room2scps2's corridor, the player 3 units to its +z, facing away while
# it stands up, then turning to see its face: it now plays its 677-736 reaction (State 1) before crying (State 2).
s.look(right=-90)                                                     # yaw 0, facing +z
s.con('tele 120 0.3 110.5', 'spawn 096', 'tele 120 0.3 113.5', 'notarget off').add('wait 6500')
s.look(right=180).add('wait 1000').log('096 triggered').shot('096')
s.add('wait 2500').log('096 crying').con('notarget on')

# SCP-372 appears during a blink (Rand(50) a frame while the eyes are shut), 1.5-2 units away within 90 degrees of
# where the player faces. Facing -x along the corridor of the room2 at (40, 128), it now appears in front instead of
# behind, so it is seen and darts away. (Spawning it grants its achievement at once: it starts inside the player.)
s.look(right=90)                                                      # yaw 90, facing -x
s.con('tele 40 0.3 128', 'spawn 372').log('372 blinks')
s.add(*['key 57 tap', 'wait 500'] * 10).log('372 after ten blinks')

# An MTF unit containing SCP-173 (State 2) calls out "Blinking!" when it blinks while facing 173 (every 10-15 s).
# The alarm event of room "start" pins SCP-173 there until the intro scene has run, so end that event first. 173
# wanders (notarget), the MTF hears it, walks up to it and holds it for 15 s; its second blink falls in that time.
s.look(right=180)                                                     # yaw 90 -> -90, facing +x
s.con('teleport start', 'seteventstate 2000 1 11', 'tele 90.5 0.3 128', 'spawn 173', 'tele 87.5 0.3 128',
      'spawn mtf', 'tele 85 0.3 128').log('mtf and 173')
s.add('wait 16000').log('173 contained')

# An MTF unit that guns down an SCP-049-2 instance confirms the kill (Player0492_2.ogg). The wait lets the first
# unit finish holding 173 (while one unit is in State 2 it pulls every other unit into it). In the room2 at
# (40, 128), the instance is 2.5 units ahead of the new unit along the corridor, the way it starts walking.
s.add('wait 2000')
s.con('tele 42.5 0.3 128', 'spawn 049-2', 'tele 40 0.3 128', 'spawn mtf', 'tele 38.5 0.3 128').log('mtf and 049-2')
s.add('wait 8000').log('049-2 down')

# SCP-066 rolls at the player: at the end of the roll it plays a sound and one of its effects (Beethoven and
# deafness, darkness, doors, a decal), then flees. Spawned with the player at once more than 20 units away (it
# idles there and keeps a MilliSecs timestamp in State2), then the player comes back 3 units in front of it: the
# first roll of an encounter now has its sound and effect too.
s.con('tele 41 0.3 128', 'spawn 066', 'teleport room2elevator').add('wait 500')
s.con('tele 37 0.3 128').log('066 rolls')
s.add('wait 7000').log('066 fled')

# SCP-008-1 at the end of its idle period (spawned in State 4, so Idle is 0) teleports to a waypoint 4-12 units from
# the player in x and in z and hunts again (stdout: "MOVING 008-1 TO <room>"). It walks towards the player.
s.con('spawn 008 4').log('008-1 returns')
s.add('wait 8000').log('008-1 hunting')

# After MTF recontain SCP-173 (its Idle 3, which "disable173" also sets), the leading unit closes the door of 173's
# chamber in room "start" at its next replan (every 6-10 s) once it and the player are more than 4 units from the
# chamber. The player watches the door (the start room's upper floor, facing +x).
s.con('teleport start', 'tele 85.5 1.8 143.2', 'disable173').log('173 recontained')
s.add('wait 10000').log('chamber door')

# SCP-066's rolling sound plays on every roll, not only on its first roll after the game starts or loads. The 066 of
# the "066 rolls" segment stares from (43.67, 127.37) since its flee; the player steps up to 1 unit in front of it.
s.con('tele 42.67 0.3 127.37').log('066 rolls again')
s.add('wait 6000').log('066 fled again')

# An MTF unit that has lost sight of the player counts LastSeen down at 70 a second (the debug HUD's "MTF 2
# LastSeen"): it used bbInt(LastSeen - FPSfactor), 1 a frame at 70-140 FPS (60 a second here, at 60 FPS) and not at
# all above 140 FPS. A new unit spots the player (notarget off), the player hides on the start room's upper floor.
s.con('tele 40 0.3 128', 'spawn mtf', 'tele 37 0.3 128', 'notarget off').log('mtf sees the player').add('wait 2000')
s.con('teleport start', 'tele 85.5 1.8 143.2').log('player hidden')
s.add('wait 8000').con('notarget on').log('mtf searching')

# SCP-1162 takes the gas mask the player wears (the papers are dropped first, so it is the only item carried): its
# effect now ends with it. A new gas mask from the floor is then put on, where it used to be "removed".
s.con('teleport room1162').pick('gas mask')                           # slot 2, after the leaflet and Document 173
s.inventory(('drop', 0)).inventory(('drop', 1)).inventory(('use', 2)).log('gas mask on')   # a drop closes it
s.con('tele 117.5 0.3 124.3').add('wait 1000', 'mouse 1 click', 'wait 1000').log('1162 took the mask').shot('1162')
s.con('tele 120 0.3 128').pick('gas mask').inventory(('use', 0)).log('new gas mask').shot('new_mask')

# SCP-294 dispenses the drink whose name is typed: "me" now gives its own drink (blood, "It's still warm."), where the
# lookup took the first name that merely starts with "me" (molten metal, which kills; godmode is on). seteventstate
# pays the two quarters (EventState 1 skips the SCP-066 the event spawns). The blood drink's dispensing sound
# (SFX\death2.ogg) has never been shipped, so its panel stays open until a right click. Picking up the cup also
# clicks the machine again, which asks for quarters.
s.inventory(('use', 0)).look(right=180)                               # gas mask off (no drinking through it); yaw 90
s.con('teleport room2cafeteria', 'seteventstate 1 2 0', 'tele 105.7 -1.0 41.25').add('wait 1000', 'mouse 1 click',
                                                                                     'wait 500')
s.click(575, 503).click(433, 430).click(681, 466).log('294 dispenses me')   # keypad M, E, dispense
s.add('wait 9000', 'mouse 2 click', 'wait 500')
s.look(down=30).add('wait 900', 'mouse 1 click', 'wait 1000').look(down=-30)   # the cup
s.inventory(('use', 1)).log('cup of me drunk').shot('294')

# A Drawing shows a child's drawing (one of SCP-1048's) when SCP-1048's room has not set one this session, as after
# loading a game from the menu or getting it from SCP-1162. Its template pointed at the SCP-1048 document's scan.
s.pick('drawing').inventory(('use', 2)).add('wait 500').log('drawing opened').shot('drawing')
s.add('mouse 2 click', 'wait 500')

s.save()

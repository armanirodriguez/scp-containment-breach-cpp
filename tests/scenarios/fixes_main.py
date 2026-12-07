# Demonstrations of the bug fixes of the "main" lane: one segment per fix, each recorded with the build before
# its fix, so that "regress.py check fixes_main" shows the fix acting at that segment. Seed path1, no intro.
# Run "python tests/scenarios/fixes_main.py" to write fixes_main.txt and fixes_main.ini.
from make import S

s = S('fixes_main')
s.menu()
s.new_game(name='fixes')
s.con('debughud on', 'godmode on', 'notarget on')


def pick(*cmds):
    # items spawned at the feet, where the player's own collider hides them: step back, look down, one click each
    s.con(*cmds)
    s.add('wait 1500')
    s.hold(31, 800)
    s.look(down=60)
    for _ in cmds:
        s.add('wait 900', 'mouse 1 click', 'wait 300')
    s.look(down=-60)


# main-a-1: put on one type of night vision goggles while wearing another, then take them off: the normal fog
# distance must come back (it stayed at the goggles' 30).
pick('spawnitem nvgoggles', 'spawnitem supernv')
s.inventory(('use', 2)).inventory(('use', 3)).log('A1 second goggles put on over the first')
s.inventory(('use', 3)).add('wait 500').log('A1 goggles taken off').shot('a1_fog')

# main-a-2: SCP-1025's asthma page, then sprint until exhausted and walk on: the player must be slowed while the
# stamina is negative (the smoothing value went negative and sped the player up, with a lurch near -0.67).
pick('spawnitem scp1025')
for k in range(3):                                    # each reading rolls a page: appendicitis, again, asthma
    s.inventory(('use', 4)).add('mouse 2 click', 'wait 300').log(f'A2 SCP-1025 read {k}')
s.con('tele 91.5 0.3 128.0')                          # room2, between two closed doors at x 84 and 92
s.look(right=75).log('A2 sprinting west')             # facing west
s.hold([42, 17], 5300, 0).log('A2 exhausted at the door')
s.hold(31, 3500).log('A2 walked back east').shot('a2_asthma')

# main-a-3: eyedrops while wearing night vision goggles must be refused with "You can't use that item while
# wearing headgear." (they were used, and the message never showed). The very fine goggles need no battery (the
# dead ones of A1 show their own message every frame); with "eyedrops" spawnitem finds fineeyedrops first.
pick('spawnitem finenvgoggles', 'spawnitem eyedrops')  # eyedrops in slot 5, goggles in slot 6
s.inventory(('use', 6)).log('A3 goggles on')
s.inventory(('use', 5)).add('wait 300').log('A3 eyedrops used with the goggles on').shot('a3_eyedrops')
s.add('mouse 2 click', 'wait 300')
s.inventory(('use', 6)).log('A3 goggles off')

# main-a-5: a new cigarette shows one of six lines; two of them throw it away, and those wrote to the deleted item,
# which showed the red "Blitz3D Error!" message instead of the line.
pick('spawnitem cigarette')                           # slot 7
s.add('frames 2')                                     # timed so that the cigarette is thrown away
s.inventory(('use', 7)).add('wait 300').log('A5 cigarette used').shot('a5_cigarette')
s.add('mouse 2 click', 'wait 300')

# main-a-6: SCP-294's "damage" values are fractional (Pain 1.5); they were read as integers (Pain gave 1).
s.con('teleport room2cafeteria').add('wait 1000')     # (112, 40), angle 180
s.con('tele 105.8 0.3 41.25')                         # in front of SCP-294
s.add('wait 1000')


def drink294(name, slot, tag='A6'):
    # two quarters paid by the console, the keypad (294panel.jpg centred: key column c, row r at 361 + 35.5c,
    # 393 + 36.5r), the cup taken from the tray and drunk from the inventory
    keys = {ch: (c, r) for r, row in enumerate(('1234567890', 'QWERTYUIOP', 'ASDFGHJKL', 'ZXCVBNM-')) for c, ch in
            enumerate(row)}
    s.con('seteventstate keep 2 keep')
    s.add('mouse 1 click', 'wait 500')
    for ch in name.upper() + '>':
        c, r = keys.get(ch, (9, 2))                   # '>' is DISPENSE, row 2 column 9
        s.click(round(361.75 + 35.5 * c), round(393.25 + 36.5 * r))
    s.log(tag + ' dispensing ' + name).add('wait 9500')   # the longest dispense sound lasts 8.7 s
    s.add('mouse 1 click', 'wait 900')                # the cup, on the tray
    s.inventory(('use', slot)).add('wait 300').log(tag + ' drank ' + name).shot(tag.lower() + '_' + name)


drink294('pain', 7)                                   # the empty cup takes its slot

# main-a-7: misspelled keys in Data/SCP-294.ini: Chim's "injuries = -4" (read as "damage") must heal; Pain's
# "dispensersound" (read as "dispensesound") must play dispense3.ogg in the segment above.
drink294('chim', 8, 'A7')

# main-a-8: a closing door pushes a player standing in its doorway out along its normal; for doors inside rooms
# turned 90 or 270 degrees it used the wrong axis. room2testroom2 (96, 128) is turned 90: its inner door (local
# angle 0) is at (94.5, 126.0) and spans z, with a button at (94.6, 126.6).
s.con('tele 95.04 0.3 126.6').add('wait 1200')       # facing west, at the button
s.add('mouse 1 click', 'wait 2000').log('A8 door opened').shot('a8_open')
s.add('mouse 1 click', 'frames 2')
s.con('tele 94.55 0.3 126.3')                         # in the doorway, 0.05 from its plane, while it closes
s.add('wait 2000').log('A8 door closed').shot('a8_closed')

# main-a-13: taking one card out of a wallet that still holds another, onto the floor, must leave the wallet's
# model full (frame 3); a dead "if (!isEmpty)" right after "isEmpty = 1" set it to the empty frame 0.
s.inventory(('drop', 7)).inventory(('drop', 8))     # the two empty cups
pick('spawnitem wallet', 'spawnitem level 1 key card', 'spawnitem level 2 key card')   # slots 9, 8, 7
s.inventory(('onto', 7, 9), ('onto', 8, 9)).add('key 15 tap', 'wait 900').log('A13 both cards in the wallet')
s.inventory(('use', 9))                               # the wallet's own window: its first slot is at (430, 308)
s.add('mousemove 430 308', 'frames 3', 'mouse 1 down', 'frames 3', 'mousemove 640 620', 'frames 3', 'mouse 1 up',
      'wait 900').log('A13 one card taken out onto the floor')
s.inventory(('drop', 9)).look(down=50).add('wait 1000').log('A13 wallet dropped').shot('a13_wallet')
s.look(down=-50).key(63).add('wait 1000')             # the save holds the wallet's animation frame

# main-a-14: the console's camerafog and setblinkeffect took as many characters of the first value as the second
# had ("camerafog 20 5" set near to 2, "setblinkeffect 0.25 5" set the effect to 0).
s.con('camerafog 20 5', 'setblinkeffect 0.25 5').add('wait 1000').log('A14 fog and blink effect set')
s.con('camerafog 0.5 6')

# main-a-15: the console's gamma truncated its value ("gamma 1.5" set 1).
s.con('gamma 1.5').add('wait 500').log('A15 gamma 1.5').shot('a15_gamma')
s.con('gamma 1.0')

# main-a-16: the console's 096state also printed "SCP-096 has not spawned." after the state of a spawned SCP-096.
s.con('spawn 096', '096state').add('wait 300').log('A16 096state')

# main-b-1: pausing within 4 units of SCP-173 must close the menu after about half a second with "STOP HIDING"
# (its timer counted with FPSfactor, which is 0 while paused, so it never fired).
s.con('teleport room2storage').add('wait 500')
s.add('key 61 tap', 'frames 3', 'text teleport173', 'key 28 tap', 'frames 3')
s.add('key 1 tap', 'frames 3', 'key 61 tap')          # paused before the console closes: SCP-173 is pushed away
s.add('wait 1000').log('B1 paused next to SCP-173').shot('b1_stop_hiding')  # within two frames of play
s.click(659, 317)                                     # Resume (with the fix the menu has closed: a click in game)
s.con('disable173').add('wait 300')

# main-b-2: deafened by SCP-066's Beethoven, the pause menu's Audio tab must show and keep the real sound volume
# (its slider read the muted volume, so just opening the tab saved "sound volume = 0" for good).
s.con('spawn 066 2').add('wait 6000').log('B2 SCP-066 rolled')   # this roll is Beethoven: deaf for 45 s
s.pause().click(659, 476, 10).click(632, 247, 10)    # Options, AUDIO
s.add('mousemove 330 400', 'frames 10').log('B2 audio options while deaf').shot('b2_audio')
s.click(675, 531, 10).click(659, 317)                # Back (saves options.ini), Resume
s.mx, s.my = 659, 317                                 # the cursor stays there in play

# SCP-914 (room at (48, 120), turned 180): the intake booth's centre is at (50.78, 117.5), the output's at
# (45.16, 117.5), and from (48, 119.2) facing yaw 180 the camera points at the knob. "seteventstate 830" starts a
# run that ends 10 ticks later (the key would take 12 s); the knob turns 1.5 degrees per pixel moved to the left.
INTAKE, PANEL, OUTPUT = 'tele 50.78 0.3 117.5', 'tele 48 0.3 119.2', 'tele 45.16 0.3 117.5'


def knob(px):
    s.mx += px
    s.add('mouse 1 down', 'frames 2', f'mousemove {s.mx} {s.my}', 'frames 3', 'mouse 1 up', 'wait 500')
    s.look(right=-0.18 * px)                          # the camera turned with it: back to yaw 180


def run914(tag):
    s.con(PANEL).add('wait 1000')
    s.con('seteventstate 830 keep keep').add('wait 1000').log(tag)


def booth(x, tag, settle=300):
    # a look into a booth from just outside its door
    s.con(f'tele {x} 0.3 118.6').add('wait 500').look(down=38).add(f'wait {settle}').shot(tag).look(down=-38)


# main-b-7: a cup refined twice on "very fine" must have its potency doubled twice (state 4); the second pass took
# the potency of the brand-new cup (always 0), so it stayed at 2. The save holds the cup's state.
s.con('teleport 914').add('wait 1000')
s.look(right=-93.48, down=7.74)                       # yaw 180, level
s.con(INTAKE, 'spawnitem cup').add('wait 500')
s.con(PANEL).add('wait 1000')
knob(65)                                              # 1:1 -> very fine
run914('B7 first pass')
s.con(OUTPUT).add('wait 1500').hold(31, 800).look(down=60)
s.add('wait 900', 'mouse 1 click', 'wait 1000').look(down=-60)   # the cup, into slot 7
s.con(INTAKE).add('wait 500')
s.inventory(('drop', 7)).add('wait 500')
run914('B7 second pass')
booth(45.16, 'b7_output')
s.key(63).add('wait 1000').log('B7 saved')

# main-b-8: a refined cup must show its drink's new colour: 1:1 turns a cup of black liquid into one of white
# liquid. The liquid was tinted with CreateItem's default black before the new colour was set.
s.con(OUTPUT).add('wait 1500').hold(31, 800).look(down=60)
s.add('wait 900', 'mouse 1 click', 'wait 1000').look(down=-60)   # the cup of B7, out of the way into slot 7
s.con(INTAKE, 'spawnitem cup').add('wait 500')
s.con(PANEL).add('wait 1000')
knob(-63)                                             # very fine -> 1:1
run914('B8 1:1 pass')
booth(44.7, 'b8_output', 700)                         # the booth's middle (a blink at 300)

# main-b-9: SCP-500-01 refined on Coarse must be destroyed, leaving a stain in the output booth; it stayed in the
# intake booth. The save lists the items.
s.con(INTAKE, 'spawnitem scp-500-01').add('wait 500')
s.con(PANEL).add('wait 1000')
knob(-27)                                             # 1:1 -> coarse
run914('B9 coarse pass')
booth(50.44, 'b9_intake')
s.key(63).add('wait 1000').log('B9 saved')

# main-b-12: SCP-427's "Your muscles are swelling..." must show when its timer passes 6 minutes. The test ran a
# frame late and subtracted that frame's FPSfactor, so it failed when that frame was shorter than the one before.
PHASE = 0
pick('spawnitem scp-427')                             # slot 8
s.inventory(('use', 8)).add('wait 500')               # the locket opened
s.add('key 61 tap', 'frames 3', 'text 427state 359.9993', 'key 28 tap', f'frames {3 + PHASE}', 'key 61 tap')
s.add('wait 1000').log('B12 SCP-427 past 6 minutes').shot('b12_427')
s.con('427state 0').inventory(('use', 8)).add('wait 500')   # back to the start, the locket closed

# main-a-3 follow-up: the super night vision goggles (WearingNightVision 2) must refuse eyedrops like the other
# goggles; the Blitz And of the test gave 1 & 2 = 0 (as for the hazmat suit 2, gas mask 2 and super SCP-1499). The
# super goggles of A1 (slot 2) are dead: a battery first. The fineeyedrops refused in A3 are still in slot 5.
s.con(PANEL).add('wait 1000')
pick('spawnitem 9v battery')                          # slot 9
s.inventory(('onto', 9, 2)).add('key 15 tap', 'wait 900').log('A3b battery put into the super goggles')
s.inventory(('use', 2)).log('A3b super goggles on')
s.inventory(('use', 5)).add('wait 300').log('A3b eyedrops used with the super goggles on').shot('a3b_eyedrops')
s.add('mouse 2 click', 'wait 300')
s.inventory(('use', 2)).log('A3b super goggles off')

# (segments of later fixes go here: the ending below ends the game)

# main-a-10: the end screen's "SCPs encountered" must count SCP-1048, 1123, 1162 and 1499 too.
s.con('giveachievement 25', 'giveachievement 26', 'giveachievement 34', 'giveachievement 35', 'ending a1')
s.add('wait 17000').log('A10 end screen').shot('a10_end')

# Music streams cut outside UpdateMusic's fades. The end of the credits stopped the stream but kept its handle, so
# the main menu's fade wrote "Failed to set stream Sound volume: Unknown Stream" every frame and "Failed to stop
# stream Sound: Unknown Stream" at its end (the console of the next game shows them). The ending stopped the stream
# without checking that there was one and did not mark its own as started: after silence (SCP-895's chamber, track
# 66) it wrote "Unknown Stream" and UpdateMusic started the ending music a second time over it. With custom music
# on (playmusic) the ending music played over the custom track. The MAIN MENU button, the end of the credits and the
# menu music after the breath (16.4 s) must sound as before.
def ending_to_new_game(name, esc=True):
    s.click(675, 452).add('wait 2000').log('MS credits before ' + name)   # MAIN MENU on the end screen
    s.key(57).log('MS main menu before ' + name).add('wait 22000')       # any key ends the credits; the breath,
    s.log('MS menu music before ' + name).new_game(name=name)           # then the menu music
    if esc:
        s.pause().pause()   # resetSession left AchievementsMenu at -1, which showed the pause menu, not THE END, until Esc


ending_to_new_game('fixes2')
s.con('teleport 895').add('wait 4000').log('MS silence in 895')
s.con('ending a1').add('wait 17000').log('MS ending after silence')
s.add('key 61 tap', 'frames 20').log('MS console').shot('ms_console').key(61)
ending_to_new_game('fixes3')
s.con('playmusic ../049chase.ogg').add('wait 3000').log('MS custom music')
s.con('ending a1').add('wait 12000').log('MS ending with custom music')

# The end screen after a return to the main menu: resetSession sets AchievementsMenu to -1, and the end screen showed its
# statistics and its ACHIEVEMENTS and MAIN MENU buttons only for 0, while the pause menu treats -1 as closed: unless
# Esc had been pressed in that game, the end screen drew the pause menu under THE END. A fourth game without Esc.
s.add('wait 5000').log('AM end screen of fixes3')
ending_to_new_game('fixes4', esc=False)
s.con('ending a1').add('wait 17000').log('AM end screen without Esc').shot('am_end')

s.save()

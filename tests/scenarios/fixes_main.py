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

s.save()

# Demonstrations of the bug fixes of the "main" lane: one segment per fix, each recorded with the build before
# its fix, so that "regress.py check fixes_main" shows the fix acting at that segment. Seed path1, no intro.
# Run "python tests/scenarios/fixes_main.py" to write fixes_main.txt and fixes_main.ini.
from make import S

s = S('fixes_main')
s.menu()
s.new_game(name='fixes')
s.con('debughud on', 'godmode on', 'notarget on')


def pick(*items):
    # spawned at the feet, where the player's own collider hides them: step back, look down, one click per item
    s.con(*['spawnitem ' + i for i in items])
    s.add('wait 1500')
    s.hold(31, 800)
    s.look(down=60)
    for _ in items:
        s.add('wait 900', 'mouse 1 click', 'wait 300')
    s.look(down=-60)


# main-a-1: put on one type of night vision goggles while wearing another, then take them off: the normal fog
# distance must come back (it stayed at the goggles' 30).
pick('nvgoggles', 'supernv')
s.inventory(('use', 2)).inventory(('use', 3)).log('A1 second goggles put on over the first')
s.inventory(('use', 3)).add('wait 500').log('A1 goggles taken off').shot('a1_fog')

s.save()

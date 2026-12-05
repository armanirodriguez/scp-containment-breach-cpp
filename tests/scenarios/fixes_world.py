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

s.save()

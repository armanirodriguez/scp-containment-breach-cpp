# Demonstrations of the NPC bug fixes (CHANGELOG.md, Unreleased / Fixed): one segment per fix, from a new game on
# seed path1. Run "python tests/scenarios/fixes_npcs.py", then record or check "fixes_npcs" with tools/regress.py.
from make import S

s = S('fixes_npcs')
s.menu()
s.new_game(name='fixnpc')
s.con('debughud on', 'godmode on', 'notarget on').add('wait 6000')   # "Press F5 to save." fades out

# SCP-966's echo drains stamina: one of its exhaustion messages now shows. 1.5 units away in room2's corridor, so the
# "breathing right next to you" message (within 1 unit) does not take the message slot first.
s.con('tele 89.5 0.3 128', 'spawn 966 1', 'tele 88 0.3 128').add('wait 1500').log('966 echo').shot('966_echo')
s.add('wait 1500')

# SCP-106 at the end of a long chase (State -3600, past its Rand(-3500, -3000) give-up point) 3 units in front of the
# player, in view: it no longer vanishes while it is in view or within 5 units.
s.look(right=-105)                                                    # yaw 165 -> -90, facing +x along the corridor
s.con('tele 91.5 0.3 128', 'spawn 106 -3600', 'tele 88.5 0.3 128').add('wait 1500').log('106 in view').shot('106')
s.add('wait 1500').con('disable106')

s.save()

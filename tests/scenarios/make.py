# Writes the regression scenarios of tools/regress.py: <name>.txt (a BB_AUTOMATION script) and <name>.ini (the
# options.ini it runs with). Edit the scenarios here, run "python tests/scenarios/make.py", then re-record the
# goldens (README: Regression checks).
#
# The scripts run with BB_DETERMINISTIC=1: "wait" counts virtual milliseconds, 60 frames to the second, so the
# game behaves the same on every run however fast the machine renders. Coordinates are for 1280x720 (menus scale
# with the height and are left-anchored); the facts behind them are in the comments.
import os

HERE = os.path.dirname(os.path.abspath(__file__))
FRAME_MS = 1000 / 60

BASE_INI = {
    'options': {
        'width': '1280', 'height': '720', 'fullscreen': 'false', 'borderless windowed': 'false',
        'gfx driver': '2', 'audio driver': '0', 'brightness': '50', 'screengamma': '1.0',
        'show FPS': '1', 'framelimit': '0', 'vsync': '0',              # unthrottled; FPS is 60 on the virtual clock
        'mouse sensitivity': '0.0', 'invert mouse y': '0', 'mouse smoothing': '0.0',   # 0.18 degrees per pixel
        'camera fog near': '0.5', 'camera fog far': '6.0', 'fog r': '0', 'fog g': '0', 'fog b': '0',
        'map size': '18', 'achievement popup enabled': '1', 'bump mapping enabled': '1', 'anisotropy': '0',
        'antialias': '1', 'HUD enabled': '1', 'intro enabled': '0', 'room lights enabled': '1',
        'texture details': '3', '16bit': 'false',
        'antialiased text': '0',                                       # Text calls, so the trace sees the HUD
        'particle amount': '2', 'enable vram': '0', 'check for updates': 'true', 'play startup video': 'true',
    },
    'audio': {'music volume': '0.5', 'sound volume': '1.0', 'enable user tracks': '1', 'user track setting': '1',
              'sfx release': '1'},
    'binds': {'Right key': '32', 'Left key': '30', 'Up key': '17', 'Down key': '31', 'Blink key': '57',
              'Sprint key': '42', 'Inventory key': '15', 'Crouch key': '29', 'Save key': '63', 'Console key': '61'},
    'launcher': {'launcher width': '640', 'launcher height': '480', 'launcher enabled': 'false'},
    'console': {'enabled': '1', 'auto opening': '0'},
    'map creator': {'resolution select': '1', 'width': '1024', 'height': '768'},
}


class S:
    """A script under construction. mx, my: where the virtual cursor is (the game recentres it in play)."""

    def __init__(self, name, **ini):
        self.name, self.l, self.mx, self.my, self.shots = name, [], 640, 360, 0
        self.ini = {k: dict(v) for k, v in BASE_INI.items()}
        for key, value in ini.items():
            section, option = key.split('.', 1)
            self.ini[section][option] = value

    def add(self, *lines):
        self.l += lines
        return self

    def log(self, tag):
        return self.add(f'log {tag}')

    def click(self, x, y, frames=5, button=1):
        return self.add(f'mousemove {x} {y}', 'frames 3', f'mouse {button} click', f'frames {frames}')

    def shot(self, tag):
        self.shots += 1
        return self.add(f'shot {self.name}_{self.shots:02d}_{tag}.png')

    def key(self, code, settle=5):
        return self.add(f'key {code} tap', f'frames {settle}')

    def menu(self):
        # program start (launcher off) -> main menu. The start-up loading screen waits for a key at 100 %.
        return self.add('wait 1000', 'key 57 tap', 'wait 1500')

    def typebox(self, x, y, text):
        # an input box of the new game form: click it, erase what is there, type
        self.click(x, y, 3)
        self.add(*['key 14 tap', 'frames 2'] * 16)
        return self.add(f'text {text}', 'frames 3')

    def new_game(self, seed='path1', name=None, extra=()):
        # main menu -> in game. extra: clicks on the form before START.
        self.click(252, 225)                      # NEW GAME
        if name:
            self.typebox(287, 285, name)
        if seed:
            self.typebox(287, 313, seed)
        for x, y in extra:
            self.click(x, y)
        self.click(463, 534, 2)                   # START; loading takes about 70 frames
        return self.loaded('IN_GAME ' + (name or ''))

    def loaded(self, tag):
        # the loading screen at 100 % waits for a key
        self.add('wait 2500', 'key 57 tap', 'wait 2000')
        self.mx, self.my = 640, 360
        return self.log(tag)

    def con(self, *cmds):
        # console open, commands, closed. The game is paused while it is open.
        self.add('key 61 tap', 'frames 3')
        for c in cmds:
            self.add(f'text {c}', 'key 28 tap', 'frames 3')
        return self.add('key 61 tap', 'frames 5')

    def look(self, right=0.0, down=0.0):
        # turn right / pitch down by degrees (0.18 degrees a pixel with mouse smoothing 0)
        px, py = round(right / 0.18), round(down / 0.18)
        while px or py:
            sx, sy = max(-500, min(500, px)), max(-self.my, min(719 - self.my, py))
            sx = max(-self.mx, min(1279 - self.mx, sx))
            px, py = px - sx, py - sy
            self.mx, self.my = self.mx + sx, self.my + sy
            self.add(f'mousemove {self.mx} {self.my}', 'wait 250')
            if not (250 <= self.mx <= 1030 and 150 <= self.my <= 570):
                self.mx, self.my = 640, 360      # the game recentres the cursor (no turn)
        return self

    def hold(self, keys, ms, settle=500):
        ks = keys if isinstance(keys, (list, tuple)) else [keys]
        self.add(*[f'key {k} down' for k in ks], f'wait {ms}', *[f'key {k} up' for k in reversed(ks)])
        return self.add(f'wait {settle}') if settle else self

    def pick(self, item):
        # spawnitem drops it at the feet, where the player's own collider hides it: step back, look down, click
        self.con('spawnitem ' + item)
        self.add('wait 1500')
        self.hold(31, 800)
        self.look(down=60)
        self.add('wait 900', 'mouse 1 click', 'wait 1000')
        return self.look(down=-60)

    def inventory(self, *actions):
        # Tab, then (kind, slot...) actions; slots 0-4 are the top row, 5-9 the bottom row
        def at(slot):
            return (430 + 105 * (slot % 5), 325 if slot < 5 else 465)
        self.add('wait 900', 'key 15 tap', 'frames 5')
        for kind, *slots in actions:
            x, y = at(slots[0])
            if kind == 'hover':
                self.add(f'mousemove {x} {y}', 'frames 10')
            elif kind == 'use':                   # double click
                self.add(f'mousemove {x} {y}', 'frames 3', 'mouse 1 click', 'frames 4', 'mouse 1 click', 'wait 900')
            elif kind in ('drop', 'onto'):        # drag out of the window / onto another slot
                tx, ty = (640, 620) if kind == 'drop' else at(slots[1])
                self.add(f'mousemove {x} {y}', 'frames 3', 'mouse 1 down', 'frames 3', f'mousemove {tx} {ty}',
                         'frames 3', 'mouse 1 up', 'wait 900')
        self.mx, self.my = 640, 360
        return self

    def pause(self):
        return self.add('key 1 tap', 'wait 500')

    def save(self):
        lines = self.l + ['quit']
        with open(os.path.join(HERE, self.name + '.txt'), 'w', newline='\n') as f:
            f.write(f'# {self.name}: written by make.py\n' + '\n'.join(lines) + '\n')
        with open(os.path.join(HERE, self.name + '.ini'), 'w', newline='\n') as f:
            for section, values in self.ini.items():
                f.write(f'[{section}]\n' + ''.join(f'{k} = {v}\n' for k, v in values.items()) + '\n')
        frames = sum(int(l.split()[1]) for l in lines if l.startswith('frames '))
        ms = sum(int(l.split()[1]) for l in lines if l.startswith('wait '))
        print(f'{self.name}: {len(lines)} lines, about {(ms + frames * FRAME_MS) / 1000:.0f} s of game time')


# ---------------------------------------------------------------- menus
def menus():
    # launcher -> main menu -> every page of the main menu -> quit
    s = S('menus', **{'launcher.launcher enabled': 'true'})
    s.add('wait 1000').log('launcher').shot('launcher')
    s.click(80, 235).click(80, 275)                   # resolution cells 800x600, then 1280x720 again
    s.click(465, 318).click(465, 318)                 # "Use launcher" off and on
    s.click(570, 390, 2)                              # LAUNCH
    s.add('wait 1500', 'key 57 tap', 'wait 1500').log('main menu').shot('menu')
    # new game form: difficulties, the custom one's options, a custom map
    s.click(252, 225).log('new game')
    for y in (419, 440, 461):                         # Euclid, Keter, Custom
        s.click(133, y, 10)
    s.click(316, 348)                                 # intro tick
    s.shot('newgame_custom')
    s.click(168, 534, 10).log('load map list').shot('maps')   # "Load map"
    s.add('mousemove 442 302', 'frames 30')           # tooltip of the first map
    s.click(442, 302, 10).log('map selected')         # Load: back to the form with the map selected
    s.click(133, 398)                                 # Safe
    s.click(463, 225, 10)                             # BACK
    # load list (empty)
    s.click(252, 295, 10).log('load list').shot('loadlist')
    s.click(463, 225, 10)
    # options: each tab, with the mouse over each option for its tooltip
    s.click(252, 366, 10).log('options graphics')
    for x, tab in ((166, 'graphics'), (264, 'audio'), (363, 'controls'), (461, 'advanced')):
        s.click(x, 285, 10).log('options ' + tab)
        for y in range(330, 600, 21):
            s.add(f'mousemove 330 {y}', 'frames 6')
        s.shot('options_' + tab)
    s.click(463, 225, 10)                             # BACK saves the options
    s.log('quit').click(252, 436)                     # QUIT ends the program
    s.add('wait 3000', 'log STILL_RUNNING')
    s.save()


# ---------------------------------------------------------------- intro
def intro():
    # the whole intro sequence (seed path1) to room "start", then a save; see the walkthrough in the timeline below
    s = S('intro', **{'options.intro enabled': '1'})
    s.gt = 0.0                                        # game time in ms since the tracker was reset

    def add(*lines):
        for l in lines:
            p = l.split()
            if p[0] == 'wait':
                s.gt += float(p[1])
            elif p[0] == 'frames':
                s.gt += FRAME_MS * float(p[1])
        S.add(s, *lines)
        return s

    def until(ms):
        d = int(ms - s.gt)
        assert d >= 0, f'timeline overrun by {-d} ms at {ms}'
        return add(f'wait {d}') if d else s

    def walk_until(ms, key=17):
        add(f'key {key} down')
        until(ms)
        return add(f'key {key} up')

    def hold(keys, ms, settle):
        ks = keys if isinstance(keys, (list, tuple)) else [keys]
        add(*[f'key {k} down' for k in ks], f'wait {ms}', *[f'key {k} up' for k in reversed(ks)])
        return add(f'wait {settle}') if settle else s

    def con(*cmds):
        g = s.gt
        S.con(s, *cmds)
        s.gt = g
        return s

    s.add = add
    s.menu()
    s.new_game(name='intro')
    # wake-up camera, then the cell: the paper on the desk, the leaflet, the door
    add('wait 9000')
    con('debughud on')
    add('wait 300')
    s.log('A0 woke up').shot('cell')
    s.look(right=56, down=20)
    add('wait 900', 'mouse 1 click', 'wait 600')
    s.log('A1 picked the paper')
    add('key 15 tap', 'frames 5', 'mousemove 430 325', 'frames 3', 'mouse 1 click', 'frames 4', 'mouse 1 click',
        'wait 1500')
    s.mx, s.my = 640, 360
    add('wait 7000', 'mouse 2 click', 'frames 5')
    s.log('A2 read the leaflet')
    s.look(right=-116, down=-20)                       # face north, the cell door
    add('wait 16500')
    s.log('A3 the door is open').shot('door_open')
    # escort: event state3 becomes 710 when 1.5 away from the cell centre, 800 (escort starts) 5.1 s later
    s.gt = 0
    hold(17, 2100, 0)
    s.log('B0 outside the cell')
    s.look(right=-90)                                 # west
    until(8500)
    walk_until(24650)
    s.log('B2 west leg end').shot('west_end')
    s.look(right=-90)                                 # south
    walk_until(32100)
    s.log('B4 south leg end')
    s.look(right=-90)                                 # east
    walk_until(56300)
    s.log('B6 east leg end')
    s.look(right=-90)
    add('wait 500')
    s.log('B7 facing the guard').shot('guard')
    # the guard hands over the document
    add('wait 14500')
    s.log('C0 before taking the document')
    add('mouse 1 click', 'wait 800')
    s.log('C1 took the document').shot('document')
    add('mouse 2 click', 'frames 5')
    s.look(right=90)
    hold(17, 1400, 200)
    s.look(right=-90)
    hold(17, 2300, 200)
    s.log('C2 before door 2')
    s.look(right=90)
    hold(17, 5000, 200)
    s.log('C3 in the chamber hall')
    # the chamber: the Class Ds go in, the lights go out, 173
    s.gt = 0
    s.look(right=-90)
    hold(17, 2550, 200)
    s.log('D0 beside the Class Ds')
    until(14000)
    s.log('D2 going in')
    hold(17, 1320, 200)
    s.look(right=90)
    # past x 9.594 (room x + 408 * RoomScale) or the guards open fire at event state 1000 instead of starting the test
    hold(17, 2900, 200)
    s.log('D3 inside the containment chamber').shot('chamber')
    s.gt = 0
    # Standing within 0.65 of the second Class D is fatal at EventState 14130: step back into the doorway.
    until(9500)
    hold(31, 680, 200)
    s.log('E2b stepped back into the doorway')
    until(22700)
    s.log('E6 lights out').shot('lights_out')
    until(23800)
    hold(31, 2200, 0)                                 # more than 2.6 away from 173 by EventState 20100
    s.log('E8 backed away from 173')
    until(28000)
    add('wait 10000')
    s.log('G0 in the facility').shot('facility')
    add('key 63 tap', 'wait 1000')
    s.log('G1 saved')
    s.save()


# ---------------------------------------------------------------- play
LCZ = ['room2sl', 'room3storage', '914', 'room4info', 'room205', 'room012', 'room1123', 'room1162', 'room2closets',
       'room2storage', 'room2scps', 'room2scps2', 'room2elevator', 'room2doors', 'roompj', 'room1archive',
       'room2gw_b', 'checkpoint1']
HCZ = ['tunnel2', 'room106', 'room2nuke', 'coffin', 'room3pit', 'room2servers', 'room079', '008', 'room049',
       'room035', 'room513', 'room966', 'room2shaft', 'testroom', 'room2tesla_hcz', 'room2pipes', 'room2pit',
       'room2cpit', 'checkpoint2']
EZ = ['room2cafeteria', 'room2ccont', 'medibay', 'room860', 'room2offices', 'room2poffices2', 'room2servers2',
      'room1lifts', 'room2tesla', 'gateaentrance']


def play():
    # seed path1, no intro: moving, doors, items, inventory, saving, rooms and their events, NPCs, death, loading
    s = S('play')
    s.menu()
    s.new_game(name='play')
    s.con('debughud on')
    s.add('wait 300').log('B0 start (86, 1.8, 140), yaw 165').shot('start')
    s.hold(17, 2000).log('B1 walked 2 s')
    s.look(right=90).log('B2 turned right 90')
    s.hold([42, 17], 1000).log('B3 sprinted 1 s')
    s.key(29).add('wait 500').log('B4 crouched').key(29).add('wait 500')
    s.hold(57, 300, 300).log('B5 blinked')
    s.add('key 61 tap', 'frames 3')
    for c in ('help', 'help 2', 'help 3', 'help tele', 'status', 'nonsense', 'godmode on', 'notarget on'):
        s.add(f'text {c}', 'key 28 tap', 'frames 10')
    s.log('C0 console').shot('console').add('key 61 tap', 'frames 5')
    # the button door between room2 and room2testroom2 at (92, 128): button spot, click, through
    s.con('tele 91.54 0.3 127.59').add('wait 1200').log('D0 at the button door')
    s.add('mouse 1 click', 'wait 1500').log('D1 door clicked').shot('door_open')
    s.look(right=165).log('D2 facing +x')
    s.hold(30, 560).hold(17, 2500).log('D3 walked through')
    # items: four picked up into slots 2-5 (0 and 1 hold the leaflet and the SCP-173 document)
    for item in ('gas mask', 'radio transceiver', '9v battery', 'level 1 key card'):
        s.pick(item).log('I picked ' + item)
    s.inventory(('hover', 2), ('hover', 3), ('hover', 4), ('hover', 5)).log('I0 inventory').shot('inventory')
    s.add('key 15 tap', 'wait 900')
    s.inventory(('use', 2)).log('I1 gas mask on').shot('gasmask')
    s.inventory(('use', 2)).log('I2 gas mask off')
    s.inventory(('onto', 4, 3)).log('I3 battery into the radio')
    s.add('key 15 tap', 'wait 900')
    s.inventory(('use', 3)).log('I4 radio in hand').add('wait 2000').shot('radio')
    s.add('mouse 2 click', 'wait 900')
    s.inventory(('drop', 3)).log('I5 radio dropped')
    s.add('wait 1500')
    # the level 1 key card door: refused without the card, opened with it, walked through
    s.con('tele 92.9 0.4 127.6').add('wait 1200', 'mouse 1 click', 'wait 900').log('K0 clicked without the card')
    s.inventory(('use', 5)).log('K1 card used').add('wait 1500').shot('card_door')   # slots 3 and 4 are empty now
    s.con('tele 93.5 0.4 127.7').add('wait 600')
    s.look(right=90).hold(17, 1500).log('K2 through the card door')
    s.key(63).add('wait 1000').log('S0 saved')
    # rooms: every event starts when the player is in its room; godmode and notarget keep the tour alive
    for zone in (LCZ, HCZ, EZ):
        for i, room in enumerate(zone):
            s.con('teleport ' + room).add('wait 2500').log('R ' + room)
            if i % 4 == 0:
                s.shot('room_' + room)
            s.look(right=90).add('wait 500')
    # NPCs: spawned, watched with notarget off (godmode still on)
    s.con('teleport room2storage', 'notarget off').add('wait 1000')
    for npc in ('173', '106', '096', '049', 'guard', 'mtf', 'class-d', '966', '008', '1499-1', '372',
                '513-1', 'apache', 'tentacle', '049-2', '066', 'clerk'):
        s.con('spawn ' + npc).add('wait 2500').log('N ' + npc)
    s.shot('npcs').add('wait 5000')
    s.con('notarget on', 'disable173', 'disable106').add('wait 1000').log('N done')
    # SCP-914's room, with the knob turned and the key wound
    s.con('teleport 914').add('wait 2000').log('M 914').shot('914')
    # death at the tesla gate, then Load Game from the death menu
    s.con('godmode off', 'notarget off', 'teleport room2tesla_lcz').add('wait 9000').log('X0 death menu')
    s.shot('death')
    s.click(659, 340, 2)
    s.loaded('X1 reloaded the save')
    s.con('debughud on').add('wait 2000').log('X2 after loading').shot('reloaded')
    s.save()


# ---------------------------------------------------------------- mapgen
SEEDS = ['path1', 'a', 'seed2', 'NIL', 'd9341', '173', 'containment', 'xyzzy', 'jorge', 'zzzzzzzzzzzzzzz']


def mapgen():
    # a new game for each seed, saved at once: the saves hold the generated facility (rooms, doors, items, NPCs,
    # events). Map size 18. Each game is left through the pause menu's Quit.
    s = S('mapgen')
    s.menu()
    for seed in SEEDS:
        s.new_game(seed=seed, name='map_' + seed[:11])
        s.con('debughud on').add('wait 300')
        s.key(63).add('wait 1000').log('saved ' + seed)
        s.pause().click(659, 529).add('wait 900')     # Quit
        s.click(659, 356).add('wait 2000')            # Quit (without saving again)
    s.click(252, 436).add('wait 3000', 'log STILL_RUNNING')
    s.save()


# ---------------------------------------------------------------- seeds
def seeds():
    # ten new games on each of the three difficulties, every one with its own seed and left at once through the
    # pause menu: the world dumps (worlddump.txt) hold what each seed generated. Nothing is saved.
    s = S('seeds')
    s.menu()
    # per difficulty: its tick on the form; Quit in the pause menu, which has no Load Game row with permadeath;
    # Quit in "QUIT?", which is below Save & Quit where the difficulty lets the game be saved here
    for name, tick, quit, confirm in (('safe', 398, 529, 356), ('euclid', 419, 529, 299), ('keter', 440, 476, 356)):
        for n in range(10):
            s.new_game(seed=f'{name}{n}', extra=[(133, tick)])
            s.pause().click(659, quit).add('wait 900')
            s.click(659, confirm).add('wait 2000').log(f'left {name}{n}')
    s.click(252, 436).add('wait 3000', 'log STILL_RUNNING')
    s.save()


# ---------------------------------------------------------------- extras
def extras():
    # pause menu pages, achievements, console commands, a custom map, saving and loading through the menus
    s = S('extras')
    s.menu()
    # a custom map from Map Creator\Maps (Example.cbmap2 is the first in the list)
    s.click(252, 225).click(168, 534, 10).click(442, 302, 10)
    s.typebox(287, 285, 'custom')
    s.click(463, 534, 2)
    s.loaded('IN_GAME custom map')
    s.con('debughud on', 'godmode on', 'notarget on')
    s.add('wait 1000').log('E0 custom map').shot('custom_map')
    s.hold(17, 3000).look(right=180).hold(17, 3000).log('E1 walked')
    # the pause menu: achievements (both pages), options tabs, back, resume
    s.pause().log('P0 pause').shot('pause')
    s.click(659, 423, 10).log('P1 achievements')
    for x, y in ((569, 267), (711, 351)):             # tooltips of two badges
        s.add(f'mousemove {x} {y}', 'frames 20')
    s.shot('achievements')
    s.click(779, 499, 10).log('P2 achievements page 2')   # ">"
    s.click(675, 499, 10)                             # Back
    s.click(659, 476, 10).log('P3 options')
    for x, tab in ((554, 'graphics'), (632, 'audio'), (709, 'controls'), (786, 'advanced')):
        s.click(x, 247, 10).log('P3 options ' + tab)
    s.click(675, 531, 10)                             # Back
    s.click(659, 317, 10).log('P4 resumed')
    # console commands with visible effects
    s.con('help 1', 'heal', 'injure 2', 'infect 10', 'setblinkeffect 0.5 30', 'camerafog 1 8', 'gamma 1.5',
          'wireframe on', 'spawnparticles 0', 'giveachievement 5', 'stopsound')
    s.add('wait 1500').log('C0 console effects').shot('effects')
    s.con('wireframe off', 'gamma 1.0', 'camerafog 0.5 6', 'injure 0', 'infect 0', 'revive')
    s.add('wait 1000').log('C1 back to normal')
    # save, quit to the menu, load it from the list
    s.key(63).add('wait 1000').log('S0 saved')
    s.pause().click(659, 529).add('wait 900').click(659, 299).add('wait 2000').log('S1 saved and quit')
    s.click(252, 295, 10).log('S2 load list').shot('loadlist')
    s.click(359, 303, 2)
    s.loaded('S3 loaded')
    s.con('debughud on').add('wait 1000').log('S4 after loading')
    s.save()


# ---------------------------------------------------------------- console
HELP_PAGES = ['', '1', '2', '3', 'asd', 'camerafog', 'gamma', 'noclip', 'fly', 'godmode', 'god', 'wireframe',
              'spawnitem', 'spawn', 'revive', 'undead', 'resurrect', 'teleport', 'stopsound', 'stfu', 'camerapick',
              'status', 'weed', 'scp-420-j', '420', 'playmusic', 'nonsense']


def console():
    # every command, alias and help page of UpdateConsole (ui/console.cpp), on seed path1. Toggles are run back
    # to where they were; kill, suicide and ending are revived in the same console session (the game is paused
    # while it is open), and the last kill lets the player die. The mods command (M36) comes after that.
    s = S('console')
    s.menu()
    s.new_game(name='console')
    s.con(*[('help ' + p).strip() for p in HELP_PAGES])
    s.log('H help pages').shot('help')
    s.con('godmode on', 'notarget on', 'debughud on', 'status', 'camerapick', '173state', '106state', '096state',
          'reset096', 'showfps', 'showfps', 'hidedistance 20', 'hidedistance 15', 'noclipspeed 3', 'noclipspeed 2',
          'jorge', 'spawnpumpkin', 'pumpkin', 'nonsense')
    s.add('wait 500').log('C0 information')
    s.con('injure 2', 'infect 10', 'heal', 'infect 0', 'setblinkeffect 0.5 30', 'setblinkeffect 1 0', '427state 10',
          '427state 0', 'infinitestamina', 'infstam', 'sanic', 'sanic', 'wireframe', 'wireframe on', 'gamma 1.5',
          'camerafog 1 8', 'halloween')
    s.add('wait 1500').log('C1 effects').shot('effects')
    s.con('wireframe off', 'gamma 1.0', 'camerafog 0.5 6', 'halloween')
    s.con('god off', 'god', 'godmode off', 'godmode', 'noclip', 'fly', 'noclip on', 'noclip off', 'fly off',
          'notarget off', 'notarget', 'debughud off', 'debughud')
    s.add('wait 500').log('C2 toggles')
    s.con('asd').add('wait 1000').log('C3 asd')
    s.con('wireframe off', 'noclip off', 'camerafog 0.5 6', 'asd2', '173speed 35', '106speed 1', 'enable173',
          'enable106', 'teleport173', 'teleport106', 'disable173', 'disable106')
    s.add('wait 1000').log('C4 173 and 106')
    s.con('spawnitem gas mask', 'spawnitem gasmask', 'spawnitem nonsense', 'spawnradio', 'spawnnvg', 'spawnnav',
          'scp-420-j', '420', 'weed')
    s.add('wait 1500').log('C5 items').shot('items')
    s.con('stopsound', 'stfu', 'playmusic nothing.ogg', 'playmusic', 'spawnparticles 0', 'spawnparticles 1',
          'spawnparticles 7', 'spawnparticles', 'giveachievement 5', 'giveachievement 99', 'giveachievement')
    s.add('wait 1500').log('C6 sounds, particles, achievements')
    s.con('toggle_warhead_lever', 'toggle_warhead_lever', 'unlockexits a', 'unlockexits b', 'unlockexits')
    s.con('teleport 914').add('wait 1500')
    s.con('seteventstate', 'seteventstate keep keep keep', 'teleport scp-914', 'teleport 895', 'teleport scp-895',
          'teleport office', 'teleport offices', 'teleport nowhere', 'tele 91.54 0.3 127.59')
    s.add('wait 1500').log('C7 world').shot('world')
    s.con('spawn mtf').add('wait 2000')
    s.con('tp', 'spawn 096', '096state', 'reset096', 'spawn class-d 1', 'spawn nonsense')
    s.add('wait 1500').log('C8 npcs')
    s.con('kill', 'revive', 'suicide', 'undead', 'ending a', 'resurrect', 'godmode on')
    s.add('wait 1000').log('C9 revived')
    s.con('kill').add('wait 6000').log('C10 dead').shot('dead')
    s.log('C11 mods').con('mods').add('wait 500')   # M36
    s.save()


# ---------------------------------------------------------------- items_use
# Rounds of (room to teleport to first or None, items to spawn by tempname or name, slots to use, slots to drop
# afterwards). An item goes into the first free slot when it is picked up, and the order of the picks is not the
# order of the list, so a round uses every slot its items can be in. Consumables leave their slot; picking up a
# vest or hazmat suit selects it at once, and the next Escape drops it again. "ReVision Eyedrops" is the name of
# a template with tempname "eyedrops" ("eyedrops" is the name of another one). The last round holds what changes
# the player at random (the strange bottle's pocket dimension or bleeding, the syringe's triple speed).
ITEM_ROUNDS = [
    (None, ['scp500', 'ReVision Eyedrops', 'supereyedrops', 'syringe'], range(2, 6), ()),
    ('room4info', ['finesyringe', 'pill', 'scp500death', 'hazmatsuit'], range(2, 6), ()),
    ('room2scps2', ['420', 'key1', 'scp513', 'firstaid'], range(2, 6), ()),
    ('room2elevator', ['scp714', 'nav', 'badge', 'key'], range(2, 9), range(2, 6)),
    ('room2doors', ['oldpaper', 'coin', 'vest', 'veryfinesyringe', 'veryfinefirstaid'], [2, 3, 4, 5, 9], ()),
]


def items_use(name='items_use', rounds=ITEM_ROUNDS):
    # M29: the branches of DrawGUI's selected-item chain (ui/hud.cpp) that no other scenario reaches, on seed
    # path1: each item is spawned, picked up and selected from the inventory with a double click. One tempname of
    # each branch, as far as about 90 s allow; the other tempnames are proven by token identity. "1123" is never
    # picked up (PickItem returns first), so neither its branch nor its early return is reached; nor is the early
    # return of "scp1499", which needs a hazmat suit on, and with one on no item can be selected. "420s" is in
    # items_420s: without SCP-714 on it kills even in godmode, and the random items of the last round make another
    # round after them unreliable.
    s = S(name)
    s.menu()
    s.new_game(name='items')
    s.con('debughud on', 'godmode on', 'notarget on')

    def at(slot):
        return 430 + 105 * (slot % 5), 325 if slot < 5 else 465

    def reset():
        # Escape twice: the pause menu closes the inventory whatever its state (and drops a vest or hazmat suit
        # that is being put on); the cursor goes back to the middle while the menu is open, so it turns nothing
        s.add('key 1 tap', 'frames 3', 'mousemove 640 360', 'frames 3', 'key 1 tap', 'frames 3')
        s.mx, s.my = 640, 360

    for room, items, use, drop in rounds:
        if room:
            s.con('teleport ' + room).add('wait 500')
        s.con(*['spawnitem ' + t for t in items])
        # the items fall on the player: step back, crouch (the items must be within 1.2 of the camera), look down,
        # pick up; step forward for those left behind
        s.hold(31, 800)
        s.add('key 29 tap', 'wait 300')
        s.look(down=60)
        for n in range(len(items) + 2):
            if n == len(items):
                s.hold(17, 400, 300)
            s.add('frames 20', 'mouse 1 click', 'frames 4')
        s.look(down=-60).log('picked ' + ', '.join(items))
        # a click within 800 ms of the one before is a double click, which selects the item and closes the
        # inventory; the right click puts a document or a first aid kit away again
        for slot in use:
            x, y = at(slot)
            reset()
            s.add('key 15 tap', 'frames 5', f'mousemove {x} {y}', 'frames 3', 'mouse 1 click', 'frames 12',
                  'mouse 2 click', 'frames 5')
            s.log(f'used slot {slot}')
        # dragging an item out of the inventory drops it, unless the click is a double click
        for slot in drop:
            x, y = at(slot)
            reset()
            s.add('wait 800', 'key 15 tap', 'frames 5', f'mousemove {x} {y}', 'frames 3', 'mouse 1 down', 'frames 3',
                  'mousemove 640 620', 'frames 3', 'mouse 1 up', 'frames 5')
        reset()
        s.add('key 29 tap', 'wait 300')
    s.add('wait 1500').log('done').shot('end')
    s.save()


# ---------------------------------------------------------------- items_420s
def items_420s():
    # M29: the "420s" branch (the joint), as items_use does it: first put on SCP-714, then smoke the joint, which
    # with the ring on only shows a message and removes the joint
    items_use('items_420s', [(None, ['scp714'], [2], ()), (None, ['420s'], [3], ())])


# ---------------------------------------------------------------- items_combine, items_wear
def item_rounds(name, rounds):
    # M30: the scenarios of the inventory hooks, on seed path1 in godmode. The player starts with two documents in
    # slots 0 and 1. Each round: teleport (or stay), spawn the items and pick them up as items_use does, then the
    # actions. An item goes into the first free slot when it is picked up, and the order of the picks depends on how
    # the items fell, so each round has a map from item to slot, read from the names that ('look',) shows in the
    # trace. Actions: ('look',) opens the inventory and hovers over every slot (the trace shows each name),
    # ('onto', a, b) drags a onto b (combining), ('drop', a) drags a out of the inventory, ('use', a) double-clicks
    # a, which closes the inventory, ('wait', ms) waits.
    s = S(name)
    s.menu()
    s.new_game(name='hooks')
    s.con('debughud on', 'godmode on', 'notarget on')

    def at(slot):
        return 430 + 105 * (slot % 5), 325 if slot < 5 else 465

    def reset():
        # as in items_use: Escape twice closes the inventory whatever its state, and the cursor goes back to the
        # middle while the pause menu is open
        s.add('key 1 tap', 'frames 3', 'mousemove 640 360', 'frames 3', 'key 1 tap', 'frames 3')
        s.mx, s.my = 640, 360

    for room, items, slots, actions in rounds:
        if room:
            s.con('teleport ' + room).add('wait 500')
        if items:
            # the items fall on the player: step back, crouch (the items must be within 1.2 of the camera), look
            # down, pick up; step forward for those left behind
            s.con(*['spawnitem ' + t for t in items])
            if len(items) == 1:
                s.add('wait 1500')   # a single item can land on the player: let it fall off first
            s.hold(31, 800)
            s.add('key 29 tap', 'wait 300')
            s.look(down=60)
            for n in range(len(items) + 2):
                if n == len(items):
                    s.hold(17, 400, 300)
                s.add('frames 20', 'mouse 1 click', 'frames 4')
            s.look(down=-60)
            s.add('key 29 tap', 'wait 300')
            if 'vest' in items:
                s.add('wait 3000')   # a vest is selected when it is picked up: it is on after about 3 s
            s.log('picked ' + ', '.join(items))
        is_open = False
        for kind, *args in actions:
            if kind == 'wait':
                s.add(f'wait {args[0]}')
                continue
            if kind == 'look':
                reset()
                s.add('key 15 tap', 'frames 5')
                for slot in range(10):
                    x, y = at(slot)
                    s.add(f'mousemove {x} {y}', 'frames 6')
                s.log('looked')
                is_open = True
                continue
            if not is_open:
                reset()
                s.add('key 15 tap', 'frames 5')
                is_open = True
            x, y = at(slots[args[0]])
            if kind == 'use':
                # two clicks within 800 ms: a double click
                s.add(f'mousemove {x} {y}', 'frames 3', 'mouse 1 click', 'frames 4', 'mouse 1 click', 'wait 900')
            else:
                # the next press must come 800 ms after this one, or it would be a double click
                tx, ty = (640, 620) if kind == 'drop' else at(slots[args[1]])
                s.add(f'mousemove {x} {y}', 'frames 3', 'mouse 1 down', 'frames 3', f'mousemove {tx} {ty}',
                      'frames 3', 'mouse 1 up', 'wait 850')
            is_open = kind == 'onto'   # a double click and a drop close the inventory
            s.log(kind + ' ' + ' '.join(args))
        reset()
    s.add('wait 1500').log('done').shot('end')
    s.save()


# Rounds of (room or None, items to spawn by tempname or name, {item: slot}, actions on those items).
COMBINE_ROUNDS = [
    # documents and cards onto the clipboard and the wallet ("leaflet" and "doc173" are the documents the player
    # starts with, "misc" is the Playing Card, "origami" a misc that is no card) and onto another item, and an item
    # no rule takes; then the rest is dropped
    ('room2elevator', ['clipboard', 'wallet', 'badge', 'key1', 'coin', 'misc', 'oldpaper', 'origami'],
     {'leaflet': 0, 'doc173': 1, 'wallet': 2, 'oldpaper': 3, 'key1': 4, 'clipboard': 5, 'coin': 6, 'origami': 7,
      'badge': 8, 'misc': 9},
     [('look',), ('onto', 'leaflet', 'clipboard'), ('onto', 'badge', 'clipboard'), ('onto', 'key1', 'clipboard'),
      ('onto', 'coin', 'clipboard'), ('onto', 'coin', 'wallet'), ('onto', 'misc', 'wallet'),
      ('onto', 'oldpaper', 'wallet'), ('onto', 'oldpaper', 'origami'), ('onto', 'origami', 'clipboard'),
      ('onto', 'doc173', 'wallet'), ('onto', 'wallet', 'clipboard'),
      ('drop', 'doc173'), ('drop', 'wallet'), ('drop', 'oldpaper'), ('drop', 'clipboard'), ('drop', 'origami')]),
    # the batteries onto the navigators, the radios and the goggles
    ('room2doors', ['bat', 'bat', 'bat', '18vbat', 's-nav 300 navigator', 's-nav navigator ultimate', 'radio',
                    'fineradio', '18vradio', 'nvgoggles'],
     {'nav300': 0, '18vbat': 1, 'bat1': 2, 'nvgoggles': 3, '18vradio': 4, 'ultimate': 5, 'fineradio': 6, 'radio': 7,
      'bat2': 8, 'bat3': 9},
     [('look',), ('onto', 'bat1', 'nav300'), ('onto', 'bat2', 'ultimate'), ('onto', 'bat2', 'radio'),
      ('onto', 'bat3', 'fineradio'), ('onto', 'bat3', '18vradio'), ('onto', 'bat3', 'nvgoggles'),
      ('onto', '18vbat', 'nav300'), ('onto', '18vbat', 'ultimate'), ('onto', '18vbat', 'fineradio'),
      ('onto', '18vbat', 'radio'), ('onto', '18vbat', '18vradio')]),
    # into the slots the used batteries left: a battery onto the goggles without a battery slot and onto an item
    # that takes none, and an item that no rule takes
    ('room4info', ['bat', '18vbat', 'finenvgoggles', 'gasmask'],
     {'gasmask': 1, 'finenvgoggles': 2, '18vbat': 8, 'bat': 9},
     [('look',), ('onto', 'bat', 'finenvgoggles'), ('onto', 'bat', 'gasmask'), ('onto', '18vbat', 'finenvgoggles'),
      ('onto', 'gasmask', 'bat')]),
]

WEAR_ROUNDS = [
    # the pick hooks of SCP-860 and the omni card; the vest is on once it is picked up; then the ring, the gas mask
    # and the locket on, and a look at their frames
    ('room2elevator', ['scp714', 'gasmask', 'scp427', 'vest', 'supernv', 'scp860', 'key6'],
     {'scp427': 2, 'key6': 3, 'gasmask': 4, 'scp714': 5, 'supernv': 6, 'vest': 7, 'scp860': 8},
     [('look',), ('use', 'scp714'), ('use', 'gasmask'), ('use', 'scp427'), ('look',)]),
    # refused picks, one item at a time (the newest is the nearest): a second vest and a hazmat suit with the vest
    # on, the bulky vest, SCP-1123 with the ring on. Then the goggles on, which takes the gas mask off (their
    # battery is empty, which darkens the screen and keeps its message up: so after the refused picks), a look,
    # and the wearables come off: dropped, the vest taken off (that drops it too)
    ('room4info', ['finevest'], {}, []),
    (None, ['hazmatsuit'], {}, []),
    (None, ['veryfinevest'], {}, []),
    (None, ['1123'], {'scp427': 2, 'gasmask': 4, 'scp714': 5, 'supernv': 6, 'vest': 7},
     [('use', 'supernv'), ('look',), ('drop', 'supernv'), ('drop', 'gasmask'), ('drop', 'scp427'),
      ('drop', 'scp714'), ('use', 'vest'), ('wait', 3500)]),
    # the pick hooks of the strange battery and the metal panel; the goggles on (their battery is empty too), a
    # look, then both pairs and SCP-1499 dropped
    ('room2doors', ['killbat', 'nvgoggles', 'finenvgoggles', 'scp1499', 'scp148'],
     {'nvgoggles': 2, 'finenvgoggles': 4, 'killbat': 5, 'scp148': 6, 'scp1499': 7},
     [('look',), ('use', 'nvgoggles'), ('look',), ('drop', 'nvgoggles'), ('drop', 'finenvgoggles'),
      ('drop', 'scp1499')]),
]


def items_combine():
    # M30: the combining rules of the inventory (DrawGUI, ui/hud.cpp): each battery onto each device, documents and
    # cards onto the clipboard and the wallet and onto other items, and an item no rule takes
    item_rounds('items_combine', COMBINE_ROUNDS)


def items_wear():
    # M30: the pick, drop and worn-frame hooks of the wearables: picking up the items with a pick hook, wearing
    # some, the inventory with their frames, the refused picks, then dropping them
    item_rounds('items_wear', WEAR_ROUNDS)


# ---------------------------------------------------------------- items_914_rough, items_914_fine
# M31: SCP-914's recipes (Use914, item/scp914.cpp), as fixes_main reaches them on seed path1: the room is at
# (48, 120), turned 180; the intake booth's centre is at (50.78, 117.5); from (48, 119.2) facing yaw 180 the camera
# points at the knob, which turns 1.5 degrees per pixel moved to the left and stops at rough and very fine;
# "seteventstate 830" starts a run that ends 10 ticks later. A run refines every item within 0.7 (180 * RoomScale)
# of the intake's centre. One item of each template whose name has a recipe ("Key Card" and "Cowbell" have no
# template), the cup, a document and an item that no recipe takes, each by the shortest name or tempname that
# spawnitem finds that template by (the console types a character a frame). They are spawned in the intake and the
# player goes to the knob before the console closes: items push each other apart only within 1.6 of the camera, so
# they stay where they were spawned. The metal panel and the ingot come last: they take an item that lies in either
# booth; the SCP-1499s and the very fine syringe make NPCs on very fine.
ITEMS_914 = ['gasmask', 'supergasmask', 'gasmask3', 'vest', 'clipboard', 'supernv', 'nvgoggles', 'finenvgoggles',
             'hand', 'hand2', 'firstaid', 'firstaid2', 'hazmatsuit', 'hazmatsuit2', 'scp513', 'cup', 'paper', 'origami',
             'key1', 'key2', 'key3', 'key4', 'key5', 'key6', 'misc', 'coin', '25ct', 'mastercard', 'nav',
             's-nav 310 navigator', 's-nav navigator', 's-nav navigator ultimate', 'radio', 'fineradio',
             'veryfineradio', '18vradio', '420', 'cigarette', 'bat', '18vbat', 'killbat', 'eyedrops', 'supereyedrops',
             'revision eyedrops', 'redvision eyedrops', 'syringe', 'finesyringe', 'veryfinesyringe', 'scp500',
             'scp500death', 'pill', 'scp1499', 'super1499', 'scp148', 'scp148ingot']


def items_914(name, settings):
    # M31: all the items through each setting in turn; settings: (setting, pixels to move the knob before it)
    s = S(name)
    s.menu()
    s.new_game(name='refine')
    s.con('debughud on', 'godmode on', 'notarget on', 'teleport 914').add('wait 1000')
    s.look(right=-15)                                 # yaw 165 at the start: 180
    for setting, px in settings:
        if px:
            # the knob, grabbed and turned; the camera turned with it: back to yaw 180
            s.con('tele 48 0.3 119.2').add('wait 500')
            s.mx += px
            s.add('mouse 1 down', 'frames 2', f'mousemove {s.mx} {s.my}', 'frames 3', 'mouse 1 up', 'wait 500')
            s.look(right=-0.18 * px).log('knob at ' + setting)
        s.con('tele 50.78 0.3 117.5', *['spawnitem ' + t for t in ITEMS_914], 'tele 48 0.3 119.2',
              'seteventstate 830 keep keep')
        s.add('wait 1000').log('refined on ' + setting)
    s.con('tele 45.16 0.3 118.6').add('wait 500').look(down=38).add('wait 500').shot('output')
    s.save()


def items_914_rough():
    # 1:1 (where the knob starts), coarse and rough
    items_914('items_914_rough', (('1:1', 0), ('coarse', -27), ('rough', -40)))


def items_914_fine():
    # fine and very fine
    items_914('items_914_fine', (('fine', 27), ('very fine', 60)))


# ---------------------------------------------------------------- npc_spawn
# every name Console_SpawnNPC (npc/ai.cpp) accepts, in its order; 860-2, 939 and 1048-a are refused there
SPAWN_NAMES = ['008', '008zombie', '049', 'scp049', 'scp-049', '049-2', '0492', 'scp-049-2', 'scp049-2', '049zombie',
               '066', 'scp066', 'scp-066', '096', 'scp096', 'scp-096', '106', 'scp106', 'scp-106', 'larry', '173',
               'scp173', 'scp-173', 'statue', '372', 'scp372', 'scp-372', '513-1', '5131', 'scp513-1', 'scp-513-1',
               '860-2', '8602', 'scp860-2', 'scp-860-2', '939', 'scp939', 'scp-939', '966', 'scp966', 'scp-966',
               '1048-a', 'scp1048-a', 'scp-1048-a', 'scp1048a', 'scp-1048a', '1499-1', '14991', 'scp-1499-1',
               'scp1499-1', 'class-d', 'classd', 'd', 'guard', 'mtf', 'apache', 'helicopter', 'tentacle', 'clerk']


def npc_spawn():
    # the spawn command with every NPC name, a state, a refused kind with a state and an unknown name, on seed
    # path1 in room2storage; then the spawned NPCs are watched for three seconds (godmode and notarget on)
    s = S('npc_spawn')
    s.menu()
    s.new_game(name='npc_spawn')
    s.con('godmode on', 'notarget on', 'teleport room2storage').add('wait 1000')
    s.con(*['spawn ' + n for n in SPAWN_NAMES], 'spawn guard 2', 'spawn 939 1', 'spawn nonsense', 'spawn nonsense 1')
    s.log('N spawned').add('wait 3000').log('N watched').shot('spawned')
    s.save()


# ---------------------------------------------------------------- npc_quickload
def npc_quickload():
    # the two NPC kinds that only QuickLoadEvents (event/event_system.cpp) creates, on seed path1 (godmode and
    # notarget on): three SCP-939 once the player is below y -4600 * RoomScale in room3storage (x 104, z 128; the
    # tele goes to its lower elevator, Objects[3]), and SCP-860-2 once room860's event is in state 1 (the player is
    # in the forest). A quick-load takes about 75 frames.
    s = S('npc_quickload')
    s.menu()
    s.new_game(name='npc_quickload')
    s.con('godmode on', 'notarget on', 'debughud on', 'teleport room3storage', 'tele 102.22 -20.4 123.56')
    s.add('wait 3000').log('Q0 939 loaded').shot('939')
    s.con('teleport room860', 'seteventstate 1 0 0')
    s.add('wait 3000').log('Q1 860-2 loaded').shot('860')
    s.save()


# ---------------------------------------------------------------- events_small
def events_small():
    # the small events of M21 that no other scenario runs with the player in their room: a teleport tour of two maps
    # of the seeds scenario (euclid2, keter8; the difficulty is part of the map), godmode and notarget on. A room
    # that is not the first of its name is reached by its coordinates (the room's position, 0.7 up, as teleport does).
    s = S('events_small')
    s.menu()

    def tour(*rooms):
        for event, where in rooms:
            s.con(where if where.startswith('tele ') else 'teleport ' + where).add('wait 2000').log('R ' + event)
            s.look(right=90).add('wait 500')

    s.new_game(seed='euclid2', extra=[(133, 419)])
    s.con('debughud on', 'godmode on', 'notarget on')
    tour(('room2fan', 'room2_2'), ('room2doors173', 'room2doors'), ('room3door', 'room3'), ('buttghost', 'room2toilets'))
    s.pause().click(659, 529).add('wait 900')         # Quit
    s.click(659, 299).add('wait 2000')                # Quit (without saving)
    s.new_game(seed='keter8', extra=[(133, 440)])
    s.con('debughud on', 'godmode on', 'notarget on')
    tour(('lockroom173', 'lockroom'), ('endroom106', 'endroom'), ('room2elevator', 'tele 96 0.7 112'),
         ('106victim', 'tele 24 0.7 104'), ('106sinkhole', 'tele 80 0.7 128'), ('room4', 'room4'),
         ('tunnel106', 'tunnel'), ('tunnel2smoke', 'tunnel2'), ('room3pit1048', 'tele 40 0.7 80'),
         ('room2pit', 'room2pit'), ('room4tunnels', 'room4tunnels'), ('room2offices2', 'room2offices2'),
         ('room2offices3', 'room2offices3'), ('room3servers', 'room3servers'), ('682roar', 'room2z3'))
    s.save()


# ---------------------------------------------------------------- events_mid
def events_mid():
    # the mid-size events of M22 that no other scenario runs with the player in their room, on the keter8 map of
    # events_small, godmode and notarget on: coffin (keter8's coffin room has it instead of coffin106) and 096spawn
    # (the room3z2 at 80, 80). room2test1074 cannot be reached: InitEvents never creates it.
    s = S('events_mid')
    s.menu()
    s.new_game(seed='keter8', extra=[(133, 440)])
    s.con('debughud on', 'godmode on', 'notarget on')
    for event, where in (('coffin', 'teleport coffin'), ('096spawn', 'tele 80 0.7 80')):
        s.con(where).add('wait 2000').log('R ' + event)
        s.look(right=90).add('wait 500')
    s.save()


# ---------------------------------------------------------------- events_pocket_gates
def events_pocket_gates():
    # the events of M24 that no other scenario runs with the player in their room, on seed path1 (the map of play),
    # godmode and notarget on: the pocket dimension, Gate B and Gate A (both UpdateEndings), each gate in a game of
    # its own. The pocket dimension: teleported into its starting room (136, 136) with its state2 and state3 reset,
    # then 7 away from its centre, where it sends the player somewhere else at random. Gate B: exit1 is at (88, 16),
    # angle 180; the MTF spawn there first (near gateaentrance), so that Gate B removes them as it sets itself up (MTF
    # that spawned after that crashed the game until UpdateMTF stopped spawning them while SCP-173 is gone), then tele
    # to the outside of the upper elevator, above 1040 * RoomScale, where UpdateEndings takes over from UpdateEvents.
    # Both gates show a loading screen that waits for a key.
    s = S('events_pocket_gates')
    s.menu()
    s.new_game(seed='path1')
    s.con('debughud on', 'godmode on', 'notarget on')
    for n in range(6):
        s.con('teleport pocketdimension', 'seteventstate keep 0 0', 'tele 143 0.5 136').add('wait 3000')
        s.log(f'P{n} pocket dimension').shot(f'pocket{n}')
    s.con('teleport exit1').add('wait 3000').log('G0 exit1, MTF spawned')
    s.con('tele 109.19 42.6 22.64')
    s.loaded('G1 gate B').look(right=180).add('wait 4000').shot('gateb')
    s.pause().click(659, 529).add('wait 900')         # Quit
    s.click(659, 299).add('wait 2000')                # Quit (the game cannot be saved here)
    s.new_game(seed='path1')
    s.con('debughud on', 'godmode on', 'notarget on', 'teleport gatea')
    s.loaded('G2 gate A').add('wait 5000').shot('gatea')
    s.save()


# ---------------------------------------------------------------- events_quickload
def events_quickload():
    # the quick-loaded events of M25 that no other scenario reaches (QuickLoadEvents), on seed path1 (the map of play),
    # godmode and notarget on, then Load Game from the pause menu (LoadGameQuick) in the forest of room860. A lower
    # level keeps its room as the player room (more than 1.5 below it); a room is turned after it is filled, so its
    # lower elevator pivot Objects[1] is reached by its turned coordinates. room3storage (104, 128), angle 0: the pivot
    # at (5840, -5392, 1360) * RoomScale; below -4600 * RoomScale three SCP-939 are quick-loaded. room049 (80, 72),
    # angle 270: the pivot at (3211, -3280, 1824) * RoomScale, turned to (1824, -3211); below -2848 * RoomScale two
    # zombies and SCP-049. room860 (104, 24), angle 270: its door is 0.44 from the centre, and SCP-860 selected there
    # and a click open it into the forest, which quick-loads the forest monster.
    s = S('events_quickload')
    s.menu()
    s.new_game(seed='path1')
    s.con('debughud on', 'godmode on', 'notarget on')
    s.con('teleport room3storage').add('wait 1000')
    s.con('tele 126.81 -21.06 133.31').add('wait 4000').log('Q0 room3storage lower level').shot('room3storage')
    s.con('teleport room049').add('wait 1000')
    s.con('tele 87.13 -12.81 59.46').add('wait 4000').log('Q1 room049 lower level').shot('room049')
    s.con('teleport room860')
    s.pick('scp-860')
    s.con('teleport room860')
    s.inventory(('use', 2)).add('mouse 1 click', 'wait 4000').log('Q2 room860 forest').shot('forest')
    s.key(63).add('wait 1000').log('Q3 saved')
    s.pause().click(659, 370, 2)                      # Load Game
    s.loaded('Q4 loaded from the pause menu').add('wait 3000').shot('reloaded')
    s.save()


# ---------------------------------------------------------------- save_roundtrip
def save_roundtrip():
    # M33: save, load, save again, on seed path1 (godmode and notarget on) with a wallet picked up (a second
    # inventory: the inventory section of the save). S1 Save & Quit, LoadGame from the menu's list; S2 Save & Quit
    # (overwrites the save), LoadGame again, then Load Game in the pause menu (LoadGameQuick); S3 Save & Quit. Only
    # S3 stays in Saves/roundtrip. The game does not write the same bytes on a round trip, as v1.3.11 does not (S1, S2
    # and S3 have the same length; runs cut after S1 and S2 compared field by field):
    # - heady grows by 0.05 a load: both loaders put Head 0.05 above its saved y, as the collider; nothing else moves
    #   Head until a death puts it at the camera, so it is harmless;
    # - the alarm event's EventState3 grows by 1 a load: sounds are not saved, the channel of its PA line is not
    #   playing after a load, so the event starts the next line;
    # - the 2 s the game runs between a load and the next save: BlinkTimer, NPC AnimTime, State2 and y, the
    #   EventState of coffin106 and EventState2/3 of room2tesla;
    # - angles are read back from the entity's matrix: NPC pitch 0 / -0 and yaw 180 / -180, the same orientation;
    #   item yaws differ in the last bits;
    # - floor decals (pitch 90) lose their turn in the floor plane on every load: at pitch 90 the matrix holds only
    #   a combination of yaw and roll, and EntityYaw and EntityRoll (matrixYaw, matrixRoll in geom.h) compute them
    #   from rounding residues, so the pair SaveGame writes does not give back the decal's orientation. Some only
    #   change to an equivalent pair ((90, -0, 0) / (90, 180, -180)); many turn: in S2, decal1 (90, -180, -90) comes
    #   back as (90, -0, 0), 90 degrees, decal22 (90, -180, -26.6) as (90, -180, 180), 153 degrees; in S3, decal5
    #   (90, -90, -90) as (90, -0, -0), 180 degrees;
    # - door obj and obj2 x/z differ in the last bits: LoadGame places them globally, they are children of the
    #   room, so the position goes through the room's matrix and back;
    # - door175, between two rooms at (100, 104): after L1 its frame reads back at z 103.99999 instead of 104, so
    #   LoadGame, which finds a door by comparing the frame's position with the saved one exactly, does not find it
    #   and applies none of its saved state: its panels stay at the frame's centre, where CreateDoor puts them,
    #   instead of 1/32 to each side (S2 has x 100 for both). From L2 on the frame matches again (S2 and S3 agree).
    s = S('save_roundtrip')
    s.menu()
    s.new_game(name='roundtrip')
    s.con('godmode on', 'notarget on')
    s.pick('wallet').add('wait 1000').log('W wallet picked')
    for tag in ('S1', 'S2'):
        s.pause().click(659, 529).add('wait 900').click(659, 299).add('wait 2000').log(tag + ' saved and quit')
        s.click(252, 295, 10).click(359, 303, 2)      # LOAD GAME, the save
        s.loaded('L' + tag[1] + ' loaded from the menu')
    s.pause().click(659, 370, 2)                      # Load Game
    s.loaded('L3 quick-loaded')
    s.pause().click(659, 529).add('wait 900').click(659, 299).add('wait 2000').log('S3 saved and quit')
    s.save()


# ---------------------------------------------------------------- mods_example
def mods_example():
    # M40: the example mod, tests/data/mods/example. tools/regress.py runs this scenario with scpcb_example.exe (the
    # game with the mod's code) and the mod copied into mods/ (SETUP). On seed path1, godmode and notarget on: the
    # commands mods, help mods, help example_hello and example_hello; room2scps, with the note, the open door and the
    # janitor of the mod's fill entries, where the mod's event example_lab shows its message and gives the achievement
    # example_visitor; the janitor spawned by its console name; the Example Note through SCP-914 on 1:1, which the
    # mod's recipe turns into a Level 1 Key Card (the 914 moves as in items_914). Save & Quit writes save.txt and the
    # sidecar mods.ini; the save is loaded from the menu's list. Then Save & Quit again, and a second game, "deleted",
    # saved and quit the same way and deleted from the load list (the first row, before "example"), which removes its
    # folder with the sidecar in it. Last, a Keter game, "dead" (permadeath, saved on quit), saved and quit, loaded
    # from the list (the first row, before "example") and lost to the killbat, which deletes its save and its folder
    # with the sidecar in it.
    s = S('mods_example')
    s.menu()
    s.new_game(name='example')
    s.con('godmode on', 'notarget on', 'mods', 'help mods', 'help example_hello', 'example_hello',
          'example_hello Dr. Example')
    s.log('C commands')
    s.con('teleport room2scps').add('wait 3000').log('R room2scps').shot('room2scps')
    s.con('spawn janitor').add('wait 1500').log('N janitor spawned')
    s.con('teleport 914').add('wait 1000')
    s.look(right=-15)
    s.con('tele 50.78 0.3 117.5', 'spawnitem Example Note', 'tele 48 0.3 119.2', 'seteventstate 830 keep keep')
    s.add('wait 1000').log('refined on 1:1')
    s.con('tele 45.16 0.3 118.6').add('wait 500').look(down=38).add('wait 500').shot('output')
    s.pause().click(659, 529).add('wait 900').click(659, 299).add('wait 2000').log('S saved and quit')
    s.click(252, 295, 10).shot('loadlist').click(359, 303, 2)     # LOAD GAME, the save
    s.loaded('L loaded from the menu').add('wait 2000')
    s.pause().click(659, 529).add('wait 900').click(659, 299).add('wait 2000').log('S2 saved and quit')
    s.new_game(name='deleted')
    s.pause().click(659, 529).add('wait 900').click(659, 299).add('wait 2000').log('S3 saved and quit')
    s.click(252, 295, 10).click(443, 303).log('D delete').shot('delete')       # LOAD GAME, Delete of "deleted"
    s.click(591, 380, 10).log('D2 deleted').shot('deleted')                     # Yes
    s.click(463, 225, 10)                                                       # BACK
    s.new_game(name='dead', extra=[(133, 440)])                                 # Keter
    s.pause().click(659, 476).add('wait 900').click(659, 299).add('wait 2000').log('S4 saved and quit')
    s.click(252, 295, 10).click(359, 303, 2)                                    # LOAD GAME, "dead"
    s.loaded('L2 loaded from the menu')
    s.pick('killbat')
    s.add('wait 7000').log('K killed').shot('killed')                         # the death screen
    s.save()


if __name__ == '__main__':
    for make in (menus, intro, play, mapgen, seeds, extras, console, items_use, items_420s, items_combine, items_wear,
                 items_914_rough, items_914_fine, npc_spawn, npc_quickload, events_small, events_mid,
                 events_pocket_gates, events_quickload, save_roundtrip, mods_example):
        make()

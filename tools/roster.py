# Original creature roster. Single source of truth for art + generated C++ data.
# stats: (hp, atk, def, spd) base values, roughly 30..130.
# evo: list of species keys this one can evolve into.

def C(h):
    h = h.lstrip('#')
    return (int(h[0:2], 16), int(h[2:4], 16), int(h[4:6], 16))


ROSTER = [
    # ---------------- Grass
    dict(key='sproutle', name='Sproutle', type='grass', plan='quad', size=0, stage=1,
         f=dict(sprout=True, ears='pointy'), body=C('7cc576'), accent=C('3e9a3e'), accent2=C('7a5230'),
         stats=(50, 50, 55, 45), evo=['bloomback'], starter=True),
    dict(key='bloomback', name='Bloomback', type='grass', plan='quad', size=1, stage=2,
         f=dict(back_bud=True, ears='pointy'), body=C('5fb070'), accent=C('ef6f9a'), accent2=C('ffe07a'),
         stats=(65, 65, 70, 60), evo=['thornoak']),
    dict(key='thornoak', name='Thornoak', type='grass', plan='quad', size=3, stage=3,
         f=dict(back_tree=True, fierce=True, ears='pointy'), body=C('4c9a62'), accent=C('2f8a3a'), accent2=C('7a5230'),
         stats=(85, 85, 90, 70), evo=[]),
    dict(key='cactorn', name='Cactorn', type='grass', plan='biped', size=1, stage=1,
         f=dict(cactus=True, fists=False), body=C('5aa84a'), belly=C('b8e08a'), accent=C('ff6fa0'), accent2=C('fff4c0'),
         stats=(70, 80, 60, 40), evo=[]),

    # ---------------- Fire
    dict(key='embit', name='Embit', type='fire', plan='biped', size=0, stage=1,
         f=dict(tail_flame=True), body=C('f08a4b'), belly=C('ffe0a0'), accent=C('ff4422'), accent2=C('ffd23f'),
         stats=(45, 55, 45, 65), evo=['flarix'], starter=True),
    dict(key='flarix', name='Flarix', type='fire', plan='biped', size=1, stage=2,
         f=dict(tail_flame=True, horns=True), body=C('e2643a'), belly=C('ffd890'), accent=C('ff3311'), accent2=C('ffd23f'),
         stats=(60, 70, 58, 80), evo=['infernox']),
    dict(key='infernox', name='Infernox', type='fire', plan='biped', size=3, stage=3,
         f=dict(tail_flame=True, horns=True, fierce=True, fangs=True, mane_flame=True), body=C('c9442e'), belly=C('ffcc80'),
         accent=C('ff5a1a'), accent2=C('ffe14a'), stats=(80, 95, 72, 95), evo=[]),
    dict(key='ashpup', name='Ashpup', type='fire', plan='quad', size=0, stage=1,
         f=dict(ears='pointy', tail_flame=True), body=C('8a6a5a'), belly=C('e8d0b8'), accent=C('ff6a1a'), accent2=C('ffd23f'),
         stats=(50, 65, 45, 70), evo=['blazehound']),
    dict(key='blazehound', name='Blazehound', type='fire', plan='quad', size=2, stage=2,
         f=dict(ears='pointy', mane_flame=True, fierce=True, fangs=True), body=C('6e4a3e'), belly=C('e8c8a8'),
         accent=C('ff5a1a'), accent2=C('ffd23f'), stats=(75, 95, 60, 95), evo=[]),

    # ---------------- Water
    dict(key='puddlet', name='Puddlet', type='water', plan='blob', size=0, stage=1,
         f=dict(feet=True), body=C('5aaef0'), belly=C('d8f0ff'), accent=C('2a6fd0'),
         stats=(55, 45, 55, 50), evo=['tidefrog'], starter=True),
    dict(key='tidefrog', name='Tidefrog', type='water', plan='blob', size=1, stage=2,
         f=dict(feet=True, spikes=True), body=C('3f8fe0'), belly=C('d0ecff'), accent=C('a0e0ff'),
         stats=(70, 60, 70, 60), evo=['torrentoad']),
    dict(key='torrentoad', name='Torrentoad', type='water', plan='blob', size=3, stage=3,
         f=dict(feet=True, spikes=True, fierce=True, fangs=True), body=C('2f70c8'), belly=C('c8e8ff'), accent=C('8ad8ff'),
         stats=(95, 80, 90, 55), evo=[]),
    dict(key='shellby', name='Shellby', type='water', plan='bug', size=0, stage=1,
         f=dict(shell_line=False, stripes=True), body=C('4aa0a8'), accent=C('2a6a80'),
         stats=(55, 45, 75, 35), evo=['krakshell']),
    dict(key='krakshell', name='Krakshell', type='water', plan='bug', size=2, stage=2,
         f=dict(stripes=True, horn=True, fierce=True), body=C('3a8898'), accent=C('1e5070'), accent2=C('f0f0f0'),
         stats=(75, 75, 105, 40), evo=[]),

    # ---------------- Lightning
    dict(key='voltick', name='Voltick', type='lightning', plan='bug', size=0, stage=1,
         f=dict(bolt=True, wings=True), body=C('f0d040'), accent=C('ffffff'), accent2=C('fff070'),
         stats=(40, 55, 45, 80), evo=['joltbeetle']),
    dict(key='joltbeetle', name='Joltbeetle', type='lightning', plan='bug', size=2, stage=2,
         f=dict(bolt=True, horn=True, shell_line=True, fierce=True), body=C('e0b020'), accent=C('fff070'), accent2=C('ffffa0'),
         stats=(60, 85, 70, 100), evo=[]),
    dict(key='sparkfuzz', name='Sparkfuzz', type='lightning', plan='blob', size=0, stage=1,
         f=dict(wool=True, feet=True), body=C('6a7ad0'), belly=C('fff8c0'), accent=C('fff3a0'),
         stats=(55, 50, 50, 55), evo=['stormwool']),
    dict(key='stormwool', name='Stormwool', type='lightning', plan='blob', size=2, stage=2,
         f=dict(wool=True, feet=True, fierce=True, antenna=True), body=C('4a58b8'), belly=C('fff0a0'), accent=C('ffe640'),
         stats=(85, 80, 70, 60), evo=[]),

    # ---------------- Psychic
    dict(key='mindlet', name='Mindlet', type='psychic', plan='floater', size=0, stage=1,
         f=dict(cyclops=True, sparkles=True), body=C('c070e0'), accent=C('e0a0ff'), accent2=C('ff60c0'),
         stats=(45, 65, 45, 70), evo=['oculord']),
    dict(key='oculord', name='Oculord', type='psychic', plan='floater', size=2, stage=2,
         f=dict(cyclops=True, sparkles=True, tendrils=True, crown=True), body=C('9a48c8'), accent=C('d080ff'), accent2=C('ff50b0'),
         stats=(65, 100, 65, 90), evo=[]),
    dict(key='wispy', name='Wispy', type='psychic', plan='floater', size=0, stage=1,
         f=dict(ghost=True), body=C('b8a8e8'), accent=C('8060c0'),
         stats=(40, 60, 50, 75), evo=['phantorb']),
    dict(key='phantorb', name='Phantorb', type='psychic', plan='floater', size=2, stage=2,
         f=dict(ghost=True, fierce=True, fangs=True, sparkles=True), body=C('7a5ab8'), accent=C('c090ff'), accent2=C('e0c0ff'),
         stats=(60, 90, 60, 100), evo=[]),

    # ---------------- Fighting
    dict(key='pebbit', name='Pebbit', type='fighting', plan='blob', size=0, stage=1,
         f=dict(rocky=True, fists=True, nobelly=True), body=C('a08a70'), accent=C('7a6450'),
         stats=(55, 70, 75, 25), evo=['boulderon']),
    dict(key='boulderon', name='Boulderon', type='fighting', plan='blob', size=2, stage=2,
         f=dict(rocky=True, fists=True, fierce=True, nobelly=True), body=C('8a7458'), accent=C('5e4a38'),
         stats=(85, 100, 110, 25), evo=[]),
    dict(key='jabbit', name='Jabbit', type='fighting', plan='biped', size=0, stage=1,
         f=dict(ears='long', fists=True), body=C('e8c090'), belly=C('fff0e0'), accent=C('e04030'),
         stats=(50, 70, 45, 65), evo=['kickaroo']),
    dict(key='kickaroo', name='Kickaroo', type='fighting', plan='biped', size=2, stage=2,
         f=dict(ears='long', fists=True, fierce=True, big_tail=True), body=C('c89060'), belly=C('fff0e0'), accent=C('d03020'),
         stats=(75, 105, 65, 85), evo=[]),

    # ---------------- Darkness
    dict(key='shadepup', name='Shadepup', type='darkness', plan='quad', size=0, stage=1,
         f=dict(ears='pointy', tail=True), body=C('4a4a5a'), belly=C('9a9ab0'), accent=C('c03040'),
         stats=(45, 65, 45, 65), evo=['nightfang']),
    dict(key='nightfang', name='Nightfang', type='darkness', plan='quad', size=2, stage=2,
         f=dict(ears='pointy', tail=True, fierce=True, fangs=True, spikes=True), body=C('34343f'), belly=C('8a8aa0'),
         accent=C('c02838'), stats=(70, 100, 65, 90), evo=[]),
    dict(key='sneakat', name='Sneakat', type='darkness', plan='biped', size=1, stage=1,
         f=dict(ears='pointy', tail=True, fierce=True), body=C('3a3050'), belly=C('8070a0'), accent=C('ffd040'),
         stats=(55, 80, 50, 95), evo=[]),

    # ---------------- Metal
    dict(key='boltnut', name='Boltnut', type='metal', plan='blob', size=0, stage=1,
         f=dict(visor=True, antenna=True, nobelly=True, feet=True), body=C('a8b0b8'), accent=C('e04040'), accent2=C('60f0ff'),
         stats=(50, 50, 75, 40), evo=['gearhulk']),
    dict(key='gearhulk', name='Gearhulk', type='metal', plan='blob', size=2, stage=2,
         f=dict(gear=True, nobelly=True, feet=True, fists=True), body=C('8890a0'), accent=C('c8ccd8'), accent2=C('ffcc30'),
         stats=(75, 80, 105, 35), evo=['ironclad']),
    dict(key='ironclad', name='Ironclad', type='metal', plan='biped', size=3, stage=3,
         f=dict(horns=True, fists=True, fierce=True), body=C('7a8494'), belly=C('c8d0dc'), accent=C('a8b4c8'),
         stats=(90, 100, 125, 45), evo=[]),
    dict(key='clinkbug', name='Clinkbug', type='metal', plan='bug', size=1, stage=1,
         f=dict(horn=True, shell_line=True), body=C('b0b8c4'), accent=C('707a88'),
         stats=(55, 65, 85, 55), evo=[]),

    # ---------------- Fairy
    dict(key='puffkin', name='Puffkin', type='fairy', plan='blob', size=0, stage=1,
         f=dict(bow=True, feet=True), body=C('ffb8d0'), belly=C('fff0f6'), accent=C('ff5a9a'), accent2=C('ffffff'),
         stats=(60, 45, 50, 45), evo=['glimmerpuff']),
    dict(key='glimmerpuff', name='Glimmerpuff', type='fairy', plan='floater', size=2, stage=2,
         f=dict(wings=True, sparkles=True, crown=False), body=C('ff9ac0'), belly=C('fff0f6'), accent=C('ffe0f0'), accent2=C('fff070'),
         stats=(90, 75, 75, 60), evo=[]),
    dict(key='pixibell', name='Pixibell', type='fairy', plan='floater', size=1, stage=1,
         f=dict(petals=True, sparkles=True), body=C('fff0a0'), belly=C('ffffe0'), accent=C('ff80b8'), accent2=C('ffffff'),
         stats=(55, 70, 60, 80), evo=[]),

    # ---------------- Dragon
    dict(key='wyrmlet', name='Wyrmlet', type='dragon', plan='serpent', size=0, stage=1,
         f=dict(fin=True), body=C('6a8ad8'), belly=C('e0e8ff'), accent=C('ffffff'),
         stats=(45, 65, 45, 55), evo=['drakewing']),
    dict(key='drakewing', name='Drakewing', type='dragon', plan='serpent', size=1, stage=2,
         f=dict(fin=True, horns=True, wings=True), body=C('4a6ac8'), belly=C('e0e8ff'), accent=C('9ac8ff'),
         stats=(65, 85, 65, 70), evo=['skyrex']),
    dict(key='skyrex', name='Skyrex', type='dragon', plan='biped', size=3, stage=3,
         f=dict(wings=True, horns=True, fierce=True, fangs=True, tail=True), body=C('c88a40'), belly=C('ffe8b0'),
         accent=C('3e7a5a'), stats=(95, 115, 85, 80), evo=[]),

    # ---------------- Colorless
    dict(key='chirpin', name='Chirpin', type='colorless', plan='bird', size=0, stage=1,
         f=dict(crest=True), body=C('c8a070'), belly=C('fff0d8'), accent=C('8a6040'), accent2=C('ffb030'),
         stats=(45, 50, 40, 75), evo=['gustwing']),
    dict(key='gustwing', name='Gustwing', type='colorless', plan='bird', size=2, stage=2,
         f=dict(crest=True, fierce=True), body=C('b08050'), belly=C('fff0d8'), accent=C('e04a30'), accent2=C('ffb030'),
         stats=(70, 80, 65, 105), evo=[]),
    dict(key='lumpo', name='Lumpo', type='colorless', plan='blob', size=2, stage=1,
         f=dict(sleepy=True, feet=True, ears='pointy'), body=C('5a7a8a'), belly=C('f0e8d0'),
         stats=(130, 75, 70, 20), evo=[]),
]

# ---------------- Added later. New species are appended (never inserted) so species ids, and
# with them the Puzdex save bits, stay the same. The Puzdex lists them in DEX_ORDER below.
ROSTER += [
    # third stages for the two-stage lines of types that had no three-stage line
    dict(key='voltitan', name='Voltitan', type='lightning', plan='bug', size=3, stage=3,
         f=dict(bolt=True, horn=True, wings=True, fierce=True, stripes=True, shell_line=True), body=C('40404c'), accent=C('ffe030'), accent2=C('ffffa0'),
         stats=(80, 105, 85, 115), evo=[]),
    dict(key='omniscle', name='Omniscle', type='psychic', plan='floater', size=3, stage=3,
         f=dict(cyclops=True, sparkles=True, tendrils=True, crown=True, wings=True), body=C('3a2a80'), accent=C('ffd040'),
         accent2=C('ff40a0'), stats=(85, 120, 80, 100), evo=[]),
    dict(key='champaroo', name='Champaroo', type='fighting', plan='biped', size=3, stage=3,
         f=dict(ears='long', fists=True, fierce=True, big_tail=True, belt=True, headband=True, victory=True, compact=True),
         body=C('8e5a36'), belly=C('ffe8d0'), accent=C('e03838'), accent2=C('f8c838'), stats=(95, 125, 80, 95), evo=[]),
    dict(key='eclipsor', name='Eclipsor', type='darkness', plan='quad', size=3, stage=3,
         f=dict(ears='pointy', tail=True, fierce=True, fangs=True, mane_flame=True, horn=True), body=C('262632'),
         belly=C('7a7a96'), accent=C('9a40e0'), accent2=C('e0b0ff'), stats=(90, 120, 80, 105), evo=[]),
    dict(key='seraphluff', name='Seraphluff', type='fairy', plan='floater', size=3, stage=3,
         f=dict(wings=True, sparkles=True, crown=True, petals=True), body=C('fff4f8'), belly=C('ffffff'), accent=C('ff70b0'),
         accent2=C('ffd040'), stats=(110, 95, 90, 75), evo=[]),
    dict(key='tempestalon', name='Tempestal', type='colorless', plan='bird', size=3, stage=3,
         f=dict(crest=True, fierce=True), body=C('606c88'), belly=C('e8ecf8'), accent=C('283048'), accent2=C('ffe040'),
         stats=(85, 100, 75, 125), evo=[]),

    # new three-stage lines
    dict(key='vinelet', name='Vinelet', type='grass', plan='serpent', size=0, stage=1,
         f=dict(sprout=True), body=C('88c860'), belly=C('e8f8c0'), accent=C('3e9a3e'),
         stats=(45, 55, 45, 60), evo=['creepvine']),
    dict(key='creepvine', name='Creepvine', type='grass', plan='serpent', size=1, stage=2,
         f=dict(spikes=True), body=C('68a848'), belly=C('d8f0b0'), accent=C('ef6f9a'),
         stats=(60, 75, 60, 75), evo=['verdanaga']),
    dict(key='verdanaga', name='Verdanaga', type='grass', plan='serpent', size=3, stage=3,
         f=dict(spikes=True, horns=True, fierce=True), body=C('4a8a3a'), belly=C('c8e8a0'), accent=C('ff80a8'),
         stats=(80, 100, 80, 90), evo=[]),
    dict(key='wickit', name='Wickit', type='fire', plan='floater', size=0, stage=1,
         f=dict(ghost=True), body=C('ffb060'), accent=C('ff5020'),
         stats=(40, 65, 40, 70), evo=['lanternix']),
    dict(key='lanternix', name='Lanternix', type='fire', plan='floater', size=1, stage=2,
         f=dict(ghost=True, sparkles=True), body=C('f08a40'), accent=C('ff4010'), accent2=C('ffe060'),
         stats=(55, 85, 55, 85), evo=['pyrowisp']),
    dict(key='pyrowisp', name='Pyrowisp', type='fire', plan='floater', size=3, stage=3,
         f=dict(ghost=True, sparkles=True, fierce=True, fangs=True, crown=True), body=C('e06030'), accent=C('ff3008'),
         accent2=C('ffe860'), stats=(70, 115, 65, 105), evo=[]),
    dict(key='drizzlet', name='Drizzlet', type='water', plan='bird', size=0, stage=1,
         f=dict(crest=True), body=C('70b8f0'), belly=C('e8f6ff'), accent=C('2a70c0'), accent2=C('ffd060'),
         stats=(45, 50, 45, 65), evo=['rainwing']),
    dict(key='rainwing', name='Rainwing', type='water', plan='bird', size=1, stage=2,
         f=dict(crest=True), body=C('4a98e0'), belly=C('e0f2ff'), accent=C('1e58b0'), accent2=C('ffc040'),
         stats=(60, 70, 60, 85), evo=['monsoar']),
    dict(key='monsoar', name='Monsoar', type='water', plan='bird', size=3, stage=3,
         f=dict(crest=True, fierce=True), body=C('2f78c8'), belly=C('d8eeff'), accent=C('a0e0ff'), accent2=C('ffb030'),
         stats=(80, 95, 75, 110), evo=[]),
    dict(key='rivetpup', name='Rivetpup', type='metal', plan='quad', size=0, stage=1,
         f=dict(ears='pointy', tail=True, visor=False), body=C('a0a8b8'), belly=C('d8dce8'), accent=C('e0a030'),
         stats=(50, 55, 65, 50), evo=['bolthound']),
    dict(key='bolthound', name='Bolthound', type='metal', plan='quad', size=1, stage=2,
         f=dict(ears='pointy', tail=True, spikes=True), body=C('8890a4'), belly=C('c8ccdc'), accent=C('f0b030'),
         stats=(65, 75, 85, 65), evo=['titanhound']),
    dict(key='titanhound', name='Titanhound', type='metal', plan='quad', size=3, stage=3,
         f=dict(ears='pointy', tail=True, spikes=True, fierce=True, fangs=True, horn=True), body=C('6e7890'),
         belly=C('b8c0d4'), accent=C('ffc030'), stats=(85, 100, 115, 75), evo=[]),
]

# the new third stages hang off the old second stages
for _r in ROSTER:
    _r['evo'] = list(_r['evo'])
for _a, _b in (('joltbeetle', 'voltitan'), ('oculord', 'omniscle'), ('kickaroo', 'champaroo'),
               ('nightfang', 'eclipsor'), ('glimmerpuff', 'seraphluff'), ('gustwing', 'tempestalon')):
    next(r for r in ROSTER if r['key'] == _a)['evo'] = [_b]

# Line traits (see include/abilities.h): one per evolution line, keyed by the line's first stage.
LINE_TRAITS = {
    'sproutle': 'soothing_bloom', 'vinelet': 'overgrowth', 'cactorn': 'bloom_after_battle',
    'embit': 'worthy_foe', 'ashpup': 'quick_draw', 'wickit': 'will_o_wisp',
    'puddlet': 'downpour', 'shellby': 'shell_up', 'drizzlet': 'ahead_of_storm',
    'voltick': 'capacitor', 'sparkfuzz': 'thundercloud',
    'mindlet': 'precognition', 'wispy': 'phase',
    'pebbit': 'tough_training', 'jabbit': 'flurry',
    'shadepup': 'ambush', 'sneakat': 'light_fingers',
    'boltnut': 'self_assembly', 'rivetpup': 'loyal_guard', 'clinkbug': 'wind_chime',
    'puffkin': 'healing_light', 'pixibell': 'mischief',
    'wyrmlet': 'storm_wings',
    'chirpin': 'tailwind', 'lumpo': 'dead_weight',
}
for _root, _trait in LINE_TRAITS.items():
    _stack = [_root]
    while _stack:
        _k = _stack.pop()
        _r = next(r for r in ROSTER if r['key'] == _k)
        _r['trait'] = _trait
        _stack += _r['evo']
for _r in ROSTER:
    assert 'trait' in _r, _r['key']

KEYS = [r['key'] for r in ROSTER]
for r in ROSTER:
    for e in r['evo']:
        assert e in KEYS, e


# Puzdex entries: a short lore blurb per species (wrapped on screen, keep to ~110 characters).
LORE = {
    'sproutle': 'Naps in sunny meadows with its sprout held high. The sprout droops when it is hungry.',
    'bloomback': 'The bud on its back opens at dawn. Its sweet scent calms even angry wild Puzmons.',
    'thornoak': 'A walking grove. Old travellers rest in its shade, and birds nest in its branches.',
    'cactorn': 'Stores a whole season of rain in its body. Its flower blooms only after a battle won.',
    'embit': 'The flame on its tail shows its mood. It flickers blue when Embit is feeling shy.',
    'flarix': 'Sharpens its horns on hot rocks. It sparks a little every time it sneezes.',
    'infernox': 'Its fiery mane can melt iron. It only roars at foes it thinks are worthy.',
    'ashpup': 'Rolls in warm ash to stay cozy. Playful, but its nips leave little scorch marks.',
    'blazehound': 'Races across burnt plains faster than wildfire. Its howl echoes for miles.',
    'puddlet': 'Leaves a trail of puddles wherever it hops. It is happiest on rainy days.',
    'tidefrog': 'Its spiny back holds water like a sponge. It sprays it at anyone who startles it.',
    'torrentoad': 'One croak can call a downpour. Rivers are said to swell when it is angry.',
    'shellby': 'Hides in its striped shell when nervous, which is most of the time.',
    'krakshell': 'Its shell is harder than coral. Ships steer clear of the reefs where it sleeps.',
    'voltick': 'Clings to power lines to snack on static. Its bite tingles for hours.',
    'joltbeetle': 'Its wing cases store lightning. A swarm can light up a whole valley at night.',
    'sparkfuzz': 'Its fluffy coat crackles with static. Touching it makes your hair stand on end.',
    'stormwool': 'Gathers thunderclouds in its wool. Farmers watch it to guess the weather.',
    'mindlet': 'Floats quietly and reads the thoughts of those nearby. It giggles at silly ones.',
    'oculord': 'Its great eye sees a few seconds into the future. It is never caught off guard.',
    'wispy': 'Drifts through old ruins like a lantern. It leads lost travellers home.',
    'phantorb': 'Can pass through walls. It hums a strange tune only psychic Puzmons can hear.',
    'pebbit': 'Trains by headbutting boulders. Most of the time the boulder loses.',
    'boulderon': 'Its fists are solid stone. It can punch a tunnel straight through a hill.',
    'jabbit': 'Shadowboxes from sunrise to sunset. It never backs down from a challenge.',
    'kickaroo': 'Its kicks are so fast they whistle. It bows to every opponent after a match.',
    'shadepup': 'Hides in shadows and pounces on toes. It is braver than it looks.',
    'nightfang': 'Hunts under moonless skies. Its eyes glow like embers in the dark.',
    'sneakat': 'Steals shiny trinkets and hides them. Nobody has ever found its stash.',
    'boltnut': 'A tiny tinkerer that tightens loose bolts. It rattles when it laughs.',
    'gearhulk': 'Its gears grind day and night. It slowly builds itself into something bigger.',
    'ironclad': 'Clad in plates no blade can scratch. It guards ancient forges as a sentinel.',
    'clinkbug': 'Its metal shell chimes as it walks. Packs of them sound like wind bells.',
    'puffkin': 'Soft as a cloud and twice as light. A gentle breeze can carry it away.',
    'glimmerpuff': 'Glows softly in the dark. Its light is said to heal tired hearts.',
    'pixibell': 'Rings like a bell when it laughs. It plays harmless tricks on travellers.',
    'wyrmlet': 'Born in mountain caves. It chews on gemstones to grow its scales.',
    'drakewing': 'Glides on warm updrafts high above the peaks. Its scales shine like copper.',
    'skyrex': 'Ruler of the high skies. Storms part when it spreads its mighty wings.',
    'chirpin': 'Sings at dawn to wake the forest. It never gets the same song wrong twice.',
    'gustwing': 'Rides the jet stream for days without landing. Its wingbeats stir up gales.',
    'lumpo': 'Eats, sleeps and eats again. It is so heavy that it rarely needs to move.',
}

LORE.update({
    'voltitan': 'Its horn draws lightning from clear skies. It sleeps through storms, recharging.',
    'omniscle': 'Sees every path the future might take. It chooses the kindest one, most days.',
    'champaroo': 'Undefeated in a thousand bouts. It wears its golden belt with quiet pride.',
    'eclipsor': 'When it howls, the moon seems to dim. Even shadows step aside for it.',
    'seraphluff': 'Drifts above the clouds on silken wings. Its song can mend a broken heart.',
    'tempestalon': 'Its wingbeats whip up storms. It circles the world once every season.',
    'vinelet': 'Coils around sunny branches to nap. Its sprout turns to follow the sun.',
    'creepvine': 'Its thorny coils climb old walls. Flowers bloom wherever it has rested.',
    'verdanaga': 'Ancient forests grow along its trail. Its roots reach deep underground.',
    'wickit': 'A tiny flame that hides in candles. It flickers when it is happy.',
    'lanternix': 'Guides travellers through dark woods, but tricks the rude ones in circles.',
    'pyrowisp': 'Its crown of fire never goes out. Old tales say it burns without fuel.',
    'drizzlet': 'Splashes in puddles all day. Its feathers shed water like a duck.',
    'rainwing': 'Flies ahead of rain clouds. Farmers cheer when it passes overhead.',
    'monsoar': 'Its wingspan blots out the sun. Each flap brings a fresh downpour.',
    'rivetpup': 'Chews on loose screws like treats. Its tail clanks when it wags.',
    'bolthound': 'Its steel spines bristle at strangers. It guards scrapyards loyally.',
    'titanhound': 'Its armour can stop a cannonball. It never leaves its master\'s side.',
})

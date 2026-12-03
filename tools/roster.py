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

KEYS = [r['key'] for r in ROSTER]
for r in ROSTER:
    for e in r['evo']:
        assert e in KEYS, e

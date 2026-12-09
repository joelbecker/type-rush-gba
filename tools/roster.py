# Original creature roster. Single source of truth for art + generated C++ data.
# stats: (hp, atk, def, spd) base values, roughly 30..130.
# evo: list of species keys this one can evolve into.

def C(h):
    h = h.lstrip('#')
    return (int(h[0:2], 16), int(h[2:4], 16), int(h[4:6], 16))


ROSTER = [
    # ---------------- Grass
    dict(key='sproutle', name='Sproutle', type='grass', plan='custom', size=0, stage=1,
         f=dict(), body=C('a08a68'), belly=C('f0e4c8'), accent=C('5cba4c'), accent2=C('8ad870'), accent3=C('4a3828'),
         stats=(50, 50, 55, 45), evo=['bloomback'], starter=True),
    dict(key='bloomback', name='Bloomback', type='grass', plan='custom', size=1, stage=2,
         f=dict(), body=C('8a7a5c'), belly=C('e8dcc0'), accent=C('ef6f9a'), accent2=C('5aa848'), accent3=C('3e3024'),
         stats=(65, 65, 70, 60), evo=['thornoak']),
    dict(key='thornoak', name='Thornoak', type='grass', plan='custom', size=3, stage=3,
         f=dict(), body=C('6e5a44'), belly=C('d4c4a4'), accent=C('3e8a3e'), accent2=C('ffd060'), accent3=C('2e2418'),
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
    dict(key='ashpup', name='Ashpup', type='fire', plan='custom', size=0, stage=1,
         f=dict(), body=C('8a7c78'), belly=C('e4d4c4'), accent=C('ff6a1a'), accent2=C('ffd23f'), accent3=C('5a4c4a'),
         stats=(50, 65, 45, 70), evo=['blazehound']),
    dict(key='blazehound', name='Blazehound', type='fire', plan='custom', size=2, stage=2,
         f=dict(), body=C('5e5460'), belly=C('c8b8b4'), accent=C('ff5a1a'), accent2=C('ffd23f'),
         stats=(75, 95, 60, 95), evo=[]),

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
    dict(key='shellby', name='Shellby', type='water', plan='custom', size=0, stage=1,
         f=dict(), body=C('3a9aa8'), belly=C('e8f4f0'), accent=C('ff7a5a'),
         stats=(55, 45, 75, 35), evo=['krakshell']),
    dict(key='krakshell', name='Krakshell', type='water', plan='custom', size=2, stage=2,
         f=dict(), body=C('5a7a88'), belly=C('b8f0d8'), accent=C('e8583a'), accent2=C('ff8ab0'), accent3=C('5a1a10'),
         stats=(75, 75, 105, 40), evo=[]),

    # ---------------- Lightning
    dict(key='voltick', name='Voltick', type='lightning', plan='bug', size=0, stage=1,
         f=dict(bolt=True, wings=True), body=C('f0d040'), accent=C('ffffff'), accent2=C('fff070'),
         stats=(40, 55, 45, 80), evo=['joltbeetle']),
    dict(key='joltbeetle', name='Joltbeetle', type='lightning', plan='bug', size=2, stage=2,
         f=dict(bolt=True, horn=True, shell_line=True, fierce=True), body=C('e0b020'), accent=C('fff070'), accent2=C('ffffa0'),
         stats=(60, 85, 70, 100), evo=[]),
    dict(key='sparkfuzz', name='Sparkfuzz', type='lightning', plan='custom', size=0, stage=1,
         f=dict(), body=C('fff4d0'), accent=C('ffe040'), accent3=C('4a5a9a'),
         stats=(55, 50, 50, 55), evo=['stormwool']),
    dict(key='stormwool', name='Stormwool', type='lightning', plan='custom', size=2, stage=2,
         f=dict(), body=C('7a84a4'), accent=C('ffe640'), accent2=C('f0c860'), accent3=C('2e3258'),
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
    dict(key='phantorb', name='Phantorb', type='psychic', plan='custom', size=2, stage=2,
         f=dict(), body=C('9a70e0'), belly=C('d8e4ff'), accent=C('a8b8e8'), accent2=C('e0c0ff'), accent3=C('5a4a6a'),
         stats=(60, 90, 60, 100), evo=[]),

    # ---------------- Fighting
    dict(key='pebbit', name='Pebbit', type='fighting', plan='custom', size=0, stage=1,
         f=dict(), body=C('a8967c'), belly=C('f4f0e8'), accent=C('6a5a48'), accent2=C('e04040'),
         stats=(55, 70, 75, 25), evo=['boulderon']),
    dict(key='boulderon', name='Boulderon', type='fighting', plan='custom', size=2, stage=2,
         f=dict(), body=C('8a7458'), accent=C('4e3e2e'), accent2=C('6aa048'),
         stats=(85, 100, 110, 25), evo=[]),
    dict(key='jabbit', name='Jabbit', type='fighting', plan='biped', size=0, stage=1,
         f=dict(ears='long', fists=True), body=C('e8c090'), belly=C('fff0e0'), accent=C('e04030'),
         stats=(50, 70, 45, 65), evo=['kickaroo']),
    dict(key='kickaroo', name='Kickaroo', type='fighting', plan='biped', size=2, stage=2,
         f=dict(ears='long', fists=True, fierce=True, big_tail=True), body=C('c89060'), belly=C('fff0e0'), accent=C('d03020'),
         stats=(75, 105, 65, 85), evo=[]),

    # ---------------- Darkness
    dict(key='shadepup', name='Shadepup', type='darkness', plan='custom', size=0, stage=1,
         f=dict(), body=C('545470'), belly=C('a4a4c0'), accent=C('d07080'), accent2=C('ffffff'),
         stats=(45, 65, 45, 65), evo=['nightfang']),
    dict(key='nightfang', name='Nightfang', type='darkness', plan='custom', size=2, stage=2,
         f=dict(), body=C('3c3c50'), belly=C('8a8aa4'), accent=C('ff4030'), accent2=C('e8e4c8'),
         stats=(70, 100, 65, 90), evo=[]),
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
    dict(key='clinkbug', name='Clinkbug', type='metal', plan='custom', size=1, stage=1,
         f=dict(), body=C('b0b8c4'), accent=C('707a88'), accent2=C('ffd060'), accent3=C('3a4250'),
         stats=(55, 65, 85, 55), evo=[]),

    # ---------------- Fairy
    dict(key='puffkin', name='Puffkin', type='fairy', plan='custom', size=0, stage=1,
         f=dict(), body=C('ffa8c8'), belly=C('fff4e8'), accent=C('ffe0f0'), accent2=C('ffc040'),
         stats=(60, 45, 50, 45), evo=['glimmerpuff']),
    dict(key='glimmerpuff', name='Glimmerpuff', type='fairy', plan='floater', size=2, stage=2,
         f=dict(wings=True, sparkles=True, crown=False), body=C('ff9ac0'), belly=C('fff0f6'), accent=C('ffe0f0'), accent2=C('fff070'),
         stats=(90, 75, 75, 60), evo=[]),
    dict(key='pixibell', name='Pixibell', type='fairy', plan='custom', size=1, stage=1,
         f=dict(), body=C('ffe8d0'), belly=C('d8ecff'), accent=C('8c7cf0'), accent2=C('ffd040'), accent3=C('5040b0'),
         stats=(55, 70, 60, 80), evo=[]),

    # ---------------- Dragon
    dict(key='wyrmlet', name='Wyrmlet', type='dragon', plan='serpent', size=0, stage=1,
         f=dict(fin=True), body=C('6a8ad8'), belly=C('e0e8ff'), accent=C('ffffff'),
         stats=(45, 65, 45, 55), evo=['drakewing']),
    dict(key='drakewing', name='Drakewing', type='dragon', plan='custom', size=1, stage=2,
         f=dict(), body=C('4a6ac8'), belly=C('e0e8ff'), accent=C('4aa88a'),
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
    dict(key='eclipsor', name='Eclipsor', type='darkness', plan='custom', size=3, stage=3,
         f=dict(), body=C('34344a'), belly=C('8a8aa8'), accent=C('8a40d8'), accent2=C('e0b8ff'),
         stats=(90, 120, 80, 105), evo=[]),
    dict(key='seraphluff', name='Seraphluff', type='fairy', plan='custom', size=3, stage=3,
         f=dict(), body=C('ffc8dc'), belly=C('fff4ec'), accent=C('fff4f0'), accent2=C('ffd040'), accent3=C('c83878'), stats=(110, 95, 90, 75), evo=[]),
    dict(key='tempestalon', name='Tempestal', type='colorless', plan='bird', size=3, stage=3,
         f=dict(crest=True, fierce=True), body=C('606c88'), belly=C('e8ecf8'), accent=C('283048'), accent2=C('ffe040'),
         stats=(85, 100, 75, 125), evo=[]),

    # new three-stage lines
    dict(key='vinelet', name='Vinelet', type='grass', plan='custom', size=0, stage=1,
         f=dict(), body=C('88c860'), belly=C('e8f8c0'), accent=C('3e9a3e'),
         stats=(45, 55, 45, 60), evo=['creepvine']),
    dict(key='creepvine', name='Creepvine', type='grass', plan='custom', size=1, stage=2,
         f=dict(), body=C('68a848'), belly=C('fff0a0'), accent=C('ef6f9a'), accent2=C('9a6a40'), accent3=C('5a3a20'),
         stats=(60, 75, 60, 75), evo=['verdanaga']),
    dict(key='verdanaga', name='Verdanaga', type='grass', plan='custom', size=3, stage=3,
         f=dict(), body=C('4a8a3a'), belly=C('d8eca0'), accent=C('7ec04a'), accent2=C('ff80a8'), accent3=C('6a4a2a'),
         stats=(80, 100, 80, 90), evo=[]),
    dict(key='wickit', name='Wickit', type='fire', plan='custom', size=0, stage=1,
         f=dict(), body=C('ffb060'), belly=C('f4e4c4'), accent=C('ff6a20'), accent2=C('ffe070'),
         stats=(40, 65, 40, 70), evo=['lanternix']),
    dict(key='lanternix', name='Lanternix', type='fire', plan='custom', size=1, stage=2,
         f=dict(), body=C('6a4a3a'), accent=C('ff6a18'), accent2=C('ffe070'),
         stats=(55, 85, 55, 85), evo=['pyrowisp']),
    dict(key='pyrowisp', name='Pyrowisp', type='fire', plan='custom', size=3, stage=3,
         f=dict(), body=C('f05818'), belly=C('ffd040'), accent=C('ffa030'), accent2=C('fff0a0'), accent3=C('5a1408'), stats=(70, 115, 65, 105), evo=[]),
    dict(key='drizzlet', name='Drizzlet', type='water', plan='custom', size=0, stage=1,
         f=dict(), body=C('ffe070'), belly=C('e8f4ff'), accent=C('4a98e0'), accent2=C('ff9a30'), accent3=C('a8bcd8'),
         stats=(45, 50, 45, 65), evo=['rainwing']),
    dict(key='rainwing', name='Rainwing', type='water', plan='custom', size=1, stage=2,
         f=dict(), body=C('3a5a8a'), belly=C('e8f2ff'), accent=C('4aa8f0'), accent2=C('3a3a48'),
         stats=(60, 70, 60, 85), evo=['monsoar']),
    dict(key='monsoar', name='Monsoar', type='water', plan='custom', size=3, stage=3,
         f=dict(), body=C('2e4a78'), belly=C('f0f4fa'), accent=C('5a6a84'), accent2=C('ffd040'),
         stats=(80, 95, 75, 110), evo=[]),
    dict(key='rivetpup', name='Rivetpup', type='metal', plan='custom', size=0, stage=1,
         f=dict(), body=C('a0a8b8'), belly=C('d8dce8'), accent=C('e0a030'), accent3=C('505868'),
         stats=(50, 55, 65, 50), evo=['bolthound']),
    dict(key='bolthound', name='Bolthound', type='metal', plan='custom', size=1, stage=2,
         f=dict(), body=C('8890a4'), belly=C('d0d4e0'), accent=C('f0b030'), accent3=C('444c5c'),
         stats=(65, 75, 85, 65), evo=['titanhound']),
    dict(key='titanhound', name='Titanhound', type='metal', plan='custom', size=3, stage=3,
         f=dict(), body=C('6e7890'), belly=C('c4ccdc'), accent=C('ffc030'), accent2=C('ff5040'), accent3=C('3a4054'),
         stats=(85, 100, 115, 75), evo=[]),
]

# ---------------- Wave 3: 24 new lines (appended; see the Puzdex for their order)
def _L(key, name, typ, size, stage, stats, evo, body, belly=None, accent=None, accent2=None, accent3=None):
    d = dict(key=key, name=name, type=typ, plan='custom', size=size, stage=stage, f=dict(),
             body=C(body), stats=stats, evo=evo)
    for k, v in (('belly', belly), ('accent', accent), ('accent2', accent2), ('accent3', accent3)):
        if v:
            d[k] = C(v)
    return d


ROSTER += [
    # grass
    _L('petalis', 'Petalis', 'grass', 0, 1, (45, 60, 40, 60), ['mantibloom'], '8ad060', 'e8f8c0', 'ff80b0', 'fff0a0', '3a6a2a'),
    _L('mantibloom', 'Mantibloom', 'grass', 1, 2, (60, 80, 55, 75), ['orchimantis'], '6ab848', 'e0f4b0', 'ff6aa8', 'fff0a0', '2e5a24'),
    _L('orchimantis', 'Orchimantis', 'grass', 3, 3, (75, 110, 65, 100), [], '4a9a3e', 'f4e0f0', 'e858a0', 'ffe070', '264a20'),
    _L('pitchling', 'Pitchling', 'grass', 0, 1, (60, 50, 55, 35), ['nepentrap'], '7ab850', 'f0e8b0', 'c84060', 'ffe070', '5a2a30'),
    _L('nepentrap', 'Nepentrap', 'grass', 2, 2, (90, 85, 85, 55), [], '5a9a40', 'e8e0a0', 'b83050', 'ffe070', '4a1a28'),
    # fire
    _L('kilnmole', 'Kilnmole', 'fire', 0, 1, (55, 60, 55, 35), ['forgemaw'], 'a86a4a', 'f0d0a8', 'ff6a20', 'ffd040', '4a3028'),
    _L('forgemaw', 'Forgemaw', 'fire', 2, 2, (85, 100, 90, 45), [], '7a5a50', 'e0c0a0', 'ff5a18', 'ffe060', '3a2a28'),
    _L('coalpillar', 'Coalpillar', 'fire', 0, 1, (55, 50, 55, 40), ['ashcoon'], '4a4450', 'c8b8b0', 'ff7020', 'ffd040'),
    _L('ashcoon', 'Ashcoon', 'fire', 1, 2, (65, 55, 90, 30), ['cindermoth'], '8a8088', 'd8d0cc', 'ff6020', 'ffc840', '4a4048'),
    _L('cindermoth', 'Cindermoth', 'fire', 3, 3, (75, 95, 65, 110), [], '5a4a50', 'f0d8c0', 'ff6a18', 'ffd848', '2e2428'),
    # water
    _L('ripplet', 'Ripplet', 'water', 0, 1, (45, 55, 45, 60), ['seahorne'], '5ab8e8', 'e0f8ff', 'ffd060', '2a78c0'),
    _L('seahorne', 'Seahorne', 'water', 1, 2, (60, 80, 65, 70), ['hippocampa'], '3a98d8', 'd8f0ff', 'f0e0a0', '2060a8'),
    _L('hippocampa', 'Hippocampa', 'water', 3, 3, (80, 100, 80, 95), [], '2a78c8', 'e8f6ff', '60e0d0', 'fff4c0', '183c78'),
    _L('axolittle', 'Axolittle', 'water', 0, 1, (65, 45, 50, 45), ['frillotl'], 'ffb0c8', 'fff0f4', 'e83a6a', '7ad0e8', '6a3048'),
    _L('frillotl', 'Frillotl', 'water', 1, 2, (80, 60, 65, 55), ['gillamander'], '8ac8e8', 'f0f8ff', 'ff6a98', '4a98d0', '2a4a68'),
    _L('gillamander', 'Gillamander', 'water', 3, 3, (105, 80, 85, 70), [], '4a8ac8', 'e0f0ff', 'ff5a90', 'ffe070', '1e3a60'),
    # lightning
    _L('kiteling', 'Kiteling', 'lightning', 0, 1, (40, 60, 40, 75), ['stormkite'], 'ffe050', 'fff8d8', '4a78d8', 'ff6a4a', '3a3a58'),
    _L('stormkite', 'Stormkite', 'lightning', 2, 2, (65, 95, 60, 110), [], 'f0c838', 'fff4d0', '3a5ac0', 'fff8a0', '2a2a48'),
    _L('coilin', 'Coilin', 'lightning', 0, 1, (50, 55, 65, 35), ['sparkolin'], 'c88a4a', 'f0e0c0', 'ffe040', 'b0c8e0', '4a3020'),
    _L('sparkolin', 'Sparkolin', 'lightning', 1, 2, (65, 75, 85, 45), ['dynamangle'], 'b07a40', 'f0dcb8', 'ffe040', 'fff8b0', '3e2818'),
    _L('dynamangle', 'Dynamangle', 'lightning', 3, 3, (80, 105, 105, 55), [], '8a6a4a', 'e8d4b0', 'ffd830', '80e0ff', '30241a'),
    # psychic
    _L('tempurtle', 'Tempurtle', 'psychic', 0, 1, (60, 40, 65, 30), ['clocktoise'], '9ad0a0', 'f0f0d8', 'c080e0', 'ffd860', '3a4a5a'),
    _L('clocktoise', 'Clocktoise', 'psychic', 1, 2, (80, 55, 90, 35), ['chronoise'], '78b890', 'f0ecd0', 'a868d8', 'ffd050', '2e3e50'),
    _L('chronoise', 'Chronoise', 'psychic', 3, 3, (110, 75, 115, 40), [], '5a9a80', 'f4f0dc', '8a50c8', 'ffd040', '263040'),
    _L('prismite', 'Prismite', 'psychic', 0, 1, (40, 60, 45, 65), ['facetar'], 'd8a0f0', 'fff0ff', '60d0f0', 'ffe070', '5a3a80'),
    _L('facetar', 'Facetar', 'psychic', 1, 2, (55, 80, 60, 85), ['kaleidra'], 'b878e8', 'f8e8ff', '50c8f0', 'ffd850', '48307a'),
    _L('kaleidra', 'Kaleidra', 'psychic', 3, 3, (70, 110, 70, 105), [], '9058d0', 'ffe8a0', '40c0e8', 'ff5890', '2a1a50'),
    # fighting
    _L('stiltling', 'Stiltling', 'fighting', 0, 1, (45, 60, 40, 60), ['herondo'], 'f0f0f4', 'fff8e0', 'e04848', 'ffb040', '4a4a60'),
    _L('herondo', 'Herondo', 'fighting', 1, 2, (60, 85, 55, 80), ['kranemaster'], 'e0e4f0', 'fff4e0', 'd83838', 'ffa830', '3a3a54'),
    _L('kranemaster', 'Kranemaster', 'fighting', 3, 3, (75, 115, 70, 100), [], 'd4d8e8', 'fff0d8', 'c82830', 'ffc040', '2a2a44'),
    _L('tuskle', 'Tuskle', 'fighting', 0, 1, (70, 55, 55, 25), ['walrumo'], 'b08a78', 'e8d4c4', 'e04040', 'fff8e8', '4a3830'),
    _L('walrumo', 'Walrumo', 'fighting', 2, 2, (115, 95, 90, 30), [], '8a6a5a', 'dcc4b0', 'd83030', 'fff4e0', '3a2820'),
    # darkness
    _L('gloomcaw', 'Gloomcaw', 'darkness', 0, 1, (45, 60, 40, 70), ['ravenshroud'], '3a3a54', '8a8aa8', 'ffd040', 'a070e0'),
    _L('ravenshroud', 'Ravenshroud', 'darkness', 2, 2, (70, 95, 60, 105), [], '2a2a44', '6a6a90', 'ffc830', '9a60e0', 'c8c8e0'),
    _L('maskling', 'Maskling', 'darkness', 0, 1, (45, 60, 50, 55), ['mimeshade'], '4a3a60', 'f4f0e8', 'e04860', 'ffd050'),
    _L('mimeshade', 'Mimeshade', 'darkness', 1, 2, (60, 80, 65, 70), ['mummerdusk'], '3a2e54', 'f4f0e8', 'd83a58', 'ffd050', '8a70c0'),
    _L('mummerdusk', 'Mummerdusk', 'darkness', 3, 3, (80, 105, 85, 85), [], '2e2448', 'f4f0e8', 'c82e50', 'ffd040', '7a5ab8'),
    _L('nightgrotte', 'Nightgrotte', 'darkness', 2, 1, (80, 90, 100, 40), [], '5a5a70', 'a0a0b8', '8a50d0', 'ff5050', '2e2e40'),
    # metal
    _L('craneling', 'Craneling', 'metal', 0, 1, (55, 55, 55, 40), ['girdaffe'], 'f0c040', 'fff0b0', '5a6070', 'a8b0c0', '3a3a44'),
    _L('girdaffe', 'Girdaffe', 'metal', 1, 2, (70, 75, 80, 50), ['gantrex'], 'e8b030', 'fff0b0', '505868', 'a8b0c0', '33333e'),
    _L('gantrex', 'Gantrex', 'metal', 3, 3, (90, 105, 105, 55), [], 'e0a020', 'ffe8a0', '485060', 'b0b8c8', '2a2a34'),
    _L('quillnick', 'Quillnick', 'metal', 0, 1, (50, 60, 60, 45), ['bladeback'], 'a07a60', 'e8d4c0', 'b8c0d0', 'f0f4ff', '4a3a30'),
    _L('bladeback', 'Bladeback', 'metal', 2, 2, (75, 95, 100, 55), [], '806050', 'dcc4b0', 'a8b4c8', 'f0f4ff', '3a2c24'),
    # fairy
    _L('foalight', 'Foalight', 'fairy', 0, 1, (50, 50, 45, 60), ['pegasyl'], 'fff0f4', 'ffffff', 'ffb0d8', 'b0d8ff', 'a878b0'),
    _L('pegasyl', 'Pegasyl', 'fairy', 1, 2, (65, 70, 60, 80), ['celestallion'], 'f8f0ff', 'ffffff', 'ff98d0', '98c8ff', '8a68a8'),
    _L('celestallion', 'Celestallion', 'fairy', 3, 3, (90, 95, 75, 105), [], 'f4f0ff', 'ffffff', 'ff80c0', 'ffd860', '6a58a0'),
    _L('fawnlet', 'Fawnlet', 'fairy', 0, 1, (55, 50, 50, 55), ['duskhart'], 'd8a080', 'fff0e0', 'ffb0d0', 'fff4c0', '5a3a30'),
    _L('duskhart', 'Duskhart', 'fairy', 1, 2, (70, 70, 70, 70), ['lunastag'], 'a08ab8', 'f4ecff', 'ff98c8', 'fff0b0', '483a60'),
    _L('lunastag', 'Lunastag', 'fairy', 3, 3, (95, 90, 90, 85), [], '7a70b0', 'f0ecff', 'ff88c0', 'fff4c0', '342a58'),
    # dragon
    _L('hoardling', 'Hoardling', 'dragon', 0, 1, (55, 60, 50, 45), ['goldwyrm'], '58a878', 'e0f0c8', 'ffd040', 'fff4a0', '2a4a38'),
    _L('goldwyrm', 'Goldwyrm', 'dragon', 2, 2, (90, 100, 90, 50), [], '3e8a62', 'f0e8b0', 'ffc830', 'fff8b0', '1e3a2a'),
    _L('carapling', 'Carapling', 'dragon', 0, 1, (60, 50, 70, 25), ['tortarrak'], '8a9a5a', 'e8e0b8', 'c86a3a', 'f0e8d0', '3a4028'),
    _L('tortarrak', 'Tortarrak', 'dragon', 2, 2, (110, 85, 120, 20), [], '6a7a48', 'e0d8a8', 'b85a30', 'f0e8d0', '2e3420'),
    _L('cometling', 'Cometling', 'dragon', 0, 1, (45, 60, 45, 60), ['meteorake'], '4a5ab0', 'd8e0ff', 'ff8a30', 'fff070', '1e2458'),
    _L('meteorake', 'Meteorake', 'dragon', 1, 2, (60, 85, 60, 80), ['astrawyrm'], '4a5ab8', 'd0d8ff', 'ff7020', 'fff070', '2a2e70'),
    _L('astrawyrm', 'Astrawyrm', 'dragon', 3, 3, (80, 120, 75, 100), [], '4a58c0', 'c8d0ff', 'ff6018', 'fff4a0', '30307a'),
    # colorless
    _L('capyrest', 'Capyrest', 'colorless', 0, 1, (70, 45, 50, 40), ['capybaron'], 'b08860', 'e8d4b8', 'ff9a40', '6ab850', '4a3424'),
    _L('capybaron', 'Capybaron', 'colorless', 2, 2, (110, 75, 85, 50), [], '9a7450', 'e0c8a8', 'ffa040', 'e05040', '3e2a1c'),
    _L('blankeleon', 'Blankeleon', 'colorless', 0, 1, (50, 55, 50, 55), ['chromeleon'], 'e0e4ec', 'ffffff', 'a0a8c0', 'ff80b0', '50586c'),
    _L('chromeleon', 'Chromeleon', 'colorless', 2, 2, (75, 90, 75, 85), [], 'd0d8e8', 'ffffff', '60c8e8', 'ff70a8', '3a4258'),
    # metal, single stage: the wind-up gift
    _L('wrapsody', 'Wrapsody', 'metal', 2, 3, (80, 70, 95, 70), [], 'b4c0d4', 'f4f8ff', 'e04858', 'ffd040', '3a4258'),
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
    'shadepup': 'predator', 'sneakat': 'light_fingers',
    'boltnut': 'self_assembly', 'rivetpup': 'loyal_guard', 'clinkbug': 'wind_chime',
    'puffkin': 'healing_light', 'pixibell': 'mischief',
    'wyrmlet': 'storm_wings',
    'chirpin': 'tailwind', 'lumpo': 'dead_weight',
}
LINE_TRAITS.update({
    'petalis': 'bloom_blades', 'pitchling': 'digest',
    'kilnmole': 'tempered', 'coalpillar': 'ember_dust',
    'ripplet': 'riptide', 'axolittle': 'regenerate',
    'kiteling': 'lightning_rod', 'coilin': 'live_wire',
    'tempurtle': 'tortoise_time', 'prismite': 'mirror_mind',
    'stiltling': 'counter_stance', 'tuskle': 'stand_firm',
    'gloomcaw': 'scavenge', 'maskling': 'masquerade', 'nightgrotte': 'petrify',
    'craneling': 'heavy_lift', 'quillnick': 'iron_quills',
    'foalight': 'ascend', 'fawnlet': 'moonlit_grace',
    'hoardling': 'hoard', 'carapling': 'bastion', 'cometling': 'meteor',
    'capyrest': 'good_company', 'blankeleon': 'chromeoflage',
    'wrapsody': 'wind_up_gift',
})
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

LORE.update({
    'petalis': 'Hides among flowers with its petal arms folded, waiting for bugs to land.',
    'mantibloom': 'Its petal scythes are sharp as glass. It bows politely before every strike.',
    'orchimantis': 'Dances through orchards in a blur of pink. Only falling petals mark its path.',
    'pitchling': 'Its lid snaps shut on anything sweet. It burps up a little nectar when full.',
    'nepentrap': 'Can swallow a boulder whole and digest it by morning. It is never picky.',
    'kilnmole': 'Digs warm tunnels under volcanoes. Its claws glow orange after a long dig.',
    'forgemaw': 'Its belly is a furnace. Smiths feed it scrap and collect fine ingots.',
    'coalpillar': 'Munches lumps of coal. Embers drift from its back as it inches along.',
    'ashcoon': 'Sleeps in a crust of hardened ash. It is warm to the touch for weeks.',
    'cindermoth': 'Each beat of its wings scatters glowing dust that lingers in the air.',
    'ripplet': 'Bobs in tide pools with its tail curled around kelp. It loves to be rocked.',
    'seahorne': 'Charges through waves horn first. Sailors take its wake as a good omen.',
    'hippocampa': 'Gallops across the open sea. Its fins leave a trail of rolling surf.',
    'axolittle': 'Always smiling. It can regrow a lost tail in a single night of rest.',
    'frillotl': 'Its frilled gills flutter when it is happy, which is almost always.',
    'gillamander': 'Guards deep lakes from the shallows. No wound keeps it down for long.',
    'kiteling': 'Flies on stormy winds tethered by its own tail. It loves a thunderclap.',
    'stormkite': 'Soars in the eye of storms. Lightning bends toward it and feeds it power.',
    'coilin': 'Rolls up into a coil when startled. Sparks jump between its scales.',
    'sparkolin': 'Its copper scales hum with current. It crackles loudly when cornered.',
    'dynamangle': 'Spins up like a dynamo before it strikes. Its scales throw blue sparks.',
    'tempurtle': 'Moves so slowly that time seems to slow down around it, too.',
    'clocktoise': 'Its shell ticks softly like a clock. It is never late, and never early.',
    'chronoise': 'Carries a sundial on its back. Foes swear the seconds drag near it.',
    'prismite': 'A living crystal that splits light into rainbows. It sparkles when it hums.',
    'facetar': 'Its facets reflect whatever it faces. Foes see their own moves coming back.',
    'kaleidra': 'A star of living glass. Its eye shifts colour like a cathedral window.',
    'stiltling': 'Practises one-legged stances in the shallows all day without wobbling.',
    'herondo': 'Waits perfectly still for an opening, then strikes faster than a blink.',
    'kranemaster': 'A master of patient guard. It turns every blow it takes into a counter.',
    'tuskle': 'Bellyflops into icy water for fun. Its tiny tusks are still growing.',
    'walrumo': 'Plants itself on the ice and will not budge. Waves break around it.',
    'gloomcaw': 'Collects bits of rubble and shiny scraps. It caws at its own reflection.',
    'ravenshroud': 'Its cloak of feathers swallows light. It picks battlefields clean.',
    'maskling': 'Never shows its real face. It changes masks to match its mood.',
    'mimeshade': 'Copies the manner of its foe so well that their own tricks fall flat.',
    'mummerdusk': 'Leads a silent troupe at twilight. Its masks hide a thousand faces.',
    'nightgrotte': 'Perches on old towers as a statue by day. At night, it stirs.',
    'craneling': 'Lifts pebbles with its little hook neck. It is proud of every one.',
    'girdaffe': 'Its long girder neck can reach rooftops. It helps build towns.',
    'gantrex': 'Hoists boulders like toys. Whole bridges have been built on its back.',
    'quillnick': 'Its quills are thin steel needles. It rattles them to warn off foes.',
    'bladeback': 'Rolls into a ball of blades. Anything that strikes it gets cut.',
    'foalight': 'Born on a moonbeam. Its tiny wings are still too weak to fly far.',
    'pegasyl': 'Gallops across clouds at dawn. Its hooves leave sparkles behind.',
    'celestallion': 'Rides the starlight between worlds. None can touch it as it lands.',
    'fawnlet': 'Prances in moonlit glades. Flowers open wherever it steps.',
    'duskhart': 'Appears only at twilight. Its antlers glow with a soft silver light.',
    'lunastag': 'Its moon-crowned antlers heal all who rest beneath them.',
    'hoardling': 'Sleeps on a pile of coins and buttons. It counts them every morning.',
    'goldwyrm': 'Coiled around its treasure, it grows mightier with every gem it keeps.',
    'carapling': 'Hides in its craggy shell when scared. The shell grows with every hit.',
    'tortarrak': 'A walking fortress. Armies have broken against its rocky shell.',
    'cometling': 'Fell from the sky as a glowing pebble. Its tail still smoulders.',
    'meteorake': 'Streaks across the night like a falling star, trailing fire.',
    'astrawyrm': 'Crashes down from the stars with the force of a meteor storm.',
    'capyrest': 'So calm that birds nap on its head. Everyone feels at ease nearby.',
    'capybaron': 'Wherever it soaks, a crowd gathers. Its hot spring heals all guests.',
    'blankeleon': 'A blank canvas of a lizard. It takes on the colours around it.',
    'chromeleon': 'Shifts its colours to match its foe, leaving no weak spot to strike.',
    'wrapsody': 'A music box that walks on clockwork feet. The longer it plays, the bigger its gift.',
})

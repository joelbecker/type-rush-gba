# Puzmon sprite style guide

How creature ("mon") sprites should look, and how to check one before it ships. It applies to
new creatures and to redesigns of existing ones.

The short version: **every evolution line is one strong idea, told through its silhouette.** A
recolour of another creature's shape is never a design. Balance the "aww" with the "awe": first
stages can be cute, final forms should make the player a little impressed, or a little afraid.

## 1. The canvas and how sprites are made

Sprites are generated in code, not drawn in an editor:

- `tools/roster.py` describes each species: name, type, body `plan`, `size`, feature flags `f`
  and its colours.
- `tools/art_creatures.py` draws it: a body plan (`quad`, `biped`, `blob`, `floater`, `bird`,
  `bug`, `serpent`) plus feature helpers. Then it shades the result (lit top-left, dark
  bottom-right) and outlines it automatically.
- `tools/art_custom.py` holds bespoke draw functions. A species with `plan='custom'` is drawn by
  the function registered for its key with `@design('<key>')`, using the canvas primitives and
  helpers (`oval`, `ring`, `blade`, `tube`, `fleece`, ...). Most redesigned lines live here; new
  lines with a distinctive shape should too.
- `python3 tools/gen_assets.py` writes `graphics/cr_<key>.bmp` and `include/gen_roster.h`.
- `python3 tools/sprite_sheet.py` writes a contact sheet of the whole roster to
  `logs/sprite_sheet.png`. Add `--only key,key` to show just some lines.

Fixed constraints:

| | |
|---|---|
| Canvas | 32 x 32 art pixels, doubled to a 64 x 64 sprite. Design at 32 x 32: every "pixel" you place is one art pixel. |
| Ground line | Feet rest on y = 30. Floaters hover (the plan draws a shadow on the ground). |
| Facing | Toward the left (the enemy side). The player's creature is the same art flipped, so nothing may depend on facing (no text, no one-sided markings that must read a certain way). |
| Colours | At most 15 per sprite, including outline, the shades of each role, black, white and shadow. The palette roles are `body`, `belly`, `accent`, `accent2`, `accent3`, `black`, `white`, `mouth`; `body` and `accent` get a light and a dark shade automatically (`body_d`, `accent_l`, ... can also be drawn directly). `accent3` is an unshaded deep colour for seams, folds, pincer gaps and the like; it defaults to a dark `accent`. Pixels of one role merge into one shape: separate overlapping parts with a different role or a dark line. |
| Frames | Two: the pose and a breathing frame (everything above the feet drops one pixel). Thin parts that float free of the body will jitter; attach them or accept it. |
| Sizes on screen | 64 x 64 in battle; **32 x 32 on the party and VS screens** (half size). A design must read at both. |
| Save data | Species ids are `ROSTER` indices, saved in the Puzdex. Redesigns change art only: never reorder, remove or re-key entries. New species go at the end. |

**Body plans are a starting point, not a template.** The plans exist so a simple creature takes
ten lines of data. When a concept needs a shape a plan cannot make, write the shape: add a
feature, give the plan a variant, or write a draw function for that one line. A wrong shape
with the right colours is the failure this guide exists to stop.

## 2. Principles

### 2.1 One idea per line, carried by the silhouette
Before drawing, write the line's idea as one sentence that fuses a creature with its type, such
as *"a lantern whose flame is alive"*, *"a ram whose fleece is a thundercloud"* or *"a seraph
made of light and wings"*. "An orange ghost", "a blue blob with spikes" or "a dog, but metal"
are not ideas: they are colours on a shape.

Then make the idea visible in the outline alone. **Black-fill test:** fill the sprite with one
colour. You should still be able to tell what it is, and tell it apart from every other line.

### 2.2 No recolours, no shared silhouettes
Two lines must never share a silhouette, even across types. A palette swap of another line, or
of another stage in another line, does not count as a new design. When two lines use the same
plan, they must differ in posture, proportions and a large feature (wings, a shell, a mane, a
lantern cage, a coil), not in colour or one small flag.

### 2.3 Type through shape, not only colour
Colour is the last place a type shows, not the first. Fire is flame tongues, embers, wicks and
soot. Water is fins, droplet shapes, ripples and gloss. Metal is plates, rivets, seams and hard
angles. And so on (see section 3). A creature with the type colours and no type shapes is
unfinished.

### 2.4 No new blobs without approval
A round body with a face is the easiest shape to make and the hardest to tell apart, and the
roster already leans on it. **Do not add a new blob design, or turn an existing design into one,
without the project owner's explicit approval.** The existing round designs (Lumpo, the Puddlet
line, Glimmerpuff, Wispy) stay as they are; they are not a licence for more. If a
creature's idea keeps collapsing into a round body with a face, the idea needs more work: find
the animal, object or myth underneath and draw that.

### 2.5 Aww and awe: how a line grows
- **Stage 1: aww.** Big head, big eyes, short limbs, a simple outline, one signature feature
  in its smallest form (a bud, a spark, a single wing). Approachable, a little silly.
- **Stage 2: personality.** Proportions stretch (longer limbs, smaller head relative to the
  body). The signature feature grows and a second feature arrives. This is the awkward,
  confident teenager.
- **Stage 3: awe.** A new posture or silhouette, not just a bigger stage 2. The signature
  feature becomes the dominant shape (a full mane of fire, six wings, a crown, a cloud of
  storm). Smaller eyes relative to the head, a calm or fierce expression, symmetry or a
  dramatic pose. Fills more of the canvas (roughly 26–30 pixels tall or wide).
- **Single-stage creatures** are complete designs, pitched at stage 2 or 3. They are not
  unevolved stubs.

Every stage must still be visibly the same line: keep the signature feature, the main colours
and the face shape consistent as everything else grows.

### 2.6 A focal point
Each design has one place the eye goes first, usually the face or the signature feature, marked
by the highest contrast and the `accent2` colour: a gem, a glowing eye, a flame core, a golden
belt. Omniscle's single eye in a dark body ringed with gold, and Champaroo's red gloves, headband
and gold belt, are the model: clear, specific, memorable.

### 2.7 Pose and personality
A creature should be doing something that tells you who it is: Champaroo punching the air,
a hound mid-stride, a lantern swinging from its own handle. Front-facing and standing still is
fine for stage 1 and for regal final forms; most others benefit from a tilt, a raised limb or a
lean. Props are welcome when they are part of the idea (a belt, a stolen trinket, a candle
stub).

### 2.8 Faces
- Eyes on the upper half of the head; the default two-pixel eyes for small creatures, three
  for large ones.
- Expression follows the stage: open and curious early, determined or serene late.
- Not every creature needs a face front and centre. A seraph's face can be a small glow within
  its wings, and a lantern's eyes can sit inside its flame. A missing or hidden face is often
  where the awe comes from.

### 2.9 Colour
- One main hue (`body`), one contrasting `accent` and one bright `accent2` for the focal
  point. The automatic shades do the rest.
- Readable on the dark battle backdrop: avoid outlines that vanish against navy (very dark
  blues and purples need a lighter rim or accent).
- Lines of the same type should not all share one hue. Two fire lines can be ember-red and
  wax-cream-with-gold.
- Pastels are allowed, but pair them with a deep or metallic accent so the design has weight.

### 2.10 Original designs only
Draw on animals, objects, folklore and mythology, never on another game's creatures. A
"celestial stag", a "winged horse" or a "knight hound" are fair game. A sprite that reads as a
specific existing monster from another series is not. If a design reminds a reviewer of a
well-known creature, change its silhouette until it doesn't.

## 3. Type design language

| Type | Shapes and motifs | Mood |
|---|---|---|
| Grass | Leaves, buds, bark, roots, vines, moss, flowers that open as the line evolves | Patient, growing, ancient |
| Fire | Flame tongues, embers, wax and wicks, soot, glowing cores, heat shimmer | Restless, proud |
| Water | Fins, droplets, gloss highlights, ripples, shells, webbed feet, rain | Fluid, playful to mighty |
| Lightning | Zigzags, sparks, coils, insulators, storm clouds, bristling fur | Jittery, explosive |
| Psychic | Eyes, orbs, halos of sparkles, floating parts, symmetry, tendrils | Uncanny, knowing |
| Fighting | Fists, wraps, belts, headbands, stances, muscle, scars | Disciplined, bold |
| Darkness | Masks, crescents, long shadows, glinting eyes, sharp tails, smoke | Sly, nocturnal |
| Metal | Plates, rivets, seams, gears, bolts, visors, hard angles, chrome highlights | Sturdy, loyal, mechanical |
| Fairy | See below | Mystical, gracious |
| Dragon | Horns, crests, scales, wings with membranes, long necks and tails, gems | Ancient, imperious |
| Colorless | Everyday animals pushed to an extreme: wind, sleep, song, sheer size | Grounded, characterful |

### Fairy: from puffballs to myth
Fairy is the type that drifted furthest into "cute pink blob". Its direction is **mystical and
mythological: the fae, the celestial, the sacred animal.** Think of seraphim and their many
wings, sacred stags crowned with antlers, winged horses, knightly beasts, wisps and bell-flower
fae. Fairy creatures should feel old, a little otherworldly, and worth bowing to.

- **Shapes:** wings in pairs or tiers, halos and rings, antlers and long horns, flowing manes
  and tails, robes or mantles of fur or petal, crowns, bells, stars, crescents.
- **Postures:** upright, symmetrical, poised; hovering above the ground; heraldic profiles.
- **Colours:** white, ivory and pale gold with one deep accent (rose, violet, teal or night
  blue) so they don't wash out. Avoid all-pink.
- **Aww and awe:** a fairy stage 1 can be a tiny sprite or a seed of light, but its final form
  should be the most graceful and imposing creature in the line. Sparkles are seasoning, not a
  design.
- **Type symbol:** a cluster of three four-point magic sparkles. It bridges the two
  sides of the type: cute enough for a puffball, mystical enough for a seraph.

## 4. Approved reference designs

The project owner has approved these. Don't change them without being asked, and study them
before designing something new:

- **Omniscle and the Mindlet line**: one huge focal point (the eye) and a crown of shapes.
- **The Champaroo line**: a real animal with a clear personality and a type prop (gloves).
- **Wyrmlet, Drakewing and Skyrex**: a line that grows from L-shaped hatchling to winged tyrant.
  (Drakewing was redrawn from scratch as a gliding wyvern; the serpent plan scales up badly.)
- **Boltnut, Gearhulk and Ironclad**: metal shown by plates, bolts and mass.
- **The Puddlet line, the Embit line and Sneakat**.
- **Glimmerpuff**.

### Redesigned lines and their ideas

| Line | Idea |
|---|---|
| Puffkin > Pixibell > Seraphluff | A dandelion seed-sprite, then a bell-flower fae, then a six-winged seraph with a halo. |
| Wickit > Lanternix > Pyrowisp | A living candle, then a flame caught in a lantern, then the crowned wisp king. |
| Ashpup > Blazehound | An ash-grey sighthound pup, then a greyhound galloping with a mane of flame. |
| Shadepup > Nightfang > Eclipsor | A big-eared wolf pup, then a prowling wolf with hackles, then a wolf that howls the moon into eclipse. |
| Rivetpup > Bolthound > Titanhound | A scrap bulldog, then a spined guard dog, then an armoured war mastiff. |
| Vinelet > Creepvine > Verdanaga | An S-curved vine snake, then a vine coiled up a stake, then a rearing serpent with a hood of leaves and blossoms. |
| Sproutle > Bloomback > Thornoak | A baby sloth with a sprout, then a sloth with a garden on its back, then a standing ground sloth with branches and a nest. |
| Drizzlet > Rainwing > Monsoar | A duckling in a rain cap, then a petrel on the waves, then a storm albatross over the clouds. |
| Sparkfuzz > Stormwool | A static lamb, then a ram with a thundercloud fleece and lightning horns. |
| Pebbit > Boulderon | A pebble boxer, then a knuckle-walking boulder golem. |
| Phantorb | A ghost trapped in a crystal ball. |
| Shellby > Krakshell | A hermit crab in a spiral shell, then a giant crab wearing a coral reef. |
| Clinkbug | A beetle that hangs wind chimes from its hooked horn. |

### The third wave (24 lines)

| Line | Idea |
|---|---|
| Petalis > Mantibloom > Orchimantis | An orchid mantis: folded petal arms, then raised petal scythes, then wings that open into a flower. |
| Pitchling > Nepentrap | A pitcher plant on leaf feet, then a pitcher whose lid opens like a jaw. |
| Kilnmole > Forgemaw | A mole with a brick kiln on its back, then a badger-mole with a furnace belly and chimneys. |
| Coalpillar > Ashcoon > Cindermoth | A caterpillar of coal lumps, an ash cocoon glowing through its cracks, a moth with ember eyespots. |
| Ripplet > Seahorne > Hippocampa | A sea horse, then one with a spiral horn, then a sea steed riding a wave. |
| Axolittle > Frillotl > Gillamander | An axolotl whose gills grow into a frilled ruff, then a coral crown. |
| Kiteling > Stormkite | A diamond kite come alive, then a delta kite-bird with a lightning-rod crest. |
| Coilin > Sparkolin > Dynamangle | A copper pangolin with a wire-spring tail that ends rolled into a dynamo wheel. |
| Tempurtle > Clocktoise > Chronoise | A tortoise with a clock face, a clock tower, then a sundial inside a ring of hours. |
| Prismite > Facetar > Kaleidra | A crystal, a hexagonal mirror, then a five-point star of stained glass with a rose-window eye. |
| Stiltling > Herondo > Kranemaster | A heron chick in a headband, a heron in guard, a crane stance with wings flung high. |
| Tuskle > Walrumo | A walrus pup wrestler, then a sumo walrus in its ring stance. |
| Gloomcaw > Ravenshroud | A crow chick with a coin, then a raven cloaked in its own feathers. |
| Maskling > Mimeshade > Mummerdusk | A masked imp, a shadow mime with two masks, the cloaked leader of a ring of masks. |
| Nightgrotte | A stone gargoyle crouched on its pillar. |
| Craneling > Girdaffe > Gantrex | A construction calf, a giraffe with a girder neck, a tracked crane-saurian. |
| Quillnick > Bladeback | A hedgehog of steel needles, then a porcupine with a crest of sword blades. |
| Foalight > Pegasyl > Celestallion | A winged foal, a pegasus on a cloud, a rearing six-winged stallion with a halo. |
| Fawnlet > Duskhart > Lunastag | A fawn, a deer with glowing antlers, a stag whose antlers cradle the moon. |
| Hoardling > Goldwyrm | A dragon asleep on coins, then a dragon sprawled over its hoard. |
| Carapling > Tortarrak | A hatchling in a rock shell, then a dragon-tortoise carrying a fortress. |
| Cometling > Meteorake > Astrawyrm | A tumbling comet dragon, a diving dragon trailing fire, a starry dragon landing in a crater. |
| Capyrest > Capybaron | A calm capybara with an orange on its head, then one soaking in its own hot spring. |
| Blankeleon > Chromeleon | A blank white chameleon, then one banded in colours that shift to match its foe. |
| Wrapsody | A clockwork music box wrapped as a present: a tin head on a spring, a ribbon bow and a gold wind-up key. |

## 5. Checklist before committing a sprite

1. The line's idea fits in one sentence and fuses a creature with its type.
2. The black-fill test passes, and no other line has the same silhouette (check the contact
   sheet: `python3 tools/sprite_sheet.py`).
3. It reads at half size (the small copy on the contact sheet).
4. The type shows through shapes, not only colour.
5. The stages grow as in 2.5, and stage 3 has a new silhouette, not a bigger stage 2.
6. One focal point, marked with `accent2` and the highest contrast.
7. At most 15 colours (`gen_assets.py` asserts this), nothing important lost in the breathing
   frame, nothing that only works facing one way.
8. It looks like nothing from another game.
9. Species keys and roster order are unchanged (save compatibility).
10. It is not a new blob, unless the project owner approved one.

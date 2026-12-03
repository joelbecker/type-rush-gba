
@{{BLOCK(emb_psychic_bn_gfx)

@=======================================================================
@
@	emb_psychic_bn_gfx, 16x16@4, 
@	+ palette 16 entries, not compressed
@	+ 4 tiles Metatiled by 2x2 not compressed
@	Total size: 32 + 128 = 160
@
@	Time-stamp: 2026-12-03, 12:02:47
@	Exported by Cearn's GBA Image Transmogrifier, v0.9.2
@	( http://www.coranac.com/projects/#grit )
@
@=======================================================================

	.section .rodata
	.align	2
	.global emb_psychic_bn_gfxTiles		@ 128 unsigned chars
	.hidden emb_psychic_bn_gfxTiles
emb_psychic_bn_gfxTiles:
	.word 0x00000000,0x00000000,0x00000000,0x11100000,0x33111000,0x11331100,0x31113100,0x33113100
	.word 0x00000000,0x00000000,0x00000000,0x00000111,0x00011133,0x00113311,0x00131113,0x00131133
	.word 0x33113100,0x31113100,0x11331100,0x33111000,0x11100000,0x00000000,0x00000000,0x00000000
	.word 0x00131133,0x00131113,0x00113311,0x00011133,0x00000111,0x00000000,0x00000000,0x00000000

	.section .rodata
	.align	2
	.global emb_psychic_bn_gfxPal		@ 32 unsigned chars
	.hidden emb_psychic_bn_gfxPal
emb_psychic_bn_gfxPal:
	.hword 0x7C1F,0x0000,0x506F,0x7C1A,0x7E3D,0x6454,0x7FFF,0x0000
	.hword 0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000

@}}BLOCK(emb_psychic_bn_gfx)

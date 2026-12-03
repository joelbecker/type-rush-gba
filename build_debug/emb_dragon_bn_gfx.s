
@{{BLOCK(emb_dragon_bn_gfx)

@=======================================================================
@
@	emb_dragon_bn_gfx, 16x16@4, 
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
	.global emb_dragon_bn_gfxTiles		@ 128 unsigned chars
	.hidden emb_dragon_bn_gfxTiles
emb_dragon_bn_gfxTiles:
	.word 0x00000000,0x00000000,0x11011100,0x31113100,0x31133100,0x11331100,0x11331000,0x13311000
	.word 0x00000000,0x00000000,0x00011101,0x00113111,0x00133113,0x00131133,0x00131133,0x00111331
	.word 0x13310000,0x33110000,0x33100000,0x31100000,0x11000000,0x00000000,0x00000000,0x00000000
	.word 0x00011331,0x00013311,0x00013311,0x00013111,0x00011101,0x00000000,0x00000000,0x00000000

	.section .rodata
	.align	2
	.global emb_dragon_bn_gfxPal		@ 32 unsigned chars
	.hidden emb_dragon_bn_gfxPal
emb_dragon_bn_gfxPal:
	.hword 0x7C1F,0x0000,0x14C9,0x2218,0x573C,0x1970,0x7FFF,0x0000
	.hword 0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000

@}}BLOCK(emb_dragon_bn_gfx)

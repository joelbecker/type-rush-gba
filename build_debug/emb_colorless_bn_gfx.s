
@{{BLOCK(emb_colorless_bn_gfx)

@=======================================================================
@
@	emb_colorless_bn_gfx, 16x16@4, 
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
	.global emb_colorless_bn_gfxTiles		@ 128 unsigned chars
	.hidden emb_colorless_bn_gfxTiles
emb_colorless_bn_gfxTiles:
	.word 0x00000000,0x00000000,0x11000000,0x31000000,0x31100000,0x33111100,0x33333100,0x33331100
	.word 0x00000000,0x00000000,0x00000011,0x00000013,0x00000113,0x00111133,0x00133333,0x00113333
	.word 0x33311000,0x33311000,0x13331000,0x11331100,0x01133100,0x00111100,0x00000000,0x00000000
	.word 0x00011333,0x00011333,0x00013331,0x00113311,0x00133110,0x00111100,0x00000000,0x00000000

	.section .rodata
	.align	2
	.global emb_colorless_bn_gfxPal		@ 32 unsigned chars
	.hidden emb_colorless_bn_gfxPal
emb_colorless_bn_gfxPal:
	.hword 0x7C1F,0x0000,0x4E73,0x7FFF,0x7FFF,0x6739,0x7FFF,0x0000
	.hword 0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000

@}}BLOCK(emb_colorless_bn_gfx)

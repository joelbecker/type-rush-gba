
@{{BLOCK(emb_grass_bn_gfx)

@=======================================================================
@
@	emb_grass_bn_gfx, 16x16@4, 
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
	.global emb_grass_bn_gfxTiles		@ 128 unsigned chars
	.hidden emb_grass_bn_gfxTiles
emb_grass_bn_gfxTiles:
	.word 0x00000000,0x00000000,0x00000000,0x10000000,0x11100000,0x33110000,0x33311000,0x13331000
	.word 0x00000000,0x00000000,0x00111110,0x00133311,0x00133333,0x00133313,0x00133331,0x00133333
	.word 0x31331000,0x33131000,0x33311000,0x11131100,0x00113100,0x00011100,0x00000000,0x00000000
	.word 0x00113333,0x00011333,0x00001133,0x00000111,0x00000000,0x00000000,0x00000000,0x00000000

	.section .rodata
	.align	2
	.global emb_grass_bn_gfxPal		@ 32 unsigned chars
	.hidden emb_grass_bn_gfxPal
emb_grass_bn_gfxPal:
	.hword 0x7C1F,0x0000,0x1E25,0x2711,0x5799,0x228B,0x7FFF,0x0000
	.hword 0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000

@}}BLOCK(emb_grass_bn_gfx)

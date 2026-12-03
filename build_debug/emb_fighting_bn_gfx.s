
@{{BLOCK(emb_fighting_bn_gfx)

@=======================================================================
@
@	emb_fighting_bn_gfx, 16x16@4, 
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
	.global emb_fighting_bn_gfxTiles		@ 128 unsigned chars
	.hidden emb_fighting_bn_gfxTiles
emb_fighting_bn_gfxTiles:
	.word 0x00000000,0x00000000,0x00000000,0x11111000,0x31331000,0x31331000,0x31331100,0x33333100
	.word 0x00000000,0x00000000,0x00000000,0x00011111,0x00013313,0x00013313,0x00013313,0x00013333
	.word 0x33113100,0x33133100,0x33331100,0x33311000,0x33310000,0x11110000,0x00000000,0x00000000
	.word 0x00013333,0x00013333,0x00013333,0x00011333,0x00001333,0x00001111,0x00000000,0x00000000

	.section .rodata
	.align	2
	.global emb_fighting_bn_gfxPal		@ 32 unsigned chars
	.hidden emb_fighting_bn_gfxPal
emb_fighting_bn_gfxPal:
	.hword 0x7C1F,0x0000,0x0117,0x09FE,0x4B1F,0x057A,0x7FFF,0x0000
	.hword 0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000

@}}BLOCK(emb_fighting_bn_gfx)

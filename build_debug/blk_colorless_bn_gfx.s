
@{{BLOCK(blk_colorless_bn_gfx)

@=======================================================================
@
@	blk_colorless_bn_gfx, 16x16@4, 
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
	.global blk_colorless_bn_gfxTiles		@ 128 unsigned chars
	.hidden blk_colorless_bn_gfxTiles
blk_colorless_bn_gfxTiles:
	.word 0x22222220,0x44444442,0x33333342,0x13333342,0x13333342,0x11333342,0x11111342,0x11113342
	.word 0x02222222,0x25444444,0x25333333,0x25333331,0x25333331,0x25333311,0x25311111,0x25331111
	.word 0x11133342,0x11133342,0x31113342,0x33113342,0x33311342,0x33333342,0x55555552,0x22222220
	.word 0x25333111,0x25333111,0x25331113,0x25331133,0x25311333,0x25333333,0x25555555,0x02222222

	.section .rodata
	.align	2
	.global blk_colorless_bn_gfxPal		@ 32 unsigned chars
	.hidden blk_colorless_bn_gfxPal
blk_colorless_bn_gfxPal:
	.hword 0x7C1F,0x0000,0x4E73,0x7FFF,0x7FFF,0x6739,0x7FFF,0x0000
	.hword 0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000

@}}BLOCK(blk_colorless_bn_gfx)

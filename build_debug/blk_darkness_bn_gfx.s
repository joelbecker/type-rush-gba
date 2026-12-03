
@{{BLOCK(blk_darkness_bn_gfx)

@=======================================================================
@
@	blk_darkness_bn_gfx, 16x16@4, 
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
	.global blk_darkness_bn_gfxTiles		@ 128 unsigned chars
	.hidden blk_darkness_bn_gfxTiles
blk_darkness_bn_gfxTiles:
	.word 0x22222220,0x44444442,0x33333342,0x11333342,0x11113342,0x31113342,0x33111342,0x33111342
	.word 0x02222222,0x25444444,0x25333333,0x25333311,0x25333333,0x25333333,0x25333333,0x25333333
	.word 0x33111342,0x33111342,0x31113342,0x11113342,0x11333342,0x33333342,0x55555552,0x22222220
	.word 0x25333333,0x25333333,0x25333333,0x25333333,0x25333311,0x25333333,0x25555555,0x02222222

	.section .rodata
	.align	2
	.global blk_darkness_bn_gfxPal		@ 32 unsigned chars
	.hidden blk_darkness_bn_gfxPal
blk_darkness_bn_gfxPal:
	.hword 0x7C1F,0x0000,0x1084,0x318C,0x4A52,0x1CE7,0x7FFF,0x0000
	.hword 0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000

@}}BLOCK(blk_darkness_bn_gfx)

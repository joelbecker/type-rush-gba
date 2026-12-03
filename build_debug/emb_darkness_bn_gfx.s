
@{{BLOCK(emb_darkness_bn_gfx)

@=======================================================================
@
@	emb_darkness_bn_gfx, 16x16@4, 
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
	.global emb_darkness_bn_gfxTiles		@ 128 unsigned chars
	.hidden emb_darkness_bn_gfxTiles
emb_darkness_bn_gfxTiles:
	.word 0x00000000,0x00000000,0x11100000,0x33111000,0x33331000,0x13331100,0x11333100,0x01333100
	.word 0x00000000,0x00000000,0x00000111,0x00000133,0x00000111,0x00000001,0x00000000,0x00000000
	.word 0x01333100,0x11333100,0x13331100,0x33331000,0x33111000,0x11100000,0x00000000,0x00000000
	.word 0x00000000,0x00000000,0x00000001,0x00000111,0x00000133,0x00000111,0x00000000,0x00000000

	.section .rodata
	.align	2
	.global emb_darkness_bn_gfxPal		@ 32 unsigned chars
	.hidden emb_darkness_bn_gfxPal
emb_darkness_bn_gfxPal:
	.hword 0x7C1F,0x0000,0x1084,0x318C,0x4A52,0x1CE7,0x7FFF,0x0000
	.hword 0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000

@}}BLOCK(emb_darkness_bn_gfx)

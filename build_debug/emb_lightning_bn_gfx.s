
@{{BLOCK(emb_lightning_bn_gfx)

@=======================================================================
@
@	emb_lightning_bn_gfx, 16x16@4, 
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
	.global emb_lightning_bn_gfxTiles		@ 128 unsigned chars
	.hidden emb_lightning_bn_gfxTiles
emb_lightning_bn_gfxTiles:
	.word 0x00000000,0x00000000,0x00000000,0x10000000,0x11000000,0x31100000,0x33110000,0x33310000
	.word 0x00000000,0x00000000,0x00011111,0x00013331,0x00011333,0x00001133,0x00011113,0x00013333
	.word 0x11110000,0x10000000,0x11000000,0x31100000,0x13100000,0x11100000,0x00000000,0x00000000
	.word 0x00013311,0x00011331,0x00001133,0x00000113,0x00000011,0x00000000,0x00000000,0x00000000

	.section .rodata
	.align	2
	.global emb_lightning_bn_gfxPal		@ 32 unsigned chars
	.hidden emb_lightning_bn_gfxPal
emb_lightning_bn_gfxPal:
	.hword 0x7C1F,0x0000,0x029C,0x03FF,0x47FF,0x033D,0x7FFF,0x0000
	.hword 0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000

@}}BLOCK(emb_lightning_bn_gfx)

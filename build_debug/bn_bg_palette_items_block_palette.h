#ifndef BN_BG_PALETTE_ITEMS_BLOCK_PALETTE_H
#define BN_BG_PALETTE_ITEMS_BLOCK_PALETTE_H

#include "bn_bg_palette_item.h"

//{{BLOCK(block_palette_bn_gfx)

//======================================================================
//
//	block_palette_bn_gfx, 16x16@8, 
//	+ palette 192 entries, not compressed
//	Total size: 384 = 384
//
//	Exported by Cearn's GBA Image Transmogrifier, v0.9.2
//	( http://www.coranac.com/projects/#grit )
//
//======================================================================

#ifndef GRIT_BLOCK_PALETTE_BN_GFX_H
#define GRIT_BLOCK_PALETTE_BN_GFX_H

#define block_palette_bn_gfxPalLen 384
extern const bn::color block_palette_bn_gfxPal[192];

#endif // GRIT_BLOCK_PALETTE_BN_GFX_H

//}}BLOCK(block_palette_bn_gfx)

namespace bn::bg_palette_items
{
    constexpr inline bg_palette_item block_palette(span<const color>(block_palette_bn_gfxPal, 192), 
            bpp_mode::BPP_4, compression_type::NONE);
}

#endif


#ifndef BN_BG_PALETTE_ITEMS_MAP_PALETTE_H
#define BN_BG_PALETTE_ITEMS_MAP_PALETTE_H

#include "bn_bg_palette_item.h"

//{{BLOCK(map_palette_bn_gfx)

//======================================================================
//
//	map_palette_bn_gfx, 16x8@4, 
//	+ palette 16 entries, not compressed
//	Total size: 32 = 32
//
//	Exported by Cearn's GBA Image Transmogrifier, v0.9.2
//	( http://www.coranac.com/projects/#grit )
//
//======================================================================

#ifndef GRIT_MAP_PALETTE_BN_GFX_H
#define GRIT_MAP_PALETTE_BN_GFX_H

#define map_palette_bn_gfxPalLen 32
extern const bn::color map_palette_bn_gfxPal[16];

#endif // GRIT_MAP_PALETTE_BN_GFX_H

//}}BLOCK(map_palette_bn_gfx)

namespace bn::bg_palette_items
{
    constexpr inline bg_palette_item map_palette(span<const color>(map_palette_bn_gfxPal, 16), 
            bpp_mode::BPP_4, compression_type::NONE);
}

#endif


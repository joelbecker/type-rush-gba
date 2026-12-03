#ifndef BN_REGULAR_BG_ITEMS_BACKDROP_H
#define BN_REGULAR_BG_ITEMS_BACKDROP_H

#include "bn_regular_bg_item.h"

//{{BLOCK(backdrop_bn_gfx)

//======================================================================
//
//	backdrop_bn_gfx, 256x256@4, 
//	+ palette 16 entries, not compressed
//	+ 31 tiles (t|f|p reduced) not compressed
//	+ regular map (flat), not compressed, 32x32 
//	Total size: 32 + 992 + 2048 = 3072
//
//	Exported by Cearn's GBA Image Transmogrifier, v0.9.2
//	( http://www.coranac.com/projects/#grit )
//
//======================================================================

#ifndef GRIT_BACKDROP_BN_GFX_H
#define GRIT_BACKDROP_BN_GFX_H

#define backdrop_bn_gfxTilesLen 992
extern const bn::tile backdrop_bn_gfxTiles[31];

#define backdrop_bn_gfxMapLen 2048
extern const bn::regular_bg_map_cell backdrop_bn_gfxMap[1024];

#define backdrop_bn_gfxPalLen 32
extern const bn::color backdrop_bn_gfxPal[16];

#endif // GRIT_BACKDROP_BN_GFX_H

//}}BLOCK(backdrop_bn_gfx)

namespace bn::regular_bg_items
{
    constexpr inline regular_bg_item backdrop(
            regular_bg_tiles_item(span<const tile>(backdrop_bn_gfxTiles, 31), bpp_mode::BPP_4, compression_type::NONE), 
            bg_palette_item(span<const color>(backdrop_bn_gfxPal, 16), bpp_mode::BPP_4, compression_type::NONE),
            regular_bg_map_item(backdrop_bn_gfxMap[0], size(32, 32), compression_type::NONE, 1, false));
}

#endif


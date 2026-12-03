#ifndef BN_REGULAR_BG_TILES_ITEMS_BLOCK_TILES_H
#define BN_REGULAR_BG_TILES_ITEMS_BLOCK_TILES_H

#include "bn_regular_bg_tiles_item.h"

//{{BLOCK(block_tiles_bn_gfx)

//======================================================================
//
//	block_tiles_bn_gfx, 8x856@4, 
//	+ 107 tiles not compressed
//	Total size: 3424 = 3424
//
//	Exported by Cearn's GBA Image Transmogrifier, v0.9.2
//	( http://www.coranac.com/projects/#grit )
//
//======================================================================

#ifndef GRIT_BLOCK_TILES_BN_GFX_H
#define GRIT_BLOCK_TILES_BN_GFX_H

#define block_tiles_bn_gfxTilesLen 3424
extern const bn::tile block_tiles_bn_gfxTiles[107];

#endif // GRIT_BLOCK_TILES_BN_GFX_H

//}}BLOCK(block_tiles_bn_gfx)

namespace bn::regular_bg_tiles_items
{
    constexpr inline regular_bg_tiles_item block_tiles(
            span<const tile>(block_tiles_bn_gfxTiles, 107), bpp_mode::BPP_4, compression_type::NONE);
}

#endif


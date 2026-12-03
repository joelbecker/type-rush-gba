#ifndef BN_SPRITE_ITEMS_BAR_H
#define BN_SPRITE_ITEMS_BAR_H

#include "bn_sprite_item.h"

//{{BLOCK(bar_bn_gfx)

//======================================================================
//
//	bar_bn_gfx, 8x360@4, 
//	+ palette 16 entries, not compressed
//	+ 45 tiles not compressed
//	Total size: 32 + 1440 = 1472
//
//	Exported by Cearn's GBA Image Transmogrifier, v0.9.2
//	( http://www.coranac.com/projects/#grit )
//
//======================================================================

#ifndef GRIT_BAR_BN_GFX_H
#define GRIT_BAR_BN_GFX_H

#define bar_bn_gfxTilesLen 1440
extern const bn::tile bar_bn_gfxTiles[45];

#define bar_bn_gfxPalLen 32
extern const bn::color bar_bn_gfxPal[16];

#endif // GRIT_BAR_BN_GFX_H

//}}BLOCK(bar_bn_gfx)

namespace bn::sprite_items
{
    constexpr inline sprite_item bar(sprite_shape_size(sprite_shape::SQUARE, sprite_size::SMALL), 
            sprite_tiles_item(span<const tile>(bar_bn_gfxTiles, 45), bpp_mode::BPP_4, compression_type::NONE, 45), 
            sprite_palette_item(span<const color>(bar_bn_gfxPal, 16), bpp_mode::BPP_4, compression_type::NONE));
}

#endif


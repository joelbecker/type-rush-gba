#ifndef BN_SPRITE_ITEMS_ORB_DRAGON_H
#define BN_SPRITE_ITEMS_ORB_DRAGON_H

#include "bn_sprite_item.h"

//{{BLOCK(orb_dragon_bn_gfx)

//======================================================================
//
//	orb_dragon_bn_gfx, 16x96@4, 
//	+ palette 16 entries, not compressed
//	+ 24 tiles Metatiled by 2x2 not compressed
//	Total size: 32 + 768 = 800
//
//	Exported by Cearn's GBA Image Transmogrifier, v0.9.2
//	( http://www.coranac.com/projects/#grit )
//
//======================================================================

#ifndef GRIT_ORB_DRAGON_BN_GFX_H
#define GRIT_ORB_DRAGON_BN_GFX_H

#define orb_dragon_bn_gfxTilesLen 768
extern const bn::tile orb_dragon_bn_gfxTiles[24];

#define orb_dragon_bn_gfxPalLen 32
extern const bn::color orb_dragon_bn_gfxPal[16];

#endif // GRIT_ORB_DRAGON_BN_GFX_H

//}}BLOCK(orb_dragon_bn_gfx)

namespace bn::sprite_items
{
    constexpr inline sprite_item orb_dragon(sprite_shape_size(sprite_shape::SQUARE, sprite_size::NORMAL), 
            sprite_tiles_item(span<const tile>(orb_dragon_bn_gfxTiles, 24), bpp_mode::BPP_4, compression_type::NONE, 6), 
            sprite_palette_item(span<const color>(orb_dragon_bn_gfxPal, 16), bpp_mode::BPP_4, compression_type::NONE));
}

#endif


#ifndef BN_SPRITE_ITEMS_ICONS_H
#define BN_SPRITE_ITEMS_ICONS_H

#include "bn_sprite_item.h"

//{{BLOCK(icons_bn_gfx)

//======================================================================
//
//	icons_bn_gfx, 16x288@4, 
//	+ palette 16 entries, not compressed
//	+ 72 tiles Metatiled by 2x2 not compressed
//	Total size: 32 + 2304 = 2336
//
//	Exported by Cearn's GBA Image Transmogrifier, v0.9.2
//	( http://www.coranac.com/projects/#grit )
//
//======================================================================

#ifndef GRIT_ICONS_BN_GFX_H
#define GRIT_ICONS_BN_GFX_H

#define icons_bn_gfxTilesLen 2304
extern const bn::tile icons_bn_gfxTiles[72];

#define icons_bn_gfxPalLen 32
extern const bn::color icons_bn_gfxPal[16];

#endif // GRIT_ICONS_BN_GFX_H

//}}BLOCK(icons_bn_gfx)

namespace bn::sprite_items
{
    constexpr inline sprite_item icons(sprite_shape_size(sprite_shape::SQUARE, sprite_size::NORMAL), 
            sprite_tiles_item(span<const tile>(icons_bn_gfxTiles, 72), bpp_mode::BPP_4, compression_type::NONE, 18), 
            sprite_palette_item(span<const color>(icons_bn_gfxPal, 16), bpp_mode::BPP_4, compression_type::NONE));
}

#endif


#include "settings.h"

#include "bn_core.h"
#include "bn_keypad.h"
#include "bn_regular_bg_items_menu_bg.h"
#include "bn_regular_bg_ptr.h"
#include "bn_sram.h"
#include "bn_string.h"

#include "ui.h"

settings_data g_settings;

namespace
{
    constexpr int settings_magic = 0x54525332;   // "TRS2" (bump when the setting order changes)
}

//                                name                     default min  max  step  help
const setting_def setting_defs[setting_count] = {
    { "Rise speed",               6,   0,  60,  1, "Starting stack rise speed" },
    { "Rise +1 every N floors",   2,   0,  12,  1, "Floors per +1 rise speed (0 = never)" },
    { "Rise +in battle",          1,   0,  10,  1, "Rise speed added every ramp" },
    { "Ramp interval (s)",        30,  5, 120,  5, "Seconds between in-battle ramps" },
    { "R raise speed",            2,   1,   8,  1, "Pixels/frame when holding R" },
    { "Enemy attack delay %",     130, 50, 300, 10, "Time between garbage drops" },
    { "Attack faster/floor",      6,   0,  30,  1, "Frames cut from delay per floor" },
    { "Min attack delay (s)",     5,   2,  20,  1, "Floor on the attack delay" },
    { "Garbage +1 wide every",    3,   1,  12,  1, "Floors per extra garbage width" },
    { "2-row garbage from fl.",   6,   1,  12,  1, "First floor with tall garbage" },
    { "2-row garbage chance %",   25,  0, 100,  5, "Chance a drop is 2 rows tall" },
    { "Enemy type in garbage",    4,   0,  10,  1, "Weight of enemy type in broken garbage" },
    { "Block types at start",     5,   3,  11,  1, "Distinct block types on floor 1" },
    { "+1 type every N floors",   3,   1,  12,  1, "Floors per extra block type" },
    { "Max block types",          7,   3,  11,  1, "Cap on distinct block types" },
    { "Starting blocks",          20,  6,  40,  2, "Blocks on the board at start" },
    { "Overflow grace (0.1s)",    25,  5, 100,  5, "Time at the top before overflow" },
    { "Combo stop time %",        100, 0, 300, 10, "Rise pause after combos/chains" },
    { "Own-type spawn weight",    30, 10, 100,  5, "Active type weight (others 10)" },
    { "Weak-type spawn weight",   4,   0,  10,  1, "Weight of types you're weak to" },
    { "Your damage %",            100, 25, 400, 10, "Damage your matches deal" },
    { "Overflow damage %",        100, 0, 400, 10, "Damage you take on overflow" },
    { "Enemy HP %",               100, 25, 400, 10, "Enemy max HP" },
    { "Enemy Lv per 10 floors",   15,  0,  40,  1, "Enemy level growth" },
    { "Switch charge time %",     100, 25, 300, 10, "How long holding L takes" },
    { "Levels per win",           2,   0,   5,  1, "Party levels gained per battle" },
    { "Heal after win %",         20,  0, 100,  5, "HP restored after each win" },
    { "Elite bonus evolve",       1,   0,   1,  1, "Elites grant an evolution (1 = yes)" },
    { "Map: battle (fr)",         3,   0,  10,  1, "Relative share of battle nodes" },
    { "Map: elite (fr)",          1,   0,  10,  1, "Relative share of elite nodes" },
    { "Map: catch (fr)",          2,   0,  10,  1, "Relative share of catch nodes" },
    { "Map: evolve (fr)",         1,   0,  10,  1, "Relative share of evolve nodes" },
    { "Map: rest (fr)",           1,   0,  10,  1, "Relative share of rest nodes" },
    { "Map: rewards in a row",    1,   1,   4,  1, "Max non-battle nodes in a row" },
    { "Map: elites from floor",   5,   2,  11,  1, "First floor that can have elites" },
};

void settings_reset()
{
    g_settings.magic = settings_magic;
    g_settings.count = setting_count;

    for(int i = 0; i < setting_count; ++i)
    {
        g_settings.values[i] = setting_defs[i].def;
    }
}

void settings_load()
{
    settings_data loaded;
    bn::sram::read(loaded);
    settings_reset();

    if(loaded.magic != settings_magic || loaded.count <= 0 || loaded.count > setting_count)
    {
        return;
    }

    // settings added in a later version keep their defaults
    for(int i = 0; i < loaded.count; ++i)
    {
        int v = loaded.values[i];
        if(v >= setting_defs[i].min && v <= setting_defs[i].max)
        {
            g_settings.values[i] = v;
        }
    }
}

void settings_save()
{
    g_settings.magic = settings_magic;
    g_settings.count = setting_count;
    bn::sram::write(g_settings);
}

void settings_scene()
{
    bn::regular_bg_ptr bg = bn::regular_bg_items::menu_bg.create_bg(8, 48);
    bg.set_priority(3);

    constexpr int visible_rows = 11;
    constexpr int row_h = 11;
    constexpr int top = 16;

    ui::text_line title;
    ui::text_line footer;
    ui::text_line help;
    ui::text_line names[visible_rows];
    ui::text_line values[visible_rows];
    bn::optional<bn::sprite_ptr> marker;

    title.set(120, 2, "DIFFICULTY SETTINGS", ui::align::center);
    footer.set(120, 150, "</>: adjust  SEL: defaults  START: go", ui::align::center);

    ui::wait_frames(1);

    int index = 0;
    int scroll = 0;
    bool dirty = true;
    ui::dpad_repeat dpad;

    while(true)
    {
        dpad.update();

        if(dpad.dy())
        {
            index = (index + dpad.dy() + setting_count) % setting_count;
            dirty = true;
        }

        if(dpad.dx())
        {
            const setting_def& d = setting_defs[index];
            int v = g_settings.values[index] + dpad.dx() * d.step;
            if(v < d.min) v = d.min;
            if(v > d.max) v = d.max;
            g_settings.values[index] = v;
            dirty = true;
        }

        if(bn::keypad::select_pressed())
        {
            settings_reset();
            dirty = true;
        }

        if(bn::keypad::start_pressed() || bn::keypad::a_pressed())
        {
            settings_save();
            ui::wait_frames(1);
            return;
        }

        if(dirty)
        {
            dirty = false;

            if(index < scroll) scroll = index;
            if(index >= scroll + visible_rows) scroll = index - visible_rows + 1;

            for(int r = 0; r < visible_rows; ++r)
            {
                int i = scroll + r;
                if(i >= setting_count)
                {
                    names[r].clear();
                    values[r].clear();
                    continue;
                }

                const setting_def& d = setting_defs[i];
                names[r].set(18, top + r * row_h, d.name);

                bn::string<16> v = bn::to_string<8>(g_settings.values[i]);
                if(g_settings.values[i] != d.def)
                {
                    v.append(" *");
                }
                values[r].set(232, top + r * row_h, v, ui::align::right);
            }

            marker = ui::icon(ui::icon_arrow_r, 0, top + (index - scroll) * row_h - 4);

            bn::string<64> h = setting_defs[index].help;
            h.append("  (def ");
            h.append(bn::to_string<8>(setting_defs[index].def));
            h.append(")");
            help.set(120, 138, h, ui::align::center);
        }

        bn::core::update();
    }
}

#include "settings.h"

#include "bn_core.h"
#include "bn_keypad.h"
#include "bn_regular_bg_items_menu_bg.h"
#include "bn_regular_bg_ptr.h"
#include "bn_sram.h"
#include "bn_string.h"

#include "difficulty.h"
#include "records.h"
#include "ui.h"

settings_data g_settings;
int g_effective[setting_count];

namespace
{
    constexpr int settings_magic = 0x54525332;   // "TRS2" (bump when the setting order changes)
}


void settings_apply()
{
    difficulty_apply(g_settings.values, g_effective);
}

void settings_reset()
{
    g_settings.magic = settings_magic;
    g_settings.count = setting_count;

    for(int i = 0; i < setting_count; ++i)
    {
        g_settings.values[i] = setting_defs[i].def;
    }

    settings_apply();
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
    bool customised = false;
    for(int i = 0; i < loaded.count; ++i)
    {
        int v = loaded.values[i];
        if(v >= setting_defs[i].min && v <= setting_defs[i].max)
        {
            g_settings.values[i] = v;
            customised = customised || (v != setting_defs[i].def && i != set_type_preview && i != set_manual_raise &&
                                         i < set_convert_limit);
        }
    }

    // a save from before the categories that changed any parameter keeps playing as it did
    if(loaded.count <= set_difficulty_mode && customised)
    {
        g_settings.values[set_difficulty_mode] = 1;
    }

    settings_apply();
}

void settings_save()
{
    g_settings.magic = settings_magic;
    g_settings.count = setting_count;
    bn::sram::write(g_settings);
}

namespace
{
    // pseudo rows (not settings): open a sub-page / go back from it
    constexpr int row_open_tuning = setting_count;
    constexpr int row_open_general = setting_count + 1;
    constexpr int row_back = setting_count + 2;

    constexpr int max_rows = setting_count + 2;

    enum page_id { page_main, page_tuning, page_general };

    bool is_setting(int id) { return id < setting_count; }

    // preferences, kept on the general page in both modes
    bool is_general(int id)
    {
        return id == set_type_preview || id == set_manual_raise || id == set_convert_limit || id == set_b_power_mode ||
               id == set_traits || id == set_trait_impact || id == set_stat_colors ||
               id == set_b_uses_per;
    }

    const char* row_name(int id)
    {
        return id == row_open_tuning ? "Category settings" : id == row_open_general ? "General settings" :
               id == row_back ? "Back" : setting_defs[id].name;
    }

    const char* row_help(int id)
    {
        return id == row_open_tuning ? "How the levels spread over a run (A)" :
               id == row_open_general ? "Preview, B power, traits, colours (A)" :
               id == row_back ? "Back to the main settings (A or B)" : setting_defs[id].help;
    }

    // rows of a settings page (the main page depends on the mode)
    int build_rows(int* rows, int page)
    {
        int n = 0;

        if(page == page_tuning)
        {
            rows[n++] = set_power_step;
            rows[n++] = set_power_late;
            rows[n++] = set_pace_step;
            rows[n++] = set_pace_late;
            rows[n++] = row_back;
            return n;
        }

        if(page == page_general)
        {
            rows[n++] = set_type_preview;
            rows[n++] = set_manual_raise;
            rows[n++] = set_b_power_mode;
            rows[n++] = set_convert_limit;
            rows[n++] = set_b_uses_per;
            rows[n++] = set_traits;
            rows[n++] = set_trait_impact;
            rows[n++] = set_stat_colors;
            rows[n++] = row_back;
            return n;
        }

        rows[n++] = set_difficulty_mode;

        if(g_settings.values[set_difficulty_mode])
        {
            for(int i = 0; i < set_difficulty_mode; ++i)
            {
                if(! is_general(i))
                {
                    rows[n++] = i;
                }
            }
        }
        else
        {
            rows[n++] = set_power_level;
            rows[n++] = set_pace_level;
            rows[n++] = row_open_tuning;
        }

        rows[n++] = row_open_general;
        return n;
    }

    void value_text(bn::string<24>& out, int id, int value)
    {
        if(! is_setting(id))
        {
            out = id == row_back ? "<" : ">";
            return;
        }

        if(id == set_convert_limit && value >= convert_unlimited)
        {
            out = "No limit";
            return;
        }

        if(id == set_b_power_mode)
        {
            out = value == 0 ? "Off" : value == 1 ? "Convert" : "Typed";
            return;
        }

        if(id == set_b_uses_per)
        {
            out = value ? "Creature" : "Party";
            return;
        }

        if(id == set_stat_colors)
        {
            out = value == 0 ? "None" : value == 1 ? "Good" : "Good/Bad";
            return;
        }

        if(id == set_traits)
        {
            out = value ? "On" : "Off";
            return;
        }

        if(id == set_difficulty_mode)
        {
            out = value ? "Custom" : "Categories";
            return;
        }

        out = bn::to_string<8>(value);

        if(id == set_power_level || id == set_pace_level)
        {
            out.append(" ");
            out.append(id == set_power_level ? power_level_name(value) : pace_level_name(value));
            return;
        }

        if(value != setting_defs[id].def)
        {
            out.append(" *");
        }
    }

    void append_tenths(bn::string<64>& s, int tenths)
    {
        s.append(bn::to_string<4>(tenths / 10));
        s.append(".");
        s.append(bn::to_string<4>(tenths % 10));
    }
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
    ui::text_line summary[2];
    // Each row r is drawn in slot r % visible_rows, so the visible rows always use distinct
    // slots. Scrolling by one moves the slots that stay on screen and regenerates only the one that
    // comes in. Redrawing everything in one frame would run out of sprite tile items: Butano frees
    // a text sprite's tiles only at the next bn::core::update(), so old and new text would coexist.
    ui::text_line names[visible_rows];
    ui::text_line values[visible_rows];
    int shown_row[visible_rows];   // row drawn in each slot, -1 for none
    int shown_value[visible_rows];
    int shown_y[visible_rows];
    int shown_help = -1;
    int shown_power = -1;
    int shown_pace = -1;
    bn::optional<bn::sprite_ptr> marker;

    int rows[max_rows];
    int page = page_main;
    int opened_from = -1;   // the row that opened the sub-page (the cursor goes back to it)
    int row_count = build_rows(rows, page);

    auto clear_slots = [&]() {
        for(int s = 0; s < visible_rows; ++s)
        {
            names[s].clear();
            values[s].clear();
            shown_row[s] = -1;
            shown_value[s] = 0;
            shown_y[s] = 0;
        }
    };
    clear_slots();

    auto set_footer = [&]() {
        footer.set(120, 150, page != page_main ? "</>: adjust  SEL: defaults  B: back" : "</>: adjust  SEL: defaults  START: go",
                   ui::align::center);
    };
    set_footer();

    ui::wait_frames(1);

    int index = 0;
    int scroll = 0;
    bool dirty = true;
    ui::dpad_repeat dpad;

    while(true)
    {
        dpad.update();
        bool rebuilt = false;

        if(dpad.dy())
        {
            index = (index + dpad.dy() + row_count) % row_count;
            dirty = true;
        }

        int page_index = -1;   // where the cursor goes on a page change (-1: no change)

        if(dpad.dx() && is_setting(rows[index]))
        {
            int id = rows[index];
            const setting_def& d = setting_defs[id];
            int v = g_settings.values[id] + dpad.dx() * d.step;
            if(v < d.min) v = d.min;
            if(v > d.max) v = d.max;
            g_settings.values[id] = v;
            rebuilt = id == set_difficulty_mode;
            dirty = true;
        }

        if(bn::keypad::select_pressed())
        {
            // defaults for the rows on screen in this mode (the mode itself stays)
            for(int r = 0; r < row_count; ++r)
            {
                if(is_setting(rows[r]) && rows[r] != set_difficulty_mode)
                {
                    g_settings.values[rows[r]] = setting_defs[rows[r]].def;
                }
            }
            dirty = true;
        }

        if(bn::keypad::a_pressed() && (rows[index] == row_open_tuning || rows[index] == row_open_general))
        {
            opened_from = rows[index];
            page = rows[index] == row_open_tuning ? page_tuning : page_general;
            page_index = 0;
        }
        else if(page != page_main && (bn::keypad::b_pressed() || (bn::keypad::a_pressed() && rows[index] == row_back)))
        {
            page = page_main;
            page_index = -2;   // back on the row that opened the page
        }
        else if(bn::keypad::start_pressed() || (bn::keypad::a_pressed() && page == page_main))
        {
            settings_apply();
            settings_save();
            ui::wait_frames(1);
            return;
        }

        if(rebuilt || page_index != -1)
        {
            // the mode or the page changed: a different list of rows
            row_count = build_rows(rows, page);
            index = 0;
            if(page_index == -2)
            {
                for(int r = 0; r < row_count; ++r)
                {
                    if(rows[r] == opened_from) index = r;
                }
            }
            scroll = 0;
            set_footer();
            dirty = true;
            clear_slots();
            for(ui::text_line& line : summary)
            {
                line.clear();
            }
            shown_help = -1;
            shown_power = -1;
            bn::core::update();
        }

        if(dirty)
        {
            dirty = false;
            settings_apply();

            if(index < scroll) scroll = index;
            if(index >= scroll + visible_rows) scroll = index - visible_rows + 1;

            // Slots whose row scrolls off: clear them. If many rows come in at once (wrapping
            // from one end of the list to the other), let a frame pass so their tiles are freed
            // before new text is generated; the rows are blank for that one frame.
            int incoming = 0;

            for(int s = 0; s < visible_rows; ++s)
            {
                int r = shown_row[s];
                if(r >= 0 && (r < scroll || r >= scroll + visible_rows))
                {
                    names[s].clear();
                    values[s].clear();
                    shown_row[s] = -1;
                }
            }

            for(int r = 0; r < visible_rows && scroll + r < row_count; ++r)
            {
                if(shown_row[(scroll + r) % visible_rows] < 0)
                {
                    ++incoming;
                }
            }

            if(incoming > 2)
            {
                bn::core::update();
            }

            for(int r = 0; r < visible_rows; ++r)
            {
                int row = scroll + r;
                if(row >= row_count)
                {
                    break;
                }

                int s = row % visible_rows;
                int y = top + r * row_h;
                int id = rows[row];
                int value = is_setting(id) ? g_settings.values[id] : 0;

                if(shown_row[s] != row)
                {
                    names[s].set(18, y, row_name(id));
                }
                else if(shown_y[s] != y)
                {
                    names[s].move_y(y - shown_y[s]);
                    values[s].move_y(y - shown_y[s]);
                }

                if(shown_row[s] != row || shown_value[s] != value)
                {
                    bn::string<24> v;
                    value_text(v, id, value);
                    values[s].set(232, y, v, ui::align::right);
                }

                shown_row[s] = row;
                shown_value[s] = value;
                shown_y[s] = y;
            }

            marker = ui::icon(ui::icon_arrow_r, 0, top + (index - scroll) * row_h - 4);

            // live difficulty ratings (10.0 = defaults)
            int power = difficulty_power();
            int pace = difficulty_pace();
            if(power != shown_power || pace != shown_pace)
            {
                shown_power = power;
                shown_pace = pace;
                bn::string<64> t = "SETTINGS   Power ";
                append_tenths(t, power);
                t.append("   Pace ");
                append_tenths(t, pace);
                title.set(120, 2, t, ui::align::center);
            }

            {
                // categories: what the levels come to
                if(! g_settings.values[set_difficulty_mode])
                {
                    bn::string<64> a = "Enemy HP ";
                    a.append(bn::to_string<4>(S(set_enemy_hp)));
                    a.append("%  Lv +");
                    a.append(bn::to_string<4>(S(set_enemy_level)));
                    a.append("/10fl  Act +");
                    a.append(bn::to_string<4>(S(set_act_floor_step)));
                    summary[0].set(120, 115, a, ui::align::center);

                    bn::string<64> b = "Rise ";
                    b.append(bn::to_string<4>(S(set_rise_base)));
                    b.append(" +1/");
                    b.append(bn::to_string<4>(S(set_rise_per_floor)));
                    b.append("fl  Attack ");
                    b.append(bn::to_string<4>(S(set_attack_delay)));
                    b.append("% -");
                    b.append(bn::to_string<4>(S(set_attack_per_floor)));
                    b.append("/fl");
                    summary[1].set(120, 126, b, ui::align::center);
                }
            }

            if(shown_help != index)
            {
                shown_help = index;
                int id = rows[index];
                bn::string<64> h = row_help(id);
                if(is_setting(id) && id != set_difficulty_mode)
                {
                    h.append("  (def ");
                    h.append(bn::to_string<8>(setting_defs[id].def));
                    h.append(")");
                }
                help.set(120, 138, h, ui::align::center);
            }
        }

        bn::core::update();
    }
}

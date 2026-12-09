#include "typedex.h"

#include "bn_core.h"
#include "bn_keypad.h"
#include "bn_regular_bg_ptr.h"
#include "bn_regular_bg_items_menu_bg.h"
#include "bn_sprite_ptr.h"
#include "bn_string.h"
#include "bn_vector.h"
#include "abilities.h"
#include "dex.h"
#include "gen_roster.h"
#include "run_state.h"
#include "settings.h"
#include "ui.h"

// The TypeDex: one entry per type (what its blocks do, what hurts its creatures, and what its B
// convert adds), and the whole chart at once with a cursor to read any pairing.

namespace
{
    const char* const mottos[ptype::count] = {
        "Patient, growing, ancient.",
        "Restless and proud.",
        "Fluid: playful to mighty.",
        "Jittery and explosive.",
        "Uncanny and knowing.",
        "Disciplined and bold.",
        "Sly and nocturnal.",
        "Sturdy, loyal, mechanical.",
        "Mystical and gracious.",
        "Ancient and imperious.",
        "Grounded, full of character." };

    // grade colours of the small font (see ui::stat_grade_value)
    constexpr int grade_bad = 0;
    constexpr int grade_good = 4;

    void type_number(bn::string<16>& out, int type)
    {
        out = "No.";
        if(type + 1 < 10)
        {
            out.append("0");
        }
        out.append(bn::to_string<4>(type + 1));
    }

    class entry_page
    {
    public:
        void show(int type)
        {
            clear();

            _title.set(6, 1, "TYPEDEX");
            bn::string<16> number;
            type_number(number, type);
            _number.set(234, 1, number, ui::align::right);

            _icons.push_back(ui::block_icon(type, 8, 16));
            _name.set(30, 14, type_names[type], ui::align::left, true);
            _motto.set(30, 32, mottos[type]);

            // the creatures of this type the player has caught (as the Puzdex counts them)
            int total = 0;
            int caught = 0;
            for(int s = 0; s < gen::species_count; ++s)
            {
                if(gen::species[s].type == type)
                {
                    ++total;
                    caught += dex_caught(s) ? 1 : 0;
                }
            }
            bn::string<24> known = "Caught ";
            known.append(bn::to_string<4>(caught));
            known.append("/");
            known.append(bn::to_string<4>(total));
            _known.set(234, 18, known, ui::align::right);

            // ATTACK: the type's blocks against each type of creature
            _head[0].set(8, 46, "ATTACK");
            _head_note[0].set(234, 46, "its blocks, hitting", ui::align::right);
            _row(0, 55, "x2", grade_good, "Super on", type, true, 200);
            _row(1, 64, "x1/2", grade_bad, "Resisted by", type, true, 50);

            // DEFENSE: blocks of each type against a creature of this type
            _head[1].set(8, 76, "DEFENSE");
            _head_note[1].set(234, 76, "blocks hitting its creatures", ui::align::right);
            _row(2, 85, "x2", grade_bad, "Weak to", type, false, 200);
            _row(3, 94, "x1/2", grade_good, "Resists", type, false, 50);

            // B CONVERT: the shared conversion and the type's bonus
            int power = ab::power_of_type(type);
            bn::string<48> b = "B CONVERT + ";
            b.append(ab::power_name(power));
            _head[2].set(8, 106, b);

            bn::string<160> text;
            if(power == ab::power_adapt)
            {
                text = "Hold B: the 2 blocks at the cursor change type. ";
            }
            else
            {
                text = "Hold B: the 2 blocks at the cursor turn ";
                text.append(type_names[type]);
                text.append(". ");
            }

            text.append(ab::power_detail(power));
            bn::string<64> lines[3];
            int n = ui::wrap_text(text.c_str(), 216, lines, 3);
            for(int i = 0; i < n; ++i)
            {
                _detail[i].set(16, 115 + i * 9, lines[i]);
            }

            if(! S(set_b_power_mode))
            {
                _detail[2].set(16, 133, "(B power is off in Settings)");
            }
        }

        void clear()
        {
            _icons.clear();
            _title.clear();
            _number.clear();
            _name.clear();
            _motto.clear();
            _known.clear();
            for(int i = 0; i < 3; ++i)
            {
                _head[i].clear();
                _detail[i].clear();
            }
            for(int i = 0; i < 2; ++i)
            {
                _head_note[i].clear();
            }
            for(int i = 0; i < 4; ++i)
            {
                _mult[i].clear();
                _label[i].clear();
            }
        }

    private:
        // one row of chips: the types that meet `type` at `eff` (attacking with it, or defending)
        void _row(int i, int y, const char* mult, int grade, const char* label, int type, bool attacking, int eff)
        {
            _mult[i].set_graded(16, y, mult, grade);
            _label[i].set(44, y, label);

            int n = 0;
            for(int t = 0; t < ptype::count; ++t)
            {
                int e = attacking ? type_effectiveness[type][t] : type_effectiveness[t][type];
                if(e == eff)
                {
                    _icons.push_back(ui::mini_type_icon(t, 100 + n * 10, y));
                    ++n;
                }
            }

            if(n == 0)
            {
                _icons.push_back(ui::icon(ui::icon_dot, 96, y - 4));   // a dash: none
            }
        }

        ui::text_line _title;
        ui::text_line _number;
        ui::text_line _name;
        ui::text_line _motto;
        ui::text_line _known;
        ui::text_line _head[3];
        ui::text_line _head_note[2];
        ui::text_line _mult[4];
        ui::text_line _label[4];
        ui::text_line _detail[3];
        bn::vector<bn::sprite_ptr, 48> _icons;
    };

    // the whole chart: rows are the blocks (attacking), columns the creature they hit
    class chart_page
    {
    public:
        static constexpr int left = 20;    // first column
        static constexpr int top = 25;     // first row
        static constexpr int col_w = 12;
        static constexpr int row_h = 11;

        void show()
        {
            clear();
            _title.set(6, 1, "TYPEDEX: CHART");

            for(int t = 0; t < ptype::count; ++t)
            {
                _chips.push_back(ui::mini_type_icon(t, left + t * col_w, 13));
                _chips.push_back(ui::mini_type_icon(t, 6, top + t * row_h));
            }

            for(int a = 0; a < ptype::count; ++a)
            {
                for(int d = 0; d < ptype::count; ++d)
                {
                    int e = type_effectiveness[a][d];
                    if(e != 100 && ! _marks.full())
                    {
                        _marks.emplace_back();
                        _marks.back().set_graded(left + d * col_w + 2, top + a * row_h, e > 100 ? "+" : "-",
                                                 e > 100 ? grade_good : grade_bad);
                    }
                }
            }

            _key[0].set(158, 14, "Rows: blocks");
            _key[1].set(158, 23, "Columns: the");
            _key[2].set(166, 32, "creature hit");
            _key_mark[0].set_graded(158, 45, "+", grade_good);
            _key[3].set(168, 45, "x2 super");
            _key_mark[1].set_graded(158, 54, "-", grade_bad);
            _key[4].set(168, 54, "x1/2 resisted");
            _key[5].set(158, 63, "Own type: x1.5");
        }

        void cursor(int row, int col)
        {
            _cursor.clear();
            _cursor.push_back(ui::icon(ui::icon_arrow_r, left + col * col_w - 4, top + row * row_h - 4));
            _cursor.push_back(ui::icon(ui::icon_dot, left + col * col_w - 4, 13 + 3));

            // the reading of the cell under the cursor
            int e = type_effectiveness[row][col];
            bn::string<32> a = type_names[row];
            a.append(" blocks");
            _read[0].set(158, 74, a);
            bn::string<32> d = "on ";
            d.append(type_names[col]);
            _read[1].set(158, 83, d);
            _read[2].set_graded(158, 95, e > 100 ? "x2 SUPER!" : e < 100 ? "x1/2 resisted" : "x1 neutral",
                                e > 100 ? grade_good : e < 100 ? grade_bad : 2);
        }

        void clear()
        {
            _title.clear();
            _chips.clear();
            _marks.clear();
            _cursor.clear();
            for(ui::text_line& l : _key) l.clear();
            for(ui::text_line& l : _key_mark) l.clear();
            for(ui::text_line& l : _read) l.clear();
        }

    private:
        ui::text_line _title;
        ui::text_line _key[6];
        ui::text_line _key_mark[2];
        ui::text_line _read[3];
        bn::vector<bn::sprite_ptr, 24> _chips;
        bn::vector<bn::sprite_ptr, 2> _cursor;
        bn::vector<ui::text_line, 56> _marks;
    };

    bn::regular_bg_ptr _menu_bg()
    {
        bn::regular_bg_ptr bg = bn::regular_bg_items::menu_bg.create_bg(8, 48);
        bg.set_priority(3);
        return bg;
    }

    int _start_type()
    {
        if(g_run.party_count > 0)
        {
            int lead = g_run.lead >= 0 && g_run.lead < g_run.party_count ? g_run.lead : 0;
            return gen::species[g_run.party[lead].species].type;
        }

        return 0;
    }
}

void typedex_scene()
{
    bn::regular_bg_ptr bg = _menu_bg();
    ui::text_line footer;
    entry_page entry;
    chart_page chart;
    ui::dpad_repeat dpad;

    int type = _start_type();
    bool on_chart = false;
    int row = type;
    int col = type;
    bool dirty = true;
    ui::wait_frames(1);

    while(true)
    {
        dpad.update();

        if(on_chart)
        {
            if(dpad.dx() || dpad.dy())
            {
                col = (col + dpad.dx() + ptype::count) % ptype::count;
                row = (row + dpad.dy() + ptype::count) % ptype::count;
                chart.cursor(row, col);
            }

            if(bn::keypad::a_pressed())
            {
                type = row;          // open the entry of the blocks' type
                on_chart = false;
                dirty = true;
            }
            else if(bn::keypad::r_pressed() || bn::keypad::b_pressed())
            {
                on_chart = false;
                dirty = true;
            }
        }
        else
        {
            if(dpad.dx())
            {
                type = (type + dpad.dx() + ptype::count) % ptype::count;
                dirty = true;
            }

            if(bn::keypad::r_pressed())
            {
                on_chart = true;
                row = type;
                col = type;
                dirty = true;
            }
            else if(bn::keypad::b_pressed() || bn::keypad::select_pressed())
            {
                return;
            }
        }

        if(dirty)
        {
            dirty = false;
            if(on_chart)
            {
                entry.clear();
                chart.show();
                chart.cursor(row, col);
                footer.set(120, 150, "+: move   A: open entry   B/R: back", ui::align::center);
            }
            else
            {
                chart.clear();
                entry.show(type);
                footer.set(120, 150, "</>: type   R: whole chart   B: back", ui::align::center);
            }
        }

        bn::core::update();
    }
}

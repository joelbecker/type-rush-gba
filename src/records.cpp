#include "records.h"

#include "bn_core.h"
#include "bn_keypad.h"
#include "bn_regular_bg_items_menu_bg.h"
#include "bn_regular_bg_ptr.h"
#include "bn_sprite_affine_mat_ptr.h"
#include "bn_sram.h"
#include "bn_string.h"

#include "difficulty.h"
#include "settings.h"
#include "ui.h"

namespace
{
    // SRAM layout: settings at 0, the Puzdex at 1024, the high scores here.
    constexpr int records_offset = 1536;
    constexpr int records_magic = 0x54524853;   // "TRHS"

    struct records_data
    {
        int magic;
        int count;
        score_record entries[max_records];
    };

    static_assert(sizeof(records_data) <= 512, "high scores would run past their SRAM block");

    records_data g_records;

    void save()
    {
        g_records.magic = records_magic;
        bn::sram::write_offset(g_records, records_offset);
    }
}

int score_for_ko(int level, int max_hp)
{
    int damage = S(set_player_damage);
    int effective_hp = (max_hp * 100) / (damage > 0 ? damage : 100);
    return (level * effective_hp) / 10;
}

void records_load()
{
    records_data loaded;
    bn::sram::read_offset(loaded, records_offset);
    g_records = records_data();
    g_records.magic = records_magic;

    if(loaded.magic == records_magic && loaded.count > 0 && loaded.count <= max_records)
    {
        g_records = loaded;
    }
}

int records_count()
{
    return g_records.count;
}

const score_record& record_at(int rank)
{
    return g_records.entries[rank];
}

int records_add_run(bool cleared)
{
    if(g_run.score <= 0)
    {
        return -1;
    }

    score_record r = {};
    r.score = g_run.score;
    r.power = int16_t(difficulty_power());
    r.pace = int16_t(difficulty_pace());
    r.act = uint8_t(g_run.act);
    r.cleared = cleared ? 1 : 0;
    r.battles_won = uint8_t(g_run.battles_won > 255 ? 255 : g_run.battles_won);
    r.party_count = uint8_t(g_run.party_count);

    for(int i = 0; i < max_party; ++i)
    {
        r.species[i] = int16_t(i < g_run.party_count ? g_run.party[i].species : -1);
        r.levels[i] = uint8_t(i < g_run.party_count ? g_run.party[i].level : 0);
    }

    // keep the table sorted, best first (an equal score goes below the older one)
    int rank = g_records.count;
    while(rank > 0 && g_records.entries[rank - 1].score < r.score)
    {
        --rank;
    }

    if(rank >= max_records)
    {
        return -1;
    }

    int last = g_records.count < max_records ? g_records.count : max_records - 1;
    for(int i = last; i > rank; --i)
    {
        g_records.entries[i] = g_records.entries[i - 1];
    }

    g_records.entries[rank] = r;
    if(g_records.count < max_records)
    {
        ++g_records.count;
    }

    save();
    return rank;
}

namespace
{
    void append_rating(bn::string<48>& s, int tenths)
    {
        s.append(bn::to_string<4>(tenths / 10));
        s.append(".");
        s.append(bn::to_string<4>(tenths % 10));
    }
}

void records_scene()
{
    bn::regular_bg_ptr bg = bn::regular_bg_items::menu_bg.create_bg(8, 48);
    bg.set_priority(3);

    ui::text_line title;
    ui::text_line footer;
    ui::text_line rows[max_records];
    ui::text_line levels[max_party];
    ui::text_line info1;
    ui::text_line info2;
    ui::text_line info3;
    ui::creature_sprite party[max_party];
    bn::optional<bn::sprite_ptr> cursor;

    title.set(120, 2, "HIGH SCORES", ui::align::center, true);

    int count = g_records.count;

    if(count == 0)
    {
        info1.set(120, 70, "No runs recorded yet.", ui::align::center);
        info2.set(120, 84, "Defeat some Puzmons!", ui::align::center);
        footer.set(120, 150, "B: back", ui::align::center);
        ui::wait_frames(1);

        while(! bn::keypad::b_pressed() && ! bn::keypad::a_pressed())
        {
            bn::core::update();
        }

        return;
    }

    for(int i = 0; i < count; ++i)
    {
        const score_record& r = g_records.entries[i];
        bn::string<32> line = bn::to_string<4>(i + 1);
        line.append(". ");
        line.append(bn::to_string<12>(r.score));
        if(r.cleared)
        {
            line.append(" *");
        }
        rows[i].set(18, 24 + i * 15, line);
    }

    footer.set(120, 150, "^v: select   B: back   * cleared", ui::align::center);

    bn::sprite_affine_mat_ptr half = bn::sprite_affine_mat_ptr::create();
    half.set_scale(bn::fixed(0.5));

    int selected = 0;
    bool dirty = true;
    ui::wait_frames(1);

    while(true)
    {
        if(bn::keypad::b_pressed())
        {
            return;
        }

        if(bn::keypad::up_pressed())
        {
            selected = (selected + count - 1) % count;
            dirty = true;
        }
        else if(bn::keypad::down_pressed())
        {
            selected = (selected + 1) % count;
            dirty = true;
        }

        if(dirty)
        {
            dirty = false;
            const score_record& r = g_records.entries[selected];
            cursor = ui::icon(ui::icon_arrow_r, 0, 20 + selected * 15);

            // the party of that run, three to a row
            for(int i = 0; i < max_party; ++i)
            {
                party[i].reset();
                levels[i].clear();

                if(i < r.party_count && r.species[i] >= 0 && r.species[i] < gen::species_count)
                {
                    int cx = 134 + (i % 3) * 40;
                    int cy = 40 + (i / 3) * 44;
                    party[i].create(r.species[i], cx, cy);
                    party[i].sprite()->set_affine_mat(half);
                    bn::string<8> lv = "Lv";
                    lv.append(bn::to_string<4>(r.levels[i]));
                    levels[i].set(cx, cy + 16, lv, ui::align::center);
                }
            }

            bn::string<48> s1 = "Power ";
            append_rating(s1, r.power);
            s1.append("  Pace ");
            append_rating(s1, r.pace);
            info1.set(174, 112, s1, ui::align::center);

            bn::string<48> s2;
            if(r.cleared)
            {
                s2 = "Cleared all acts!";
            }
            else
            {
                s2 = "Fell in act ";
                s2.append(bn::to_string<4>(r.act + 1));
            }
            info2.set(174, 124, s2, ui::align::center);

            bn::string<48> s3 = "Battles won: ";
            s3.append(bn::to_string<4>(r.battles_won));
            info3.set(174, 136, s3, ui::align::center);
        }

        for(int i = 0; i < max_party; ++i)
        {
            if(party[i].valid())
            {
                party[i].update();
            }
        }

        bn::core::update();
    }
}

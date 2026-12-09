#ifndef BOARD_H
#define BOARD_H

// Pure puzzle-board logic (panel swap / match-3 with rising stack, chains, garbage).
// No Butano dependency so it can be unit tested on the host.

#include <stdint.h>
#include "game_types.h"

namespace pz
{

enum class cell_kind : uint8_t { empty, block, garbage };
enum class cell_state : uint8_t { idle, swap, hover, fall, clear };
enum class gb_state : uint8_t { idle, fall, clear };

struct cell
{
    cell_kind kind = cell_kind::empty;
    uint8_t type = 0;
    cell_state state = cell_state::idle;
    bool chain = false;
    int8_t swap_from = 0;     // -1: came from the left, +1: came from the right
    int8_t gid = -1;          // garbage piece id
    int16_t timer = 0;        // hover countdown / clear elapsed / swap countdown
    int16_t pop_at = 0;       // clear: frame at which this block pops
    int16_t end_at = 0;       // clear: frame at which the whole group vanishes
    uint8_t group = 0;        // clear: match group id (links pops to their match)
    bool might = false;       // Dragon's Might: super effective against any foe
};

struct garbage_piece
{
    bool active = false;
    gb_state state = gb_state::idle;
    int8_t x = 0;
    int8_t y = 0;
    int8_t w = 0;
    int8_t h = 0;
    int16_t timer = 0;
    int16_t end_at = 0;
};

enum class event_kind : uint8_t { match, chain_end, topout, garbage_landed, garbage_break, swap, land, pop };

struct board_event
{
    event_kind kind;
    uint8_t counts[ptype::count];   // blocks per type (match / topout)
    int total;                      // total blocks (match) or blocks removed (topout)
    int chain;                      // chain level of this match (1 = no chain)
    int garbage;                    // garbage cells removed (topout)
    int x;                          // board cell of interest (pop: the popping cell)
    int y;
    int type;                       // pop: block type
    int group;                      // match / pop: match group id
    static constexpr int max_cells = 24;
    int cell_count;                 // topout: removed cells (type 255 = garbage)
    uint8_t cell_x[max_cells];
    uint8_t cell_y[max_cells];
    uint8_t cell_type[max_cells];
    uint8_t might[ptype::count];    // match: blocks per type marked by Dragon's Might
};

struct board_input
{
    int move_x = 0;     // -1, 0, 1 (already debounced / repeated)
    int move_y = 0;
    bool swap = false;
    bool raise = false;
    bool locked = false;  // swapping disabled (e.g. while charging a switch)
};

class board
{
public:
    static constexpr int cols = 6;
    static constexpr int vis = 9;
    static constexpr int hid = 6;
    static constexpr int rows = hid + vis;
    static constexpr int max_pieces = 12;
    static constexpr int max_events = 32;

    // timings (frames)
    static constexpr int swap_frames = 4;
    static constexpr int hover_frames = 10;
    static constexpr int chain_hover_frames = 12;
    static constexpr int flash_frames = 36;
    static constexpr int face_frames = 14;
    static constexpr int pop_frames = 7;

    // spawn configuration (set by the game)
    int weights[ptype::count];
    int active_type = 0;
    int max_distinct = 7;
    int garbage_type = 0;
    int garbage_type_weight = 4;         // broken garbage: x10 bonus weight for garbage_type
    int garbage_colorless_weight = 2;    // broken garbage: x10 bonus weight for colorless
    int rise_rate = 12;          // 1/256 px per frame
    int grace_frames = 150;      // frames at the top before an overflow
    int stop_percent = 100;      // scales the rise pause after combos / chains
    int raise_speed = 2;         // px per frame while raising manually

    // ability hooks (all off by default; see abilities.h)
    int own_garbage_percent = 0;  // broken garbage: chance a cell becomes active_type
    int extra_break_percent = 0;  // broken garbage: chance a second row breaks at once

    void init(uint32_t seed, int start_blocks);

    void update(const board_input& input);

    // garbage
    bool queue_garbage(int w, int h);

    // B power: turns the idle blocks under the cursor into the given type; returns how many changed.
    // might marks them for Dragon's Might.
    int convert_cursor(int type, bool might = false);
    int convert_beside_cursor(int type);        // one random idle block next to the cursor pair (Overgrowth)
    int break_lowest_garbage();                 // the lowest idle garbage piece starts breaking (Wash Away)

    // ability hooks
    bool convert_cell(int x, int y, int type);   // an idle block becomes the given type

    // queries
    const cell& at(int x, int y) const { return _cells[y][x]; }
    int next_type(int x) const { return _next[x]; }
    int rise_offset() const { return _offset >> 8; }   // pixels 0..16
    int cursor_x() const { return _cursor_x; }
    int cursor_y() const { return _cursor_y; }
    int danger_timer() const { return _danger; }
    bool blocked() const { return _blocked; }
    int stop_timer() const { return _stop; }
    int chain_count() const { return _chain; }
    int stack_height() const;   // highest occupied visible row count (0..vis)
    const garbage_piece& piece(int i) const { return _pieces[i]; }
    int pending_garbage() const { return _queued_count; }

    int event_count() const { return _event_count; }
    const board_event& event(int i) const { return _events[i]; }

    uint32_t rand();
    int rand_range(int n) { return int(rand() % uint32_t(n)); }

    // debug / test helpers
    void debug_set(int x, int y, int type);
    void debug_clear();
    void debug_set_cursor(int x, int y) { _cursor_x = x; _cursor_y = y; }

private:
    cell _cells[rows][cols];
    int _next[cols];
    garbage_piece _pieces[max_pieces];
    board_event _events[max_events];
    int _event_count = 0;
    int _offset = 0;          // 8.8 fixed pixels
    int _cursor_x = 2;
    int _cursor_y = rows - 4;
    int _stop = 0;
    int _danger = 0;
    bool _blocked = false;
    int _chain = 1;
    uint8_t _group = 0;
    uint32_t _seed = 1;
    struct queued { int8_t w; int8_t h; };
    queued _queue[8];
    int _queued_count = 0;
    bool _extra_breaking = false;

    board_event& _push_event(event_kind kind);
    bool _is_support(int x, int y) const;
    void _start_hover(int x, int y, int frames, bool chain);
    void _update_timers();
    void _update_gravity();
    void _update_garbage_gravity();
    void _detect_matches();
    void _trigger_garbage(int gid);
    void _convert_garbage(int gid);
    void _update_rise(const board_input& input);
    void _shift_up();
    void _topout();
    void _spawn_queued_garbage();
    void _generate_next();
    int _pick_type(const bool* present, int distinct, int x, bool for_next, int fill_y);
    bool _any_clearing() const;
    bool _any_garbage_falling() const;
    bool _row_empty(int y) const;
};

}

#endif

#include "board.h"

namespace pz
{

namespace
{
    template<typename T>
    void zero(T& v)
    {
        v = T();
    }
}

uint32_t board::rand()
{
    // xorshift32
    uint32_t x = _seed;
    x ^= x << 13;
    x ^= x >> 17;
    x ^= x << 5;
    _seed = x;
    return x;
}

void board::init(uint32_t seed, int start_blocks)
{
    _seed = seed ? seed : 0x1234567u;
    for(int i = 0; i < 4; ++i)
    {
        rand();
    }

    for(int y = 0; y < rows; ++y)
    {
        for(int x = 0; x < cols; ++x)
        {
            zero(_cells[y][x]);
        }
    }

    for(garbage_piece& p : _pieces)
    {
        zero(p);
    }

    _event_count = 0;
    _offset = 0;
    _cursor_x = 2;
    _cursor_y = rows - 4;
    _stop = 0;
    _danger = 0;
    _blocked = false;
    _chain = 1;
    _queued_count = 0;

    // random column heights summing to start_blocks
    int heights[cols] = {};
    int remaining = start_blocks;
    int max_h = vis - 3;
    while(remaining > 0)
    {
        int x = rand_range(cols);
        if(heights[x] < max_h)
        {
            ++heights[x];
            --remaining;
        }
    }

    bool present[ptype::count] = {};
    int distinct = 0;

    for(int y = rows - 1; y >= rows - max_h; --y)
    {
        for(int x = 0; x < cols; ++x)
        {
            if(rows - y <= heights[x])
            {
                int t = _pick_type(present, distinct, x, false, y);
                if(! present[t])
                {
                    present[t] = true;
                    ++distinct;
                }

                cell& c = _cells[y][x];
                c.kind = cell_kind::block;
                c.type = uint8_t(t);
                c.state = cell_state::idle;
            }
        }
    }

    _generate_next();
}

void board::debug_clear()
{
    for(int y = 0; y < rows; ++y)
    {
        for(int x = 0; x < cols; ++x)
        {
            zero(_cells[y][x]);
        }
    }

    for(garbage_piece& p : _pieces)
    {
        zero(p);
    }
}

int board::convert_cursor(int type)
{
    int changed = 0;

    for(int x = _cursor_x; x <= _cursor_x + 1; ++x)
    {
        cell& c = _cells[_cursor_y][x];
        if(c.kind == cell_kind::block && c.state == cell_state::idle && c.type != type)
        {
            c.type = uint8_t(type);
            ++changed;
        }
    }

    return changed;
}

bool board::convert_cell(int x, int y, int type)
{
    cell& c = _cells[y][x];
    if(c.kind == cell_kind::block && c.state == cell_state::idle && c.type != type)
    {
        c.type = uint8_t(type);
        return true;
    }

    return false;
}

void board::add_stop(int frames)
{
    if(frames > _stop)
    {
        _stop = frames > 600 ? 600 : frames;
    }
}

int board::break_all_garbage()
{
    int n = 0;

    for(int i = 0; i < max_pieces; ++i)
    {
        if(_pieces[i].active && _pieces[i].state == gb_state::idle)
        {
            _trigger_garbage(i);
            ++n;
        }
    }

    return n;
}

int board::force_clear(int type)
{
    // the blocks clear like one match (no chain), with the usual pop timing and events
    int n = 0;
    int ex = 0;
    int ey = rows;

    for(int y = hid; y < rows; ++y)
    {
        for(int x = 0; x < cols; ++x)
        {
            const cell& c = _cells[y][x];
            if(c.kind == cell_kind::block && c.state == cell_state::idle && c.type == type)
            {
                ++n;
                if(y < ey)
                {
                    ey = y;
                    ex = x;
                }
            }
        }
    }

    if(n == 0)
    {
        return 0;
    }

    board_event& e = _push_event(event_kind::match);
    e.total = n;
    e.chain = 1;
    e.x = ex;
    e.y = ey;
    e.group = ++_group;
    int end_at = flash_frames + face_frames + n * pop_frames;
    int i = 0;

    for(int y = hid; y < rows; ++y)
    {
        for(int x = 0; x < cols; ++x)
        {
            cell& c = _cells[y][x];
            if(c.kind == cell_kind::block && c.state == cell_state::idle && c.type == type)
            {
                ++e.counts[c.type];
                c.state = cell_state::clear;
                c.timer = 0;
                c.pop_at = int16_t(flash_frames + face_frames + (i + 1) * pop_frames);
                c.end_at = int16_t(end_at);
                c.chain = false;
                c.group = uint8_t(e.group);
                ++i;
            }
        }
    }

    add_stop(60);
    return n;
}

void board::debug_set(int x, int y, int type)
{
    cell& c = _cells[y][x];
    zero(c);

    if(type >= 0)
    {
        c.kind = cell_kind::block;
        c.type = uint8_t(type);
    }
}

int board::stack_height() const
{
    for(int y = hid; y < rows; ++y)
    {
        for(int x = 0; x < cols; ++x)
        {
            if(_cells[y][x].kind != cell_kind::empty)
            {
                return rows - y;
            }
        }
    }

    return 0;
}

board_event& board::_push_event(event_kind kind)
{
    int index = _event_count < max_events ? _event_count++ : max_events - 1;
    board_event& e = _events[index];
    e.kind = kind;
    for(uint8_t& c : e.counts)
    {
        c = 0;
    }
    e.total = 0;
    e.chain = 1;
    e.garbage = 0;
    e.x = 0;
    e.type = 0;
    e.group = 0;
    e.cell_count = 0;
    e.y = 0;
    return e;
}

bool board::_is_support(int x, int y) const
{
    // is the cell at (x, y) something a block above can rest on?
    if(y >= rows)
    {
        return true;
    }

    const cell& c = _cells[y][x];

    if(c.kind == cell_kind::empty)
    {
        return false;
    }

    if(c.kind == cell_kind::block && (c.state == cell_state::fall || c.state == cell_state::hover))
    {
        return false;
    }

    if(c.kind == cell_kind::garbage && _pieces[c.gid].state == gb_state::fall)
    {
        return false;
    }

    return true;
}

void board::_start_hover(int x, int y, int frames, bool chain)
{
    for(int yy = y; yy >= 0; --yy)
    {
        cell& c = _cells[yy][x];

        if(c.kind != cell_kind::block || c.state != cell_state::idle)
        {
            break;
        }

        c.state = cell_state::hover;
        c.timer = int16_t(frames);
        c.chain = c.chain || chain;
    }
}

bool board::_any_clearing() const
{
    for(int y = 0; y < rows; ++y)
    {
        for(int x = 0; x < cols; ++x)
        {
            if(_cells[y][x].state == cell_state::clear && _cells[y][x].kind == cell_kind::block)
            {
                return true;
            }
        }
    }

    for(const garbage_piece& p : _pieces)
    {
        if(p.active && p.state == gb_state::clear)
        {
            return true;
        }
    }

    return false;
}

bool board::_any_garbage_falling() const
{
    for(const garbage_piece& p : _pieces)
    {
        if(p.active && p.state == gb_state::fall)
        {
            return true;
        }
    }

    return false;
}

bool board::_row_empty(int y) const
{
    for(int x = 0; x < cols; ++x)
    {
        if(_cells[y][x].kind != cell_kind::empty)
        {
            return false;
        }
    }

    return true;
}

void board::update(const board_input& input)
{
    _event_count = 0;

    // cursor
    _cursor_x += input.move_x;
    _cursor_y += input.move_y;
    if(_cursor_x < 0) _cursor_x = 0;
    if(_cursor_x > cols - 2) _cursor_x = cols - 2;
    if(_cursor_y < hid) _cursor_y = hid;
    if(_cursor_y > rows - 1) _cursor_y = rows - 1;

    // swap
    if(input.swap && ! input.locked)
    {
        int x = _cursor_x;
        int y = _cursor_y;
        cell& a = _cells[y][x];
        cell& b = _cells[y][x + 1];

        auto swappable = [&](const cell& c, int cx) {
            if(c.kind == cell_kind::garbage)
            {
                return false;
            }

            if(c.kind == cell_kind::block && c.state != cell_state::idle)
            {
                return false;
            }

            if(y > 0)
            {
                const cell& above = _cells[y - 1][cx];
                if(above.kind == cell_kind::block &&
                        (above.state == cell_state::hover || above.state == cell_state::fall))
                {
                    return false;
                }
            }

            return true;
        };

        if((a.kind != cell_kind::empty || b.kind != cell_kind::empty) && swappable(a, x) && swappable(b, x + 1))
        {
            cell tmp = a;
            a = b;
            b = tmp;

            if(a.kind == cell_kind::block)
            {
                a.state = cell_state::swap;
                a.timer = swap_frames;
                a.swap_from = 1;
                a.chain = false;
            }

            if(b.kind == cell_kind::block)
            {
                b.state = cell_state::swap;
                b.timer = swap_frames;
                b.swap_from = -1;
                b.chain = false;
            }

            _push_event(event_kind::swap);
        }
    }

    _update_timers();
    _update_garbage_gravity();
    _update_gravity();
    _detect_matches();

    // clear chain flags of settled blocks; detect chain end
    bool chain_alive = false;

    for(int y = 0; y < rows; ++y)
    {
        for(int x = 0; x < cols; ++x)
        {
            cell& c = _cells[y][x];

            if(c.kind == cell_kind::block)
            {
                if(c.state == cell_state::idle && c.chain)
                {
                    c.chain = false;
                }

                if(c.chain || c.state == cell_state::clear)
                {
                    chain_alive = true;
                }
            }
        }
    }

    if(! chain_alive && _chain > 1)
    {
        board_event& e = _push_event(event_kind::chain_end);
        e.chain = _chain;
        _chain = 1;
    }

    _spawn_queued_garbage();
    _update_rise(input);
}

void board::_update_timers()
{
    for(int y = 0; y < rows; ++y)
    {
        for(int x = 0; x < cols; ++x)
        {
            cell& c = _cells[y][x];

            if(c.kind != cell_kind::block)
            {
                continue;
            }

            switch(c.state)
            {

            case cell_state::swap:
                if(--c.timer <= 0)
                {
                    c.state = cell_state::idle;
                    c.swap_from = 0;
                }
                break;

            case cell_state::hover:
                if(--c.timer <= 0)
                {
                    c.state = cell_state::fall;
                }
                break;

            case cell_state::clear:
                if(++c.timer == c.pop_at)
                {
                    board_event& pe = _push_event(event_kind::pop);
                    pe.x = x;
                    pe.y = y;
                    pe.type = c.type;
                    pe.group = c.group;
                }
                break;

            default:
                break;
            }
        }
    }

    // finish clears (after all timers advanced so a group vanishes together)
    for(int y = rows - 1; y >= 0; --y)
    {
        for(int x = 0; x < cols; ++x)
        {
            cell& c = _cells[y][x];

            if(c.kind == cell_kind::block && c.state == cell_state::clear && c.timer >= c.end_at)
            {
                zero(c);

                if(y > 0)
                {
                    _start_hover(x, y - 1, chain_hover_frames, true);
                }
            }
        }
    }

    // garbage conversion
    for(int i = 0; i < max_pieces; ++i)
    {
        garbage_piece& p = _pieces[i];

        if(p.active && p.state == gb_state::clear)
        {
            if(++p.timer >= p.end_at)
            {
                _convert_garbage(i);
            }
        }
    }
}

void board::_update_gravity()
{
    for(int y = rows - 1; y >= 0; --y)
    {
        for(int x = 0; x < cols; ++x)
        {
            cell& c = _cells[y][x];

            if(c.kind != cell_kind::block)
            {
                continue;
            }

            if(c.state == cell_state::idle)
            {
                if(y < rows - 1 && _cells[y + 1][x].kind == cell_kind::empty)
                {
                    _start_hover(x, y, hover_frames, false);
                }
            }
            else if(c.state == cell_state::fall)
            {
                if(y < rows - 1 && _cells[y + 1][x].kind == cell_kind::empty)
                {
                    _cells[y + 1][x] = c;
                    zero(c);
                }
                else if(_is_support(x, y + 1))
                {
                    c.state = cell_state::idle;
                    _push_event(event_kind::land);
                }
            }
        }
    }
}

void board::_update_garbage_gravity()
{
    // process lower pieces first
    int order[max_pieces];
    int n = 0;

    for(int i = 0; i < max_pieces; ++i)
    {
        if(_pieces[i].active)
        {
            order[n++] = i;
        }
    }

    for(int i = 1; i < n; ++i)
    {
        int v = order[i];
        int j = i - 1;
        while(j >= 0 && _pieces[order[j]].y + _pieces[order[j]].h < _pieces[v].y + _pieces[v].h)
        {
            order[j + 1] = order[j];
            --j;
        }
        order[j + 1] = v;
    }

    for(int k = 0; k < n; ++k)
    {
        int gid = order[k];
        garbage_piece& p = _pieces[gid];

        if(p.state == gb_state::clear)
        {
            continue;
        }

        int below = p.y + p.h;
        bool free = below < rows;

        if(free)
        {
            for(int x = p.x; x < p.x + p.w; ++x)
            {
                if(_cells[below][x].kind != cell_kind::empty)
                {
                    free = false;
                    break;
                }
            }
        }

        if(free)
        {
            // move the piece down one row
            for(int x = p.x; x < p.x + p.w; ++x)
            {
                _cells[below][x] = _cells[p.y][x];
                zero(_cells[p.y][x]);
            }

            ++p.y;
            p.state = gb_state::fall;
        }
        else if(p.state == gb_state::fall)
        {
            p.state = gb_state::idle;
            board_event& e = _push_event(event_kind::garbage_landed);
            e.total = p.w * p.h;
        }
    }
}

void board::_detect_matches()
{
    bool mark[rows][cols] = {};
    bool any = false;

    auto matchable = [&](int x, int y) {
        const cell& c = _cells[y][x];
        return c.kind == cell_kind::block && c.state == cell_state::idle;
    };

    // horizontal
    for(int y = 0; y < rows; ++y)
    {
        int x = 0;
        while(x < cols)
        {
            if(! matchable(x, y))
            {
                ++x;
                continue;
            }

            int t = _cells[y][x].type;
            int e = x + 1;
            while(e < cols && matchable(e, y) && _cells[y][e].type == t)
            {
                ++e;
            }

            if(e - x >= 3)
            {
                for(int i = x; i < e; ++i)
                {
                    mark[y][i] = true;
                }
                any = true;
            }

            x = e;
        }
    }

    // vertical
    for(int x = 0; x < cols; ++x)
    {
        int y = 0;
        while(y < rows)
        {
            if(! matchable(x, y))
            {
                ++y;
                continue;
            }

            int t = _cells[y][x].type;
            int e = y + 1;
            while(e < rows && matchable(x, e) && _cells[e][x].type == t)
            {
                ++e;
            }

            if(e - y >= 3)
            {
                for(int i = y; i < e; ++i)
                {
                    mark[i][x] = true;
                }
                any = true;
            }

            y = e;
        }
    }

    if(! any)
    {
        return;
    }

    int n = 0;
    bool chained = false;
    int ex = 0;
    int ey = rows;

    for(int y = 0; y < rows; ++y)
    {
        for(int x = 0; x < cols; ++x)
        {
            if(mark[y][x])
            {
                ++n;
                if(_cells[y][x].chain)
                {
                    chained = true;
                }
                if(y < ey)
                {
                    ey = y;
                    ex = x;
                }
            }
        }
    }

    if(chained)
    {
        ++_chain;
    }

    board_event& e = _push_event(event_kind::match);
    e.total = n;
    e.chain = chained ? _chain : 1;
    e.x = ex;
    e.y = ey;
    e.group = ++_group;

    int end_at = flash_frames + face_frames + n * pop_frames;
    int i = 0;

    for(int y = 0; y < rows; ++y)
    {
        for(int x = 0; x < cols; ++x)
        {
            if(mark[y][x])
            {
                cell& c = _cells[y][x];
                ++e.counts[c.type];
                c.state = cell_state::clear;
                c.timer = 0;
                c.pop_at = int16_t(flash_frames + face_frames + (i + 1) * pop_frames);
                c.end_at = int16_t(end_at);
                c.chain = chained;
                c.group = uint8_t(e.group);
                ++i;
            }
        }
    }

    // stop time
    int stop = 0;
    if(n >= 4)
    {
        stop += 30 + n * 8;
    }
    if(chained)
    {
        stop += 50 + _chain * 25;
    }
    stop = (stop * stop_percent) / 100;

    if(stop > _stop)
    {
        _stop = stop > 300 ? 300 : stop;
    }

    // trigger neighbouring garbage
    for(int y = 0; y < rows; ++y)
    {
        for(int x = 0; x < cols; ++x)
        {
            if(! mark[y][x])
            {
                continue;
            }

            const int nx[4] = { x - 1, x + 1, x, x };
            const int ny[4] = { y, y, y - 1, y + 1 };

            for(int k = 0; k < 4; ++k)
            {
                if(nx[k] >= 0 && nx[k] < cols && ny[k] >= 0 && ny[k] < rows)
                {
                    const cell& c = _cells[ny[k]][nx[k]];
                    if(c.kind == cell_kind::garbage)
                    {
                        _trigger_garbage(c.gid);
                    }
                }
            }
        }
    }
}

void board::_trigger_garbage(int gid)
{
    garbage_piece& p = _pieces[gid];

    if(! p.active || p.state == gb_state::clear)
    {
        return;
    }

    p.state = gb_state::clear;
    p.timer = 0;
    p.end_at = int16_t(flash_frames + face_frames + p.w * 4 + p.h * 6);
    _push_event(event_kind::garbage_break).total = p.w * p.h;

    // touching garbage pieces break too
    for(int y = p.y - 1; y <= p.y + p.h; ++y)
    {
        for(int x = p.x - 1; x <= p.x + p.w; ++x)
        {
            if(x < 0 || x >= cols || y < 0 || y >= rows)
            {
                continue;
            }

            bool inside_x = x >= p.x && x < p.x + p.w;
            bool inside_y = y >= p.y && y < p.y + p.h;

            if(inside_x == inside_y)
            {
                continue;   // skip interior and diagonal corners
            }

            const cell& c = _cells[y][x];
            if(c.kind == cell_kind::garbage && c.gid != gid)
            {
                _trigger_garbage(c.gid);
            }
        }
    }
}

void board::_convert_garbage(int gid)
{
    garbage_piece& p = _pieces[gid];
    int y = p.y + p.h - 1;

    bool present[ptype::count] = {};
    int distinct = 0;
    for(int yy = 0; yy < rows; ++yy)
    {
        for(int x = 0; x < cols; ++x)
        {
            const cell& c = _cells[yy][x];
            if(c.kind == cell_kind::block && ! present[c.type])
            {
                present[c.type] = true;
                ++distinct;
            }
        }
    }

    for(int x = p.x; x < p.x + p.w; ++x)
    {
        // The normal spawn weights, skewed toward the enemy's own type and a little toward
        // colorless, never giving a type that is super effective against the enemy, except the
        // enemy's own type (dragon garbage still gives dragon blocks, which hit dragons hard).
        // The two bonuses apply even when the board is at its distinct-type cap.
        int total = 0;
        int w[ptype::count];
        for(int t = 0; t < ptype::count; ++t)
        {
            w[t] = weights[t];
            if(! present[t] && t != active_type && distinct >= max_distinct)
            {
                w[t] = 0;
            }
            if(t == garbage_type)
            {
                w[t] += garbage_type_weight * 10;
            }
            if(t == ptype::colorless)
            {
                w[t] += garbage_colorless_weight * 10;
            }
            if(t != garbage_type && type_effectiveness[t][garbage_type] > 100)
            {
                w[t] = 0;
            }
            total += w[t];
        }

        int t = garbage_type;
        if(total > 0)
        {
            int r = rand_range(total);
            for(int k = 0; k < ptype::count; ++k)
            {
                if(r < w[k])
                {
                    t = k;
                    break;
                }
                r -= w[k];
            }
        }

        // abilities: some of the garbage breaks into the player's type
        if(own_garbage_cells > 0)
        {
            t = active_type;
            --own_garbage_cells;
        }
        else if(own_garbage_percent > 0 && rand_range(100) < own_garbage_percent)
        {
            t = active_type;
        }

        if(! present[t])
        {
            present[t] = true;
            ++distinct;
        }

        cell& c = _cells[y][x];
        zero(c);
        c.kind = cell_kind::block;
        c.type = uint8_t(t);
        c.state = cell_state::hover;
        c.timer = chain_hover_frames;
        c.chain = true;
    }

    --p.h;
    p.state = gb_state::idle;
    p.timer = 0;

    if(p.h <= 0)
    {
        p.active = false;
    }
    else if(extra_break_percent > 0 && ! _extra_breaking && rand_range(100) < extra_break_percent)
    {
        // abilities: a second row breaks at once
        _extra_breaking = true;
        _convert_garbage(gid);
        _extra_breaking = false;
    }
}

void board::_update_rise(const board_input& input)
{
    bool clearing = _any_clearing();

    if(_stop > 0)
    {
        if(input.raise && ! clearing)
        {
            _stop = 0;
        }
        else
        {
            --_stop;
        }
    }

    bool top_occupied = false;
    for(int y = 0; y <= hid; ++y)
    {
        if(! _row_empty(y))
        {
            top_occupied = true;
            break;
        }
    }

    // danger: the stack has reached the top and wants to rise
    _blocked = top_occupied && (_offset >> 8) >= 16;

    if(_blocked)
    {
        if(! clearing && _stop <= 0)
        {
            if(++_danger >= grace_frames)
            {
                _topout();
            }
        }
        return;
    }

    _danger = 0;

    if(clearing || _stop > 0)
    {
        return;
    }

    if(input.raise)
    {
        _offset += raise_speed << 8;
    }
    else
    {
        _offset += rise_rate;
    }

    if((_offset >> 8) >= 16)
    {
        if(! top_occupied && ! _any_garbage_falling())
        {
            _shift_up();
        }
        else
        {
            _offset = 16 << 8;
        }
    }
}

void board::_shift_up()
{
    for(int y = 0; y < rows - 1; ++y)
    {
        for(int x = 0; x < cols; ++x)
        {
            _cells[y][x] = _cells[y + 1][x];
        }
    }

    for(int x = 0; x < cols; ++x)
    {
        cell& c = _cells[rows - 1][x];
        zero(c);
        c.kind = cell_kind::block;
        c.type = uint8_t(_next[x]);
    }

    for(garbage_piece& p : _pieces)
    {
        if(p.active)
        {
            --p.y;
        }
    }

    if(_cursor_y > hid)
    {
        --_cursor_y;
    }

    _offset -= 16 << 8;
    _generate_next();
}

void board::_topout()
{
    board_event& e = _push_event(event_kind::topout);

    for(int y = 0; y <= hid; ++y)
    {
        for(int x = 0; x < cols; ++x)
        {
            cell& c = _cells[y][x];

            if(c.kind == cell_kind::block)
            {
                ++e.counts[c.type];
                ++e.total;
                if(e.cell_count < board_event::max_cells)
                {
                    e.cell_x[e.cell_count] = uint8_t(x);
                    e.cell_y[e.cell_count] = uint8_t(y);
                    e.cell_type[e.cell_count] = c.type;
                    ++e.cell_count;
                }
                zero(c);
            }
            else if(c.kind == cell_kind::garbage)
            {
                ++e.garbage;
                ++e.total;
                if(e.cell_count < board_event::max_cells)
                {
                    e.cell_x[e.cell_count] = uint8_t(x);
                    e.cell_y[e.cell_count] = uint8_t(y);
                    e.cell_type[e.cell_count] = 255;
                    ++e.cell_count;
                }
                zero(c);
            }
        }
    }

    // trim garbage pieces that were cut
    for(garbage_piece& p : _pieces)
    {
        if(! p.active)
        {
            continue;
        }

        if(p.y <= hid)
        {
            int bottom = p.y + p.h - 1;
            p.y = int8_t(hid + 1);
            p.h = int8_t(bottom - hid);

            if(p.h <= 0)
            {
                p.active = false;
            }
        }
    }

    _danger = 0;
    _stop = 45;
}

bool board::queue_garbage(int w, int h)
{
    if(_queued_count >= 8)
    {
        return false;
    }

    if(w > cols) w = cols;
    if(w < 1) w = 1;
    if(h < 1) h = 1;
    if(h > hid) h = hid;
    _queue[_queued_count++] = { int8_t(w), int8_t(h) };
    return true;
}

void board::_spawn_queued_garbage()
{
    if(_queued_count == 0)
    {
        return;
    }

    int slot = -1;
    for(int i = 0; i < max_pieces; ++i)
    {
        if(! _pieces[i].active)
        {
            slot = i;
            break;
        }
    }

    if(slot < 0)
    {
        return;
    }

    queued q = _queue[0];

    // A piece may only drop where it lands below the hidden rows: its top row must end up at the
    // top visible row (hid) or lower. So garbage never overflows on its own and never makes an
    // overflow take more than one line. A piece that is too tall for the room is shortened; if
    // there is no room anywhere it waits in the queue until the player clears some.
    int room[cols];
    int best_room = 0;

    for(int x0 = 0; x0 + q.w <= cols; ++x0)
    {
        int land = rows;   // first occupied row under the spawn area, over the piece's columns

        for(int x = x0; x < x0 + q.w; ++x)
        {
            for(int y = 0; y < land; ++y)
            {
                if(_cells[y][x].kind != cell_kind::empty)
                {
                    land = y;
                    break;
                }
            }
        }

        room[x0] = land - hid;   // rows hid .. land - 1
        if(room[x0] < 0) room[x0] = 0;
        if(room[x0] > best_room) best_room = room[x0];
    }

    if(best_room <= 0)
    {
        return;   // wait until there is room
    }

    // prefer spots where the whole piece fits; otherwise the roomiest spots
    int need = q.h < best_room ? q.h : best_room;
    int spots[cols];
    int spot_count = 0;

    for(int x0 = 0; x0 + q.w <= cols; ++x0)
    {
        if(room[x0] >= need)
        {
            spots[spot_count++] = x0;
        }
    }

    int x0 = spots[spot_count > 1 ? rand_range(spot_count) : 0];
    q.h = int8_t(need);

    // must fit in the hidden rows, starting at the top
    for(int y = 0; y < q.h; ++y)
    {
        for(int x = x0; x < x0 + q.w; ++x)
        {
            if(_cells[y][x].kind != cell_kind::empty)
            {
                return;   // wait until there is room
            }
        }
    }

    garbage_piece& p = _pieces[slot];
    p.active = true;
    p.state = gb_state::fall;
    p.x = int8_t(x0);
    p.y = 0;
    p.w = q.w;
    p.h = q.h;
    p.timer = 0;

    for(int y = 0; y < q.h; ++y)
    {
        for(int x = x0; x < x0 + q.w; ++x)
        {
            cell& c = _cells[y][x];
            zero(c);
            c.kind = cell_kind::garbage;
            c.gid = int8_t(slot);
        }
    }

    for(int i = 1; i < _queued_count; ++i)
    {
        _queue[i - 1] = _queue[i];
    }
    --_queued_count;
}

int board::_pick_type(const bool* present, int distinct, int x, bool for_next, int fill_y)
{
    int w[ptype::count];
    int total = 0;

    for(int t = 0; t < ptype::count; ++t)
    {
        int v = weights[t];

        if(v > 0 && ! present[t] && t != active_type && distinct >= max_distinct)
        {
            v = 0;
        }

        if(v > 0)
        {
            if(for_next)
            {
                // horizontal triple within the new row
                if(x >= 2 && _next[x - 1] == t && _next[x - 2] == t)
                {
                    v = 0;
                }

                // vertical triple when the row enters the board
                const cell& a = _cells[rows - 1][x];
                const cell& b = _cells[rows - 2][x];
                if(a.kind == cell_kind::block && b.kind == cell_kind::block && a.type == t && b.type == t)
                {
                    v = 0;
                }
            }
            else
            {
                if(x >= 2)
                {
                    const cell& a = _cells[fill_y][x - 1];
                    const cell& b = _cells[fill_y][x - 2];
                    if(a.kind == cell_kind::block && b.kind == cell_kind::block && a.type == t && b.type == t)
                    {
                        v = 0;
                    }
                }

                if(fill_y <= rows - 3)
                {
                    const cell& a = _cells[fill_y + 1][x];
                    const cell& b = _cells[fill_y + 2][x];
                    if(a.kind == cell_kind::block && b.kind == cell_kind::block && a.type == t && b.type == t)
                    {
                        v = 0;
                    }
                }
            }
        }

        w[t] = v;
        total += v;
    }

    if(total <= 0)
    {
        // fallback: any present type
        for(int t = 0; t < ptype::count; ++t)
        {
            if(present[t] || t == active_type)
            {
                return t;
            }
        }
        return active_type;
    }

    int r = rand_range(total);
    for(int t = 0; t < ptype::count; ++t)
    {
        if(r < w[t])
        {
            return t;
        }
        r -= w[t];
    }

    return active_type;
}

void board::_generate_next()
{
    bool present[ptype::count] = {};
    int distinct = 0;

    for(int y = 0; y < rows; ++y)
    {
        for(int x = 0; x < cols; ++x)
        {
            const cell& c = _cells[y][x];
            if(c.kind == cell_kind::block && ! present[c.type])
            {
                present[c.type] = true;
                ++distinct;
            }
        }
    }

    for(int x = 0; x < cols; ++x)
    {
        _next[x] = -1;
    }

    for(int x = 0; x < cols; ++x)
    {
        int t = _pick_type(present, distinct, x, true, 0);
        _next[x] = t;

        if(! present[t])
        {
            present[t] = true;
            ++distinct;
        }
    }
}

}

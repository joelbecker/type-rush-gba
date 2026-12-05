// Host-side tests for the puzzle board logic.
// Build: clang++ -std=c++20 -O1 -I include tests/test_board.cpp src/board.cpp -o build_host/test_board

#include <stdio.h>
#include <stdlib.h>
#include "board.h"

using namespace pz;

static int failures = 0;

#define CHECK(cond) do { if(!(cond)) { printf("FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond); ++failures; } } while(0)

static void setup(board& b)
{
    for(int t = 0; t < ptype::count; ++t)
    {
        b.weights[t] = 10;
    }
    b.init(42, 0);
    b.debug_clear();
    b.rise_rate = 0;
}

static void run(board& b, int frames, board_input in = {}, int* matches = nullptr, int* max_chain = nullptr)
{
    for(int i = 0; i < frames; ++i)
    {
        b.update(in);
        for(int e = 0; e < b.event_count(); ++e)
        {
            const board_event& ev = b.event(e);
            if(ev.kind == event_kind::match)
            {
                if(matches) ++*matches;
                if(max_chain && ev.chain > *max_chain) *max_chain = ev.chain;
            }
        }
        in.swap = false;
        in.move_x = 0;
        in.move_y = 0;
    }
}

static int count_blocks(const board& b)
{
    int n = 0;
    for(int y = 0; y < board::rows; ++y)
        for(int x = 0; x < board::cols; ++x)
            if(b.at(x, y).kind == cell_kind::block) ++n;
    return n;
}

static void print_board(const board& b)
{
    for(int y = board::hid - 2; y < board::rows; ++y)
    {
        for(int x = 0; x < board::cols; ++x)
        {
            const cell& c = b.at(x, y);
            char ch = '.';
            if(c.kind == cell_kind::block) ch = char('a' + c.type);
            if(c.kind == cell_kind::garbage) ch = '#';
            putchar(ch);
        }
        putchar('\n');
    }
    putchar('\n');
}

static void test_horizontal_match()
{
    board b;
    setup(b);
    int y = board::rows - 1;
    b.debug_set(0, y, 1);
    b.debug_set(1, y, 1);
    b.debug_set(2, y, 1);
    int matches = 0;
    run(b, 1, {}, &matches);
    CHECK(matches == 1);
    run(b, 200);
    CHECK(count_blocks(b) == 0);
}

static void test_pop_events()
{
    board b;
    setup(b);
    int y = board::rows - 1;
    for(int x = 0; x < 4; ++x) b.debug_set(x, y, 3);
    b.debug_set(0, y - 1, 3);
    b.debug_set(0, y - 2, 3);
    int pops = 0, matched = 0, group = -1, same_group = 1;
    for(int i = 0; i < 200; ++i)
    {
        b.update({});
        for(int e = 0; e < b.event_count(); ++e)
        {
            const board_event& ev = b.event(e);
            if(ev.kind == event_kind::match) { matched += ev.total; group = ev.group; }
            if(ev.kind == event_kind::pop) { ++pops; if(ev.group != group) same_group = 0; }
        }
    }
    CHECK(matched == 6);
    CHECK(pops == 6);
    CHECK(same_group == 1);
}

static void test_swap_match()
{
    board b;
    setup(b);
    int y = board::rows - 1;
    b.debug_set(0, y, 2);
    b.debug_set(1, y, 2);
    b.debug_set(2, y, 3);
    b.debug_set(3, y, 2);
    // cursor starts at x=2; move to bottom row
    board_input in;
    in.move_y = 10;
    run(b, 1, in);
    in = {};
    in.swap = true;   // swap x=2,3
    int matches = 0;
    run(b, 10, in, &matches);
    CHECK(matches == 1);
}

static void test_chain()
{
    board b;
    setup(b);
    int y = board::rows - 1;
    // bottom row: A A A ; above them a B at x=0, and B B at x=1..2 on row y-1? build classic chain:
    // row y   : 1 1 1 2 . .
    // row y-1 : 2 2 . . . .   -> after clearing, they fall: row y: 2 2 . 2 -> not adjacent. Use vertical.
    // column-based chain:
    // x=0: bottom 1, above 2
    // x=1: bottom 1, above 2
    // x=2: bottom 1
    // x=3: bottom 2
    b.debug_set(0, y, 1);
    b.debug_set(1, y, 1);
    b.debug_set(2, y, 1);
    b.debug_set(3, y, 2);
    b.debug_set(1, y - 1, 2);
    b.debug_set(2, y - 1, 2);
    b.debug_set(3, y - 1, 3);   // support for nothing, just filler
    int matches = 0;
    int max_chain = 0;
    run(b, 400, {}, &matches, &max_chain);
    CHECK(matches == 2);
    CHECK(max_chain == 2);
}

static void test_gravity()
{
    board b;
    setup(b);
    b.debug_set(3, board::hid + 2, 4);
    run(b, 60);
    CHECK(b.at(3, board::rows - 1).kind == cell_kind::block);
    CHECK(count_blocks(b) == 1);
}

static void test_garbage_break()
{
    board b;
    setup(b);
    int y = board::rows - 1;
    b.garbage_type = 5;
    b.queue_garbage(6, 1);
    run(b, 60);
    // garbage should have landed at the bottom row
    CHECK(b.at(0, y).kind == cell_kind::garbage);
    // place a match on top of it
    b.debug_set(0, y - 1, 1);
    b.debug_set(1, y - 1, 1);
    b.debug_set(2, y - 1, 1);
    run(b, 300);
    // garbage converted into blocks
    int garbage = 0;
    for(int x = 0; x < board::cols; ++x)
        if(b.at(x, y).kind == cell_kind::garbage) ++garbage;
    CHECK(garbage == 0);
    CHECK(count_blocks(b) >= 6 - 3);
}

static void test_topout()
{
    board b;
    setup(b);
    // fill visible board fully with a checker of non-matching types
    for(int y = board::hid; y < board::rows; ++y)
        for(int x = 0; x < board::cols; ++x)
            b.debug_set(x, y, ((x + y) % 2) + 2 * ((y / 2) % 2));
    b.rise_rate = 256 * 4;
    int topouts = 0;
    board_input in;
    for(int i = 0; i < 400; ++i)
    {
        b.update(in);
        for(int e = 0; e < b.event_count(); ++e)
            if(b.event(e).kind == event_kind::topout) ++topouts;
    }
    CHECK(topouts >= 1);
}

// garbage never lands with its top above the top visible row
static int highest_garbage_row(const board& b)
{
    for(int y = 0; y < board::rows; ++y)
        for(int x = 0; x < board::cols; ++x)
            if(b.at(x, y).kind == cell_kind::garbage) return y;
    return board::rows;
}

static void test_garbage_room_limit()
{
    // a tall stack: only 2 free visible rows above it
    board b;
    setup(b);
    for(int y = board::hid + 2; y < board::rows; ++y)
        for(int x = 0; x < board::cols; ++x)
            b.debug_set(x, y, ((x + y) % 2) + 2 * ((y / 2) % 2));
    b.queue_garbage(6, 4);
    run(b, 120);
    CHECK(b.pending_garbage() == 0);
    CHECK(highest_garbage_row(b) >= board::hid);
    int h = 0;
    for(int y = 0; y < board::rows; ++y)
        if(b.at(0, y).kind == cell_kind::garbage) ++h;
    CHECK(h == 2);   // shortened from 4 to fit

    // a full board: the drop waits
    board c;
    setup(c);
    for(int y = board::hid; y < board::rows; ++y)
        for(int x = 0; x < board::cols; ++x)
            c.debug_set(x, y, ((x + y) % 2) + 2 * ((y / 2) % 2));
    c.queue_garbage(3, 1);
    run(c, 120);
    CHECK(c.pending_garbage() == 1);
    CHECK(highest_garbage_row(c) == board::rows);

    // one open column region: a narrow piece goes there
    board d;
    setup(d);
    for(int y = board::hid; y < board::rows; ++y)
        for(int x = 0; x < board::cols; ++x)
            if(x >= 3 || y >= board::hid + 4)
                d.debug_set(x, y, ((x + y) % 2) + 2 * ((y / 2) % 2));
    d.queue_garbage(3, 2);
    run(d, 120);
    CHECK(d.pending_garbage() == 0);
    CHECK(d.at(0, board::hid + 3).kind == cell_kind::garbage);
    CHECK(highest_garbage_row(d) >= board::hid);
}

static void test_spawn_distinct_cap()
{
    // random play: board never exceeds max_distinct (+ active type allowance) on new rows
    board b;
    for(int t = 0; t < ptype::count; ++t) b.weights[t] = 10;
    b.active_type = 0;
    b.weights[0] = 30;
    b.max_distinct = 5;
    b.init(7, 24);
    b.rise_rate = 200;
    int max_seen = 0;
    int topouts = 0;
    for(int i = 0; i < 20000; ++i)
    {
        board_input in;
        in.move_x = (b.rand() % 3) - 1;
        in.move_y = (b.rand() % 3) - 1;
        in.swap = (b.rand() % 4) == 0;
        b.update(in);
        bool present[ptype::count] = {};
        int distinct = 0;
        for(int y = 0; y < board::rows; ++y)
            for(int x = 0; x < board::cols; ++x)
                if(b.at(x, y).kind == cell_kind::block && ! present[b.at(x, y).type])
                { present[b.at(x, y).type] = true; ++distinct; }
        if(distinct > max_seen) max_seen = distinct;
        for(int e = 0; e < b.event_count(); ++e)
            if(b.event(e).kind == event_kind::topout) ++topouts;
        if(i % 600 == 0) b.queue_garbage(3 + (i / 600) % 4, 1 + (i / 1800) % 2);
    }
    printf("  random play: max distinct %d, topouts %d\n", max_seen, topouts);
    CHECK(max_seen <= 6);
}

static void test_no_initial_matches()
{
    for(unsigned seed = 1; seed < 200; ++seed)
    {
        board b;
        for(int t = 0; t < ptype::count; ++t) b.weights[t] = 10;
        b.max_distinct = 5;
        b.init(seed, 26);
        int matches = 0;
        b.rise_rate = 0;
        run(b, 1, {}, &matches);
        CHECK(matches == 0);
        if(matches) { print_board(b); break; }
    }
}

static void test_convert_cursor()
{
    board b;
    setup(b);
    int y = board::rows - 1;
    b.debug_set(0, y, 1);
    b.debug_set(1, y, 1);
    b.debug_set(2, y, 2);
    b.debug_set(3, y, 3);
    board_input in;
    in.move_y = board::rows;   // clamps to the bottom row
    b.update(in);
    CHECK(b.cursor_x() == 2 && b.cursor_y() == y);
    CHECK(b.convert_cursor(1) == 2);
    CHECK(b.convert_cursor(1) == 0);   // already that type
    int matches = 0;
    run(b, 120, {}, &matches);
    CHECK(matches == 1);
    CHECK(count_blocks(b) == 0);

    // garbage and empty cells are left alone
    board g;
    setup(g);
    g.update(in);
    CHECK(g.convert_cursor(4) == 0);
}

int main()
{
    test_horizontal_match();
    test_pop_events();
    test_swap_match();
    test_chain();
    test_gravity();
    test_garbage_break();
    test_topout();
    test_garbage_room_limit();
    test_convert_cursor();
    test_no_initial_matches();
    test_spawn_distinct_cap();
    printf(failures ? "%d FAILURES\n" : "all tests passed\n", failures);
    return failures ? 1 : 0;
}

#include "common.h"

typedef struct { u8 pad0[0xF4]; u8 *p; } O_A;

/* localdecomp:start func_L39_00687508 */
/*
 * mp_menu_run_game_options: Opens screen 13, the extra game options page (object at +0x98),
 * with the values a2 to a4 and the twelve option values pointed to by p5 to p15, runs it, and
 * then writes the values it left back through the same pointers (func_L39_0069D260). Returns 0.
 */
void func_L39_0069D1F8(void *, s32, s32, s32, u32, u8, u32, u32, u32, u32, u32, u32, u32, u32, u32);
void func_L39_0069D260(void *s, u32 *p1, u8 *p2, u32 *p3, u32 *p4, u32 *p5,
                       u32 *p6, u32 *p7, u32 *p8, u32 *p9, u32 *p10, u32 *p11);
extern void func_L39_00687268(void *, s32);

s32 func_L39_00687508(void *manager, s32 a1, s32 rule_set, s32 map, s32 mode, u32 *no_vehicles, u8 *nodes, u32 *kill_limit,
                      u32 *teams, u32 *toggle, u32 *style, u32 *capture_limit, u32 *node_rule, u32 *option27, u32 *option28, u32 *names)
{
    void *screen = *(void **)((u8 *)manager + 0x98);

    if (screen != 0) {
        func_L39_0069D1F8(screen, rule_set, map, mode, *no_vehicles, *nodes, *kill_limit, *teams, *toggle, *style, *capture_limit, *node_rule, *option27, *option28, *names);
        func_L39_00687268(manager, 0xD);
        func_L39_0069D260(screen, no_vehicles, nodes, kill_limit, teams, toggle, style, capture_limit, node_rule, option27, option28, names);
    }
    return 0;
}
/* localdecomp:end func_L39_00687508 */

/* localdecomp:start func_L39_00687640 */
/*
 * mp_menu_run_ctf_options: Opens screen 39, the Capture the Flag options page (object at
 * +0x100), with the given settings (func_L39_006A04F8) and runs it.
 */
extern void func_L39_006A04F8(void *, s32, s32, s32, s32, s32, s32, s32, u8, u8, u8, u8, u8);
extern void func_L39_00687268(void *, s32);

void func_L39_00687640(u8 *manager, s32 mode, s32 minutes, s32 kill_limit, s32 nodes, s32 captures, s32 style, s32 weapons, u8 rule_four, u8 rule_two, u8 rule_three, u8 rule_six, u8 teams) {
    void *screen = *(void **)(manager + 0x100);
    if (screen != 0) {
        func_L39_006A04F8(screen, mode, minutes, kill_limit, nodes, captures, style, weapons, rule_four, rule_two, rule_three, rule_six, teams);
        func_L39_00687268(manager, 0x27);
    }
}
/* localdecomp:end func_L39_00687640 */

#include "common.h"
#include "names/us/levels/level_28.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L28_0039B910 (src/levels/28_aquatos_sewers/L28_0039B910.c) */
/* localdecomp:start func_L28_00399D10 */
extern u8 story_flags_us[];
extern s16 D_001A4DC0[];
extern s32 D_L28_001DE840_00399D10;
extern s32 help_record_97_flags[];
extern s32 D_001D545C_00399D10;
__asm__(".extern D_001D545C_00399D10, 16");
extern void hero_teleport(void *, void *, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern void help_show(s32, s32);

/* On first run (flag byte clear) places the hero at a fixed spot via `hero_teleport` and sets
 * state 1; in state 1, after 18000 ticks, shows help text 0xC9E unless a level-bit is already set. */
void aquatos_sewers_arrival_update_us(u8 *a0) {
    u8 *q = story_flags_us;
    f32 v[4];
    f32 w[4];
    s32 m, t;
    if (q[0x73] == 0) {
        if (a0[0x20] == 0) {
            a0[0x30] = 0xFF;
            v[0] = 474.54998779f;
            v[1] = 445.32998657f;
            v[2] = 972.21997070f;
            w[2] = -3.11999988f;
            hero_teleport(v, w, 0, 1);
            q[0x73] = 1;
            D_001A4DC0[0] = 240;
            moby_set_state(a0, 1, -1);
        }
    }
    if (a0[0x20] == 1) {
        if (D_L28_001DE840_00399D10 > 18000) {
            t = help_record_97_flags[0];
            m = 1 << D_001D545C_00399D10;
            if ((t & m) == 0) {
                help_show(0xC9E, 0x61);
            }
        }
    }
}
/* localdecomp:end func_L28_00399D10 */

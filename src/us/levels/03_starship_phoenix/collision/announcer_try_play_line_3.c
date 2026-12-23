#include "common.h"
#include "names/us/levels/level_03.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L03_003CBA20 (src/levels/03_starship_phoenix/L03_003CB5E0.c) */
extern u8 hero_position_us[];
extern s32 func_0037E0F0(void *, s32, s32);

/* localdecomp:start func_L03_003C9AF8 */
typedef struct {
    u8 pad0[0x40];
    s32 f40;
    s32 f44;
    u8 pad48[0x3C];
    s32 f84;
    s32 f88;
    s32 f8C;
    u8 pad90[4];
    s32 f94;
} PhoenixAnnouncerStateVars;
extern u8 phoenix_announcer_line_index[];
extern u8 item_owned_1e_us[];
extern u8 hero_position_us[];
extern s32 phoenix_announcer_line_crew_bits_us[];
extern s32 crew_present_mask_us;
__asm__(".extern D_L03_001DE898, 16");
__asm__(".extern D_00142757, 16");
__asm__(".extern D_00142CBE, 16");
extern void moby_set_state(void *, s32, s32);
extern void moby_change_state(void *, s32, s32);
extern s32 func_0037E208(s32, s32);
extern s32 func_0037E0F0(void *, s32, s32);
extern void phoenix_announcer_check_skill_points_us(void *);

/* Steps a moby: on the first call initialises its fields and picks a random timer, then picks state
 * 1 to 4 from hero point-in-cuboid tests and calls moby_set_state with it. */
void phoenix_announcer_update_state_us(void *a0) {
    PhoenixAnnouncerStateVars *s;
    s32 v;
    s32 i;
    s = *(PhoenixAnnouncerStateVars **)((u8 *)a0 + 0x68);
    if (*((u8 *)a0 + 0x20) == 0) {
        *((u8 *)a0 + 0x30) = 0xFF;
        s->f84 = 0x3F;
        i = phoenix_announcer_line_index[0];
        if ((((crew_present_mask_us >> phoenix_announcer_line_crew_bits_us[i]) ^ 1) & 1) != 0) {
            s->f94 = 1;
        }
        moby_set_state(a0, 1, -1);
        v = func_0037E208(0x4B0, 0x960);
        s->f40 = v;
    }
    v = 1;
    if (item_owned_1e_us[0] != 0) {
        if (func_0037E0F0(hero_position_us, s->f44, 0) != 0) {
            v = 2;
        } else if (func_0037E0F0(hero_position_us, s->f88, 0) != 0) {
            v = 3;
        }
    }
    if (func_0037E0F0(hero_position_us, s->f8C, 0) != 0) {
        v = 4;
    }
    moby_change_state(a0, v, -1);
    phoenix_announcer_check_skill_points_us(a0);
}
/* localdecomp:end func_L03_003C9AF8 */

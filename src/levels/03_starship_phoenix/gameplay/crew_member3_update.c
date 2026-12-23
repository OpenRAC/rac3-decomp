#include "common.h"
#include "names/levels/data_03.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_03.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L03_003B11C8 */
typedef struct {
    u8 p0[0x11C];
    s32 f11C;
    u8 p120[8];
    s32 f128;
} CrewMember3Vars;

extern s32 game_mode_current;
__asm__(".extern D_L03_001D6694, 16");
extern s32 D_00142C40[];
__asm__(".extern D_00142C40, 16");
extern u8 item_owned_1e_us[];
__asm__(".extern D_00142CBE, 16");
extern s32 game_mode_in_cutscene();
extern void moby_anim_blend(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern void moby_remove(void *);
extern s32 timer_tick(void *);
extern f32 rand_range(f32, f32);
extern s32 rand_below(s32);
extern s32 moby_state_entered(void *);
extern s32 rand_int(s32, s32);
extern void crew_member_look_at(void *);
extern void crew_member3_attach(void *);

/* Update for a second ship character: hidden in mode 2 or during cutscenes, removed on state 0
   unless a progress flag is set. Plays random idle and gesture animations, then turns its head
   and runs `crew_member3_attach`. */
void crew_member3_update(u8 *moby) {
    CrewMember3Vars *pvars = *(CrewMember3Vars **)(moby + 0x68);
    s32 anim;
    unsigned long word;

    if (game_mode_current == 2) {
        moby[0x31] = 0;
        *(u16 *)(moby + 0x34) |= 1;
        return;
    }
    if (game_mode_in_cutscene() == 0) {
        word = D_00142C40[0];
        if (((word >> 1) & 1) == 0) {
            moby[0x31] = 1;
            *(u16 *)(moby + 0x34) &= 0xFFFE;
        }
    }
    switch (moby[0x20]) {
    case 0:
        if (item_owned_1e_us[0] != 0) {
            *(f32 *)(moby + 0x2C) = *(f32 *)(*(u8 **)(moby + 0x24) + 0x24) * 1.25f;
            if (moby[0x43] != 0) {
                moby_anim_blend(moby, 0, 0, 8);
            }
            moby_set_state(moby, 1, -1);
        } else {
            moby_remove(moby);
            return;
        }
    case 1:
        if (timer_tick(&pvars->f11C) != 0) {
            pvars->f11C = (rand_range(1200.0f, 2400.0f) * 5.0f + 2.0f) / 6.0f;
            anim = rand_below(3) == 0;
            if (moby[0x43] != anim) {
                moby_anim_blend(moby, anim, 0, 8);
            }
            moby_set_state(moby, 2, -1);
        }
        break;
    case 2:
        if ((moby[0x60] & 2) != 0) {
            if (moby[0x43] != 0) {
                moby_anim_blend(moby, 0, 0, 8);
            }
            moby_set_state(moby, 1, -1);
        }
        break;
    case 3:
        if (moby_state_entered(moby) != 0) {
            if (moby[0x43] != 0) {
                moby_anim_blend(moby, 0, 0, 8);
            }
            pvars->f128 = (rand_int(600, 800) * 5 + 2) / 6;
        }
        if (timer_tick(&pvars->f128) != 0) {
            pvars->f128 = (rand_int(600, 800) * 5 + 2) / 6;
            if (moby[0x43] != 1) {
                moby_anim_blend(moby, 1, 0, 0x11);
            }
        }
        if ((moby[0x60] & 2) != 0) {
            if (moby[0x43] != 0) {
                moby_anim_blend(moby, 0, 0, 0x11);
            }
        }
        break;
    case 5:
        if (moby_state_entered(moby) != 0) {
            if (moby[0x43] != 2) {
                moby_anim_blend(moby, 2, 0, 8);
            }
        }
        break;
    case 4:
        if (moby_state_entered(moby) != 0) {
            if (moby[0x43] != 3) {
                moby_anim_blend(moby, 3, 0, 8);
            }
        }
        break;
    case 6:
        if (moby_state_entered(moby) != 0) {
            if (moby[0x43] != 4) {
                moby_anim_blend(moby, 4, 0, 8);
            }
        }
        break;
    }
    crew_member_look_at(moby);
    crew_member3_attach(moby);
}
/* localdecomp:end func_L03_003B11C8 */

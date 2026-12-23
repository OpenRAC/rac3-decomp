#include "names/levels/frontbin.h"
#include "names/levels/level_06.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l06_0021cb00.h"
#include "names/variants/levels/shared/gameplay/megabot_init.h"
#include "vu0.h"
#include "common.h"

/* declared by functions of L06_003506E0.c, which this file was cut from */
extern void megabot_place_turret(void *arg0, u8 *arg1);
typedef struct {
    u8 pad0[32];
    u8 state;
    u8 pad1[52 - 33];
    u16 flags;
    u8 pad2[104 - 54];
    void *vars;
} MegabotMoby;
extern void megabot_init(MegabotMoby *, void *);

/* localdecomp:start func_L06_00350788 */
extern void *map_path_table[];
extern void megabot_path_marks(MegabotMoby *, void *);
extern void *moby_spawn(s32, s32);
extern void megabot_double_scale(void *, void *);
extern void moby_update_bounds(void *);
extern void walker_set_params(void *, f32, f32, f32, f32);
extern void path_locate(void *, void *, void *, void *);
extern void fill_words(void *, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern void moby_anim_blend_with_part(u8 *, u8 *, s32, s32, s32);
extern void moby_sounds_stop(void *, s32);

/* Sets up a new Megabot: finds its path, spawns the turret part moby (class 0x169B), fills in
   health (150 by default), hit reaction and movement settings, and chooses the starting state
   and animation. With +0x26C set it starts hidden in state 6. */
void megabot_init(MegabotMoby *m, void *pvars_arg) {
    u8 *pvars = pvars_arg;
    u8 *moby_bytes = (u8 *)m;
    s32 start_hidden;

    if (*(s32 *)(pvars + 0x270) != 0) {
        *(s32 *)(pvars + 0x358) = 0;
        *(s32 *)(pvars + 0x338) = 0;
    } else {
        *(void **)(pvars + 0x358) = map_path_table[*(s32 *)(pvars + 0x300)];
        megabot_path_marks(m, pvars);
    }
    moby_bytes[0x30] = 0x80;
    *(s16 *)(moby_bytes + 0x32) = 0x40;
    (*(u8 **)(moby_bytes + 0x24))[0x46] = 5;
    {
        u8 *turret = moby_spawn(0x169B, 0x80);
        *(u8 **)(pvars + 0x260) = turret;
        *(u8 **)(pvars + 0x240) = turret;
    }
    megabot_double_scale(m, pvars);
    *(MegabotMoby **)(*(u8 **)(pvars + 0x260) + 0xB8) = m;
    *(long *)(*(u8 **)(pvars + 0x260) + 0x38) = *(long *)(moby_bytes + 0x38);
    megabot_place_turret(m, pvars);
    moby_update_bounds(*(u8 **)(pvars + 0x260));
    *(s16 *)(*(u8 **)(pvars + 0x260) + 0x32) = 0x40;
    *(*(u8 **)(pvars + 0x260) + 0x30) = 0x80;
    *(u16 *)(*(u8 **)(pvars + 0x260) + 0x34) |= 0x100;
    *(s32 *)(pvars + 0x370) = 0;
    *(s32 *)(pvars + 0x374) = 0;
    pvars[0x58] = 0x28;
    pvars[0x5A] = 0x28;
    *(f32 *)(pvars + 0x40) = 4.0f;
    pvars[0x3A] = 8;
    pvars[0x3E] = 1;
    pvars[0x3F] = 0;
    pvars[0x39] = 0;
    pvars[0x38] = 2;
    if (*(s16 *)(pvars + 0x34) == 0) {
        *(s16 *)(pvars + 0x34) = 150;
        *(f32 *)(pvars + 0x30) = 150.0f;
    }
    if (pvars[0x44] == 0) {
        pvars[0x44] = 2;
    }
    if (pvars[0x45] == 0) {
        pvars[0x45] = 5;
    }
    pvars[0x159] = 5;
    *(f32 *)(pvars + 0x70) = 1.2f;
    *(f32 *)(pvars + 0x74) = 1.2f;
    *(f32 *)(pvars + 0x78) = 1.0f;
    *(f32 *)(pvars + 0x7C) = 1.5f;
    *(f32 *)(pvars + 0x80) = 1.3962634f;
    *(f32 *)(pvars + 0xA0) = 0.34906584f;
    *(f32 *)(pvars + 0xA4) = 0.5f;
    *(f32 *)(pvars + 0x9C) = 0.00392f;
    *(u32 *)(pvars + 0xA8) |= 0x80;
    pvars[0x158] = 0x14;
    walker_set_params(m, 0.0056000003f, 0.10000001f, 0.010053097f, 0.25132743f);
    *(s32 *)(pvars + 0x394) = 0;
    *(s32 *)(pvars + 0x398) = 0;
    pvars[0x1A8] = 0xFF;
    pvars[0x171] = 0xFF;
    pvars[0x1D7] = 1;
    *(f32 *)(pvars + 0x1B8) = 0.1f;
    *(f32 *)(pvars + 0x1BC) = 0.2f;
    if (*(s32 *)(pvars + 0x270) == 0) {
        path_locate(*(void **)(pvars + 0x358), moby_bytes + 0x10, pvars + 0x344, pvars + 0x348);
    }
    *(s32 *)(pvars + 0x350) = 0;
    *(s32 *)(pvars + 0x324) = 0;
    *(s32 *)(pvars + 0x330) = 0;
    *(s32 *)(pvars + 0x334) = 0;
    *(s32 *)(pvars + 0x384) = 0;
    *(s32 *)(pvars + 0x388) = 0;
    *(void **)(pvars + 0x4B0) = m;
    *(void **)(pvars + 0x4B4) = pvars;
    *(void **)(pvars + 0x4B8) = pvars + 0x220;
    *(f32 *)(pvars + 0x4C4) = *(f32 *)(pvars + 0x310);
    *(f32 *)(pvars + 0x4C8) = *(f32 *)(pvars + 0x314);
    *(f32 *)(pvars + 0x4CC) = *(f32 *)(pvars + 0x304);
    *(void **)(pvars + 0x4D0) = m;
    *(void **)(pvars + 0x4D4) = pvars;
    *(void **)(pvars + 0x4D8) = pvars + 0x220;
    *(f32 *)(pvars + 0x4E4) = *(f32 *)(pvars + 0x318);
    *(f32 *)(pvars + 0x4E8) = *(f32 *)(pvars + 0x31C);
    *(f32 *)(pvars + 0x4EC) = *(f32 *)(pvars + 0x304);
    *(void **)(pvars + 0x4F0) = pvars + 0x4A0;
    *(void **)(pvars + 0x4F4) = pvars + 0x364;
    *(void **)(pvars + 0x4F8) = pvars + 0x368;
    *(s32 *)(pvars + 0x360) = 0;
    fill_words(pvars + 0x3A0, 0, 0x80);
    fill_words(pvars + 0x420, 0, 0x80);
    start_hidden = *(s32 *)(pvars + 0x26C);
    if (start_hidden != 0) {
        if (start_hidden >= 2) {
            *(s32 *)(pvars + 0x26C) = 1;
        } else if (start_hidden < 0) {
            *(s32 *)(pvars + 0x26C) = 0;
        }
        moby_set_state(m, 1, 6);
        moby_anim_blend_with_part(moby_bytes, pvars, 0, 0, 0);
        m->flags = (m->flags | 0x41) & ~0x1000;
        *(s32 *)(moby_bytes + 0x98) = 0;
        moby_sounds_stop(m, 1);
        *(u16 *)(*(u8 **)(pvars + 0x260) + 0x34) |= 0x41;
        *(u16 *)(*(u8 **)(pvars + 0x260) + 0x34) &= ~0x1000;
        *(s32 *)(*(u8 **)(pvars + 0x260) + 0x98) = 0;
        moby_sounds_stop(*(u8 **)(pvars + 0x260), 1);
    } else if (*(s32 *)(pvars + 0x27C) != 0) {
        moby_set_state(m, 1, 4);
        moby_anim_blend_with_part(moby_bytes, pvars, 2, 0, 0);
    } else {
        moby_set_state(m, 1, 0);
        moby_anim_blend_with_part(moby_bytes, pvars, 0, 0, 0);
    }
}
/* localdecomp:end func_L06_00350788 */

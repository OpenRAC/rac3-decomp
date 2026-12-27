#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l06_0021cb00.h"
#include "names/variants/levels/shared/gameplay/megabot_init.h"
#include "structs/moby.h"
#include "vu0.h"
#include "common.h"
#include "structs/shared_gameplay_records.h"

/* declared by functions of L06_003506E0.c, which this file was cut from */
extern void megabot_place_turret(void *arg0, u8 *arg1);
extern void megabot_init(struct Moby *, void *);

/* localdecomp:start func_L06_00350788 */
extern void *map_path_table[];
extern void megabot_path_marks(struct Moby *, void *);
extern struct Moby *moby_spawn(s32, s32);
extern void megabot_double_scale(void *, void *);
extern void moby_update_bounds(void *);
extern void walker_set_params(void *, f32, f32, f32, f32);
extern void path_locate(void *, void *, void *, void *);
extern void fill_words(void *, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern void moby_anim_blend_with_part(struct Moby *, u8 *, s32, s32, s32);
extern void moby_sounds_stop(void *, s32);

/* Sets up a new Megabot: finds its path, spawns the turret part moby (class 0x169B), fills in
   health (150 by default), hit reaction and movement settings, and chooses the starting state
   and animation. With +0x26C set it starts hidden in state 6. */
void megabot_init(struct Moby *m, void *pvars_arg) {
    struct MegabotVars4 *pvars = pvars_arg;
    struct Moby *moby_bytes = m;
    s32 start_hidden;

    if (pvars->unk_270 != 0) {
        pvars->unk_358 = 0;
        pvars->unk_338 = 0;
    } else {
        pvars->unk_358 = map_path_table[pvars->unk_300];
        megabot_path_marks(m, pvars);
    }
    moby_bytes->update_dist = 0x80;
    moby_bytes->draw_dist = 0x40;
    moby_bytes->pclass->kind = 5;
    {
        struct Moby *turret = moby_spawn(0x169B, 0x80);
        pvars->unk_260 = turret;
        pvars->unk_240 = turret;
    }
    megabot_double_scale(m, pvars);
    ((struct MegabotRecord3 *)pvars->unk_260)->unk_B8 = m;
    ((struct MegabotRecord3 *)pvars->unk_260)->light = moby_bytes->light;
    megabot_place_turret(m, pvars);
    moby_update_bounds(pvars->unk_260);
    ((struct MegabotRecord3 *)pvars->unk_260)->unk_32 = 0x40;
    *(((u8 *)pvars->unk_260) + 0x30) = 0x80;
    ((struct MegabotRecord3 *)pvars->unk_260)->unk_34 |= 0x100;
    pvars->unk_370 = 0;
    pvars->unk_374 = 0;
    pvars->unk_58 = 0x28;
    pvars->unk_5A = 0x28;
    pvars->unk_40 = 4.0f;
    pvars->unk_3A = 8;
    pvars->unk_3E = 1;
    pvars->unk_3F = 0;
    pvars->unk_39 = 0;
    pvars->unk_38 = 2;
    if (pvars->unk_34 == 0) {
        pvars->unk_34 = 150;
        pvars->unk_30 = 150.0f;
    }
    if (pvars->unk_44 == 0) {
        pvars->unk_44 = 2;
    }
    if (pvars->unk_45 == 0) {
        pvars->unk_45 = 5;
    }
    pvars->unk_159 = 5;
    pvars->unk_70 = 1.2f;
    pvars->unk_74 = 1.2f;
    pvars->unk_78 = 1.0f;
    pvars->unk_7C = 1.5f;
    pvars->unk_80 = 1.3962634f;
    pvars->unk_A0 = 0.34906584f;
    pvars->unk_A4 = 0.5f;
    pvars->unk_9C = 0.00392f;
    pvars->unk_A8 |= 0x80;
    pvars->unk_158 = 0x14;
    walker_set_params(m, 0.0056000003f, 0.10000001f, 0.010053097f, 0.25132743f);
    pvars->unk_394 = 0;
    pvars->unk_398 = 0;
    pvars->unk_1A8 = 0xFF;
    pvars->unk_171 = 0xFF;
    pvars->unk_1D7 = 1;
    pvars->unk_1B8 = 0.1f;
    pvars->unk_1BC = 0.2f;
    if (pvars->unk_270 == 0) {
        path_locate(pvars->unk_358, &moby_bytes->position, &pvars->unk_33C[8], &pvars->unk_33C[12]);
    }
    pvars->unk_350 = 0;
    pvars->unk_324 = 0;
    pvars->unk_330 = 0;
    pvars->unk_334 = 0;
    pvars->unk_384 = 0;
    pvars->unk_388 = 0;
    pvars->unk_4B0 = m;
    pvars->unk_4B4 = pvars;
    pvars->unk_4B8 = pvars->unk_220;
    pvars->unk_4C4 = pvars->unk_310;
    pvars->unk_4C8 = pvars->unk_314;
    pvars->unk_4CC = pvars->unk_304;
    pvars->unk_4D0 = m;
    pvars->unk_4D4 = pvars;
    pvars->unk_4D8 = pvars->unk_220;
    pvars->unk_4E4 = pvars->unk_318;
    pvars->unk_4E8 = pvars->unk_31C;
    pvars->unk_4EC = pvars->unk_304;
    pvars->unk_4F0 = pvars->unk_4A0;
    pvars->unk_4F4 = pvars->unk_364;
    pvars->unk_4F8 = pvars->unk_368;
    pvars->unk_360 = 0;
    fill_words(&pvars->unk_39C[4], 0, 0x80);
    fill_words(&pvars->unk_39C[132], 0, 0x80);
    start_hidden = pvars->unk_26C;
    if (start_hidden != 0) {
        if (start_hidden >= 2) {
            pvars->unk_26C = 1;
        } else if (start_hidden < 0) {
            pvars->unk_26C = 0;
        }
        moby_set_state(m, 1, 6);
        moby_anim_blend_with_part(moby_bytes, pvars, 0, 0, 0);
        m->mode_flags = (m->mode_flags | 0x41) & ~0x1000;
        moby_bytes->collision = 0;
        moby_sounds_stop(m, 1);
        ((struct MegabotRecord3 *)pvars->unk_260)->unk_34 |= 0x41;
        ((struct MegabotRecord3 *)pvars->unk_260)->unk_34 &= ~0x1000;
        ((struct MegabotRecord3 *)pvars->unk_260)->unk_98 = 0;
        moby_sounds_stop(pvars->unk_260, 1);
    } else if (pvars->unk_27C != 0) {
        moby_set_state(m, 1, 4);
        moby_anim_blend_with_part(moby_bytes, pvars, 2, 0, 0);
    } else {
        moby_set_state(m, 1, 0);
        moby_anim_blend_with_part(moby_bytes, pvars, 0, 0, 0);
    }
}
/* localdecomp:end func_L06_00350788 */

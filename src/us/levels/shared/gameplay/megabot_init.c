#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"

#include "vu0.h"
#include "structs/moby.h"
#include "structs/shared_gameplay_records.h"
extern void megabot_place_turret(void *arg0, u8 *arg1);
extern void megabot_init_us(struct Moby *, void *);

/* localdecomp:start func_L06_0034FA90 */
extern void *D_L06_0021CB00_0034FA90[];
extern void func_L06_00350718_0034FA90(struct Moby *, void *);
extern struct Moby *moby_spawn_us(s32, s32);
extern void megabot_double_scale(void *, void *);
extern void moby_update_bounds_us(void *);
extern void walker_set_params(void *, f32, f32, f32, f32);
extern void path_locate(void *, void *, void *, void *);
extern void fill_words_us(void *, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern void moby_anim_blend_with_part(u8 *, u8 *, s32, s32, s32);
extern void moby_sounds_stop(void *, s32);

/* Sets up a new Megabot: finds its path, spawns the turret part moby (class 0x169B), fills in
   health (150 by default), hit reaction and movement settings, and chooses the starting state and
   animation. With +0x26C set it starts hidden in state 6. */
void megabot_init_us(struct Moby *m, void *vars) {
    struct MegabotVars4 *v = vars;
    struct Moby *mb = m;
    s32 n;

    if (v->unk_270 != 0) {
        v->unk_358 = 0;
        v->unk_338 = 0;
    } else {
        v->unk_358 = D_L06_0021CB00_0034FA90[v->path_index];
        func_L06_00350718_0034FA90(m, v);
    }
    mb->update_dist = 0x80;
    mb->draw_dist = 0x40;
    (((u8 *)mb->pclass))[0x46] = 5;
    {
        struct Moby *ship = moby_spawn_us(0x169B, 0x80);
        v->turret = ship;
        v->unk_240 = ship;
    }
    megabot_double_scale(m, v);
    ((struct MegabotRecord3 *)v->turret)->unk_B8 = m;
    ((struct MegabotRecord3 *)v->turret)->light = mb->light;
    megabot_place_turret(m, v);
    moby_update_bounds_us(v->turret);
    ((struct MegabotRecord3 *)v->turret)->unk_32 = 0x40;
    *(((u8 *)v->turret) + 0x30) = 0x80;
    ((struct MegabotRecord3 *)v->turret)->unk_34 |= 0x100;
    v->unk_370 = 0;
    v->unk_374 = 0;
    v->unk_58 = 0x28;
    v->unk_5A = 0x28;
    v->unk_40 = 4.0f;
    v->unk_3A = 8;
    v->unk_3E = 1;
    v->unk_3F = 0;
    v->unk_39 = 0;
    v->unk_38 = 2;
    if (v->unk_34 == 0) {
        v->unk_34 = 150;
        v->unk_30 = 150.0f;
    }
    if (v->unk_44 == 0) {
        v->unk_44 = 2;
    }
    if (v->unk_45 == 0) {
        v->unk_45 = 5;
    }
    v->unk_159 = 5;
    v->unk_70 = 1.2f;
    v->unk_74 = 1.2f;
    v->unk_78 = 1.0f;
    v->unk_7C = 1.5f;
    v->unk_80 = DEG_TO_RAD(80.0f);
    v->unk_A0 = DEG_TO_RAD(20.0f);
    v->unk_A4 = 0.5f;
    v->unk_9C = 0.0027222223f;
    v->unk_A8 |= 0x80;
    v->unk_158 = 0x14;
    walker_set_params(m, 0.003888889f, 0.083333336f, DEG_TO_RAD(24.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(720.0f) * NTSC_FRAME_TIME);
    v->unk_394 = 0;
    v->unk_398 = 0;
    v->unk_1A8 = 0xFF;
    v->unk_171 = 0xFF;
    v->unk_1D7 = 1;
    v->unk_1B8 = 0.1f;
    v->unk_1BC = 0.2f;
    if (v->unk_270 == 0) {
        path_locate(v->unk_358, &mb->position, &v->unk_33C[8], &v->unk_33C[12]);
    }
    v->unk_350 = 0;
    v->unk_324 = 0;
    v->unk_330 = 0;
    v->unk_334 = 0;
    v->unk_384 = 0;
    v->unk_388 = 0;
    v->unk_4B0 = m;
    v->unk_4B4 = v;
    v->unk_4B8 = v->unk_220;
    v->unk_4C4 = v->unk_310;
    v->unk_4C8 = v->unk_314;
    v->unk_4CC = v->unk_304;
    v->unk_4D0 = m;
    v->unk_4D4 = v;
    v->unk_4D8 = v->unk_220;
    v->unk_4E4 = v->unk_318;
    v->unk_4E8 = v->unk_31C;
    v->unk_4EC = v->unk_304;
    v->unk_4F0 = v->unk_4A0;
    v->unk_4F4 = v->unk_364;
    v->unk_4F8 = v->unk_368;
    v->unk_360 = 0;
    fill_words_us(&v->unk_39C[4], 0, 0x80);
    fill_words_us(&v->unk_39C[132], 0, 0x80);
    n = v->unk_26C;
    if (n != 0) {
        if (n >= 2) {
            v->unk_26C = 1;
        } else if (n < 0) {
            v->unk_26C = 0;
        }
        moby_set_state(m, 1, 6);
        moby_anim_blend_with_part(mb, v, 0, 0, 0);
        m->mode_flags = (m->mode_flags | 0x41) & ~0x1000;
        mb->collision = 0;
        moby_sounds_stop(m, 1);
        ((struct MegabotRecord3 *)v->turret)->unk_34 |= 0x41;
        ((struct MegabotRecord3 *)v->turret)->unk_34 &= ~0x1000;
        ((struct MegabotRecord3 *)v->turret)->unk_98 = 0;
        moby_sounds_stop(v->turret, 1);
    } else if (v->unk_27C != 0) {
        moby_set_state(m, 1, 4);
        moby_anim_blend_with_part(mb, v, 2, 0, 0);
    } else {
        moby_set_state(m, 1, 0);
        moby_anim_blend_with_part(mb, v, 0, 0, 0);
    }
}
/* localdecomp:end func_L06_0034FA90 */

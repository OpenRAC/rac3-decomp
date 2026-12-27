#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/globals_gameplay.h"
#include "structs/weapons_types.h"
#include "structs/moby.h"

/*
 * NTSC-U version of `small_carrier_init` in src/levels/01_veldin/weapons/small_carrier_update.c.
 * Constants changed from PAL to NTSC-U: 0.0004 -> 0.000277778; 0.02 -> 0.0166667; 0.00392 ->
 * 0.00272222.
 */
extern struct MapPathTable *map_path_table_veldin_us[];
extern int small_carrier_init_us(void *);

/* localdecomp:start func_L01_003BC160 */
#include "vu0.h"
extern f32 rand_angle_us(void);
extern void walker_set_params(void *, f32, f32, f32, f32);
extern void vec3_cross_us(void *, void *, void *);
extern f32 fast_atan2_us(f32, f32);
extern void *class_vtable_get_kind0(s32, s32);
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);

/* Initialises a walker moby: sets its state-flag bytes and movement tuning, calls
 * walker_set_params, snaps it to the start of its route if it has one, then calls moby_set_state
 * with state 1. Returns 0. */
int small_carrier_init_us(void *arg) {
    struct Moby *m = arg;
    SmallCarrierInitVars *p = (SmallCarrierInitVars *)m->pvar;
    m->scale = m->pclass->scale;
    p->angle = rand_angle_us();
    m->bangles = 0x1F;
    p->unk_190 = 0.5f;
    p->unk_1D7 = 1;
    p->unk_171 = 2;
    p->unk_1A8 = 0xFF;
    p->unk_172 = 2;
    p->unk_1D8 = 2;
    p->unk_1D9 = 2;
    p->unk_1DA = 0;
    p->unk_194 = 0.5f;
    p->unk_7C = 1.0f;
    p->unk_170 = 8;
    p->unk_19C = 0.15f;
    p->unk_1DB = 0xFF;
    p->unk_70 = 0.9f;
    p->unk_74 = 0.05f;
    p->unk_78 = 0.5f;
    p->unk_80 = 0.7853982f;
    p->unk_A0 = 0.34906584f;
    p->unk_A8 |= 4;
    p->unk_9C = 0.00272222236f;
    walker_set_params(m, p->unk_338 * 0.000277777785f, p->unk_334 * 0.0166666675f,
                      p->unk_338 * 0.017453292f * 0.000277777785f, p->unk_334 * 0.017453292f * 0.0166666675f);
    p->unk_58 = 0x14;
    p->unk_5A = 0xE;
    if (p->unk_34 == 0) {
        p->unk_34 = 4;
        p->unk_30 = 4.0f;
    }
    p->unk_40 = 0.75f;
    p->unk_38 = 2;
    p->unk_39 = 1;
    p->unk_3E = 1;
    p->unk_3F = 0;
    p->unk_64 = 0;
    if (p->map_path_index != -1) {
        vu0_v4 *b = (vu0_v4 *)map_path_table_veldin_us[p->map_path_index];
        vu0_v4 up;
        vu0_v4 d;
        vu0_v4 out;
        m->position = b[1];
        *(vu0_q *)&up = 0;
        up.z = 1.0f;
        if (p->unk_32E == 0) vec_sub_ba(&d, &b[*(s32 *)b], &b[1]);
        else vec_sub_ab(&d, &b[1], &b[*(s32 *)b]);
        vec3_cross_us(&out, &d, &up);
        m->rotation.z = fast_atan2_us(out.x, out.y);
        p->rot = m->rotation;
    }
    p->unk_5E = 0;
    p->unk_5F = 0;
    p->unk_32C = 0;
    p->unk_330 = 0;
    if (p->unk_240 > 0) {
        SmallCarrierInitIface *r = class_vtable_get_kind0(0x19E1, 0x6C);
        p->unk_240 = -1;
        if (m->cur_seq != 1) moby_anim_blend_us(m, 1, 0, 0);
        p->unk_24E = 7;
        p->unk_24F = 2;
        r->unk_00(m);
    } else {
        moby_set_state(m, 1, 0);
    }
    return 0;
}
/* localdecomp:end func_L01_003BC160 */

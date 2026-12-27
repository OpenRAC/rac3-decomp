#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"

/*
 * NTSC-U version of `carrier_init` in src/levels/01_veldin/enemies/carrier_update.c. Constants
 * changed from PAL to NTSC-U: 0.00392 -> 0.00272222; 0.0024 -> 0.00166667; 0.16 -> 0.133333;
 * 0.0100531 -> 0.00698132; 0.251327 -> 0.20944.
 */
#include "vu0.h"
#include "structs/globals_gameplay.h"
#include "structs/enemies_types.h"
extern struct MapPathTable *map_path_table_veldin_us[];
extern s32 carrier_init_us(void *);

/* localdecomp:start func_L01_003AF0D0 */
extern f32 rand_angle_us(void);
extern void walker_set_params(void *, f32, f32, f32, f32);
extern void vec3_cross_us(void *, void *, void *);
extern f32 fast_atan2_us(f32, f32);
extern f32 vec_length_us(void *);
extern void vec_set_length_us(void *, void *, f32);
extern void moby_set_state(void *, s32, s32);

/* Initialises a moby's variables on spawn: sets its flags, sizes, speeds and timers, optionally
 * places and orients it from a path of points (lowering z by 5 if flagged), then sets state 1 with
 * moby_set_state. */
s32 carrier_init_us(void *arg) {
    struct Moby *m = arg;
    CarrierInitVars *p = (CarrierInitVars *)m->pvar;
    p->angle = rand_angle_us();
    m->update_dist = 0x32;
    m->bangles = 0x1F;
    p->unk_1A8 = 0xFF;
    p->unk_17C = 0;
    p->unk_180 = 0;
    p->unk_190 = 0.5f;
    p->unk_1D7 = 1;
    p->unk_194 = 0.5f;
    p->unk_171 = 2;
    p->unk_172 = 2;
    p->unk_1D8 = 2;
    p->unk_1DA = 0;
    p->unk_7C = 1.0f;
    p->unk_A4 = 1.0f;
    p->unk_170 = 0xD;
    p->unk_19C = 0.15f;
    p->unk_1D9 = 2;
    p->unk_1DB = 0xFF;
    p->unk_70 = 0.9f;
    p->unk_74 = 0.05f;
    p->unk_78 = 0.5f;
    p->unk_80 = 0.7853982f;
    p->unk_A0 = 0.34906584f;
    p->unk_A8 |= 4;
    p->unk_9C = 0.00272222236f;
    walker_set_params(m, 0.00166666671f, 0.13333334f, 0.00698131742f, 0.209439531f);
    p->unk_58 = 0x14;
    p->unk_5A = 0xE;
    if (p->unk_34 == 0) {
        p->unk_34 = 4;
        p->unk_30 = 4.0f;
    }
    if (p->unk_44 == 0) p->unk_44 = 1;
    p->unk_40 = 0.75f;
    p->unk_39 = 1;
    p->unk_3E = 3;
    p->unk_3F = 0;
    p->unk_64 = 0;
    p->unk_66 = 0;
    if (p->unk_2F0 != -1) {
        p->unk_2F4 = 0;
        m->collision = 0;
        m->position.z -= 5.0f;
    }
    if (p->map_path_index != -1) {
        vu0_v4 *b = (vu0_v4 *)map_path_table_veldin_us[p->map_path_index];
        vu0_v4 up;
        vu0_v4 d;
        vu0_v4 out;
        m->position = b[1];
        *(vu0_q *)&up = 0;
        up.z = 1.0f;
        if (p->unk_34C == 0) vec_sub_ba(&d, &b[*(s32 *)b], &b[1]);
        else vec_sub_ab(&d, &b[1], &b[*(s32 *)b]);
        vec3_cross_us(&out, &d, &up);
        m->rotation.z = fast_atan2_us(out.x, out.y);
        p->rot = m->rotation;
        vec_sub_ab(&d, &b[1], &b[*(s32 *)b]);
        vec_set_length_us(&d, &d, vec_length_us(&d) * 0.5f);
        vec_add_ba(&d, &b[*(s32 *)b], &d);
        m->position = d;
    }
    p->pos = m->position;
    moby_set_state(m, 1, 0);
    if (p->unk_344 != -1) moby_set_state(m, 0xB, -1);
    if (p->unk_350 == 0) m->ray_coll |= 0x80;
    return 0;
}
/* localdecomp:end func_L01_003AF0D0 */

#include "common.h"
#include "names/us/levels/level_40.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L40_003D9E78 (src/levels/shared/L40_003D9D28.c) */
#include "vu0.h"
typedef struct {
    u8 pad0[0x10];
    s32 (*get)(void *);
} OrbTrailOwnerVTable;
typedef struct {
    u8 pad0[0x14];
    OrbTrailOwnerVTable *vt;
    u8 pad18[0x250 - 0x18];
    vu0_v4 dir;
} OrbTrailOwner;
#include "vu0.h"
extern vu0_v4 camera_position_l40_us;

/* localdecomp:start func_L40_003D9C70 */
#include "vu0.h"
extern vu0_v4 camera_position_l40_us;
extern const f32 orb_flare_spin_steps_us[] __attribute__((section(".sdata")));
extern const f32 orb_flare_sizes_us[] __attribute__((section(".sdata")));
extern const f32 orb_flare_heights_us[] __attribute__((section(".sdata")));
extern u8 particle_texture_table_us[];
extern void func_00388830(void *, void *, f32);
extern s32 func_003883C8(void *);
extern s32 func_003894A0(s32, s32, f32);
extern u8 *particle_spawn_still_mp(void *, s32, u8, s32, s32, s32, s32, f32, s32);

typedef struct {
    u8 pad0[0x44];
    s16 timer[4];
    u8 pad4C[4];
    f32 angle[4];
} OrbTrailFlares;
s32 orb_trail_flares_update(u8 *self, OrbTrailOwner *a1) {
    vu0_v4 v;
    vu0_v4 step;
    OrbTrailFlares *m = *(OrbTrailFlares **)(self + 0x68);
    s32 k;
    s32 result = 0;
    f32 z;
    f32 t;
    f32 size;
    s32 c;
    s32 alpha;
    u8 *p;

    vec_sub_ab(&v, &camera_position_l40_us, self + 0x10);
    func_00388830(&v, &v, -0.3f);
    func_00388830(&step, &v, 0.1f);
    vec_add_ba(&v, &v, self + 0x10);
    z = v.z;
    for (k = 0; k < 4; k++) {
        u8 *tbl = particle_texture_table_us;

        if (func_003883C8(&m->timer[k]) != 0) {
            continue;
        }
        if (m->timer[k] >= 0x31) {
            result = 1;
        }
        m->angle[k] += orb_flare_spin_steps_us[k];
        if (m->angle[k] >= 255.0f) {
            m->angle[k] -= 255.0f;
        } else if (m->angle[k] <= 0.0f) {
            m->angle[k] += 255.0f;
        }
        c = func_003894A0(0x407F2020, 0x107F2020, fabs_asm(0.5f - (f32)(0xFF - m->timer[k]) / 255.0f));
        t = 1.0f - (f32)m->timer[k] / 90.0f;
        v.z = z + orb_flare_heights_us[k];
        size = orb_flare_sizes_us[k];
        alpha = c >> 24;
        alpha = (s32)((f32)alpha * (1.0f - t));
        c = (alpha << 24) | (c & 0xFFFFFF);
        p = particle_spawn_still_mp(&v, c, (s32)m->angle[k], 0x35, 0, 2, 1, size * t, a1->vt->get(a1));
        if (p != 0) {
            p[2] = **(u8 **)(tbl + 0xF8);
        }
        p = particle_spawn_still_mp(&v, (alpha << 24) | 0xFFFFFF, (s32)m->angle[k], 0x35, 0, 2, 1, size * (t * 0.7f), a1->vt->get(a1));
        if (p != 0) {
            p[2] = **(u8 **)(tbl + 0xF8);
        }
        vec_add_ab(&v, &v, &step);
    }
    return result;
}
/* localdecomp:end func_L40_003D9C70 */

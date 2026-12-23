#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_24.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L24_0035A580 */
#include "vu0.h"

typedef int u128_35A580 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_35A580;
typedef struct {
    u8 pad0[0x44];
    u8 f44;
    u8 pad45[0x160 - 0x45];
    V4_35A580 v160;
    V4_35A580 v170;
    u8 pad180[0x196 - 0x180];
    s16 f196;
    u8 pad198[0x1AC - 0x198];
    f32 f1AC;
    u8 pad1B0[0x10];
    u8 f1C0[0x10];
} HoverEnemyChargePvars;
typedef struct {
    u8 pad0[0x10];
    V4_35A580 pos;
    u8 state;
    u8 pad21[0x13];
    u16 f34;
    u8 pad36[0x68 - 0x36];
    HoverEnemyChargePvars *vars;
    u8 pad6C[0xC0 - 0x6C];
    V4_35A580 vC0;
    V4_35A580 vD0;
    V4_35A580 vE0;
} HoverEnemyMoby;

extern void hover_enemy_shift_height(void *, f32);
extern s32 mover_step(void *, void *, void *, f32);
extern void mover_stop_and_fall(void *, void *);
extern f32 vec_distance_xy(void *, void *);
extern void vec_jitter(void *, f32);
extern f32 rand_range(f32, f32);
extern s32 rand_int(s32, s32);
extern s32 rand_below(s32);
extern u8 *particle_spawn_flame(void *, void *, s32, s32, s32, s32, s32, f32, f32, s32, f32);
extern void quaternion_from_axis_angle(void *, void *, f32);
extern void quat_rotate_vec(void *, void *, void *);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern s32 ball_damage_pushed(void *, void *, s32, s32, f32, f32, f32, s32, s32);
extern s32 moby_damageable(void *);
extern f32 hover_enemy_charge_forward_speed, hover_enemy_charge_rise_speed, hover_enemy_height_offset, hover_enemy_charge_hit_radius, hover_enemy_charge_spin_per_unit;
__asm__(".extern D_L24_001DD5C0, 4");
__asm__(".extern D_L24_001DD5C4, 4");
__asm__(".extern D_L24_001DD5C8, 4");
__asm__(".extern D_L24_001DD5CC, 4");
__asm__(".extern D_L24_001DD5D0, 4");
extern s32 hover_enemy_charge_time;
__asm__(".extern D_L24_001DD64C, 4");
extern u8 *charge_flame_texture_museum[];
extern void *damage_hit_mobys_museum[];

/* Moves the hovering enemy for one frame of its charge: turns its orientation, flies it forward,
   leaves exhaust flames and damages what it touches. Returns 0 when it has run into something
   and the charge should end. */
s32 hover_enemy_charge_step(HoverEnemyMoby *moby) {
    HoverEnemyChargePvars *pvars;
    V4_35A580 q;
    V4_35A580 v;
    V4_35A580 w;
    V4_35A580 t;
    s32 keep_flying;
    f32 turn_angle;
    f32 size;
    s32 hit_count;
    s32 i;
    u8 *flame;

    pvars = moby->vars;
    keep_flying = 1;
    hover_enemy_shift_height(moby, -pvars->v170.z);
    vec_sub_ab(&moby->pos, &moby->pos, &pvars->v170);
    if ((u32)(moby->state - 9) < 2) {
        q = moby->pos;
        if (mover_step(pvars->f1C0, moby, &pvars->v160, -1e13f) & 0xA) {
            keep_flying = 0;
        }
        turn_angle = vec_distance_xy(&q, &moby->pos) * hover_enemy_charge_spin_per_unit;
        if (pvars->f196 >= 9) {
            v = moby->pos;
            vec_jitter(&v, 0.2f);
            *(u128_35A580 *)&t = 0;
            t.z = rand_range(0.25f, 1.0f) * 0.020000001f;
            w = t;
            size = rand_range(0.3f, 1.0f) * 210000.0f;
            flame = particle_spawn_flame(&v, &w, (rand_int(0x23, 0x3C) * 5 + 2) / 6, 0x128090A0, rand_below(2) == 0 ? -1 : 1, 8, 0, size, size, 0, 0.0f);
            if (flame != 0) {
                flame[2] = charge_flame_texture_museum[0][0];
                flame[3] = 0x44;
            }
        }
    } else {
        mover_stop_and_fall(pvars->f1C0, moby);
        turn_angle = pvars->f1AC;
    }
    moby->f34 |= 0x100;
    quaternion_from_axis_angle(&q, &moby->vD0, turn_angle);
    quat_rotate_vec(&moby->vC0, &moby->vC0, &q);
    quat_rotate_vec(&moby->vE0, &moby->vE0, &q);
    *(u128_35A580 *)&w = 0;
    w.x = hover_enemy_charge_forward_speed;
    w.z = hover_enemy_charge_rise_speed;
    w.w = 1.0f;
    v = w;
    vec_rotate_by_matrix(&pvars->v170, &v, &moby->vC0);
    pvars->v170.z += hover_enemy_height_offset;
    hover_enemy_shift_height(moby, pvars->v170.z);
    w = moby->pos;
    vec_add_ab(&moby->pos, &moby->pos, &pvars->v170);
    if (moby->state != 9) {
        return keep_flying;
    }
    w.z += hover_enemy_height_offset;
    hit_count = ball_damage_pushed(moby, &w, 0x8010001, 0, hover_enemy_charge_hit_radius, (f32)pvars->f44, 1.0f, 1, 0);
    if (pvars->f196 < (hover_enemy_charge_time * 5 + 2) / 6 - ((hover_enemy_charge_time >> 2) * 5 + 2) / 6) {
        for (i = 0; i < hit_count; i++) {
            if (moby_damageable(damage_hit_mobys_museum[i]) == 0) {
                keep_flying = 0;
                break;
            }
        }
    }
    return keep_flying;
}
/* localdecomp:end func_L24_0035A580 */

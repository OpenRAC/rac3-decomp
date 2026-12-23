#include "common.h"

/* localdecomp:start func_L40_004179D0 */
#include "vu0.h"

typedef struct {
    u8 p0[0x10]; vu0_v4 pos; u8 b20; u8 p21[0x47];
    u8 *p68; u8 p6C[0x3E]; u16 hAA;
} M_004179D0;
typedef struct { vu0_v4 vel; u8 p10[0x1C]; s32 shooter; s32 curve_slot; f32 damage_amount; } P_004179D0;
typedef struct { u8 p0[0x18]; s32 moby; u8 p1C[4]; vu0_v4 point; } T_004179D0;
typedef struct { vu0_v4 v; u8 p10[8]; u8 b18; u8 b19; u16 h1A; u8 p1C[0x14]; } S_004179D0;

extern T_004179D0 D_L40_0025B980;
extern void func_L19_003B1A70(s32, void *, s32);
extern s32 func_L01_003303B8(u8 *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern s32 func_003D3CB0(void *, void *, s32, void *, s32);
extern void func_0038CE20(void *, void *, f32);
extern void func_L01_00446760(void *, void *, s32, f32, void *);
extern void func_003D4D00(void *, s32, void *, void *, f32);
extern void func_L01_004C8668(s32);
extern void func_003C2880(void *);
void func_L40_00417CC0(u8 *, vu0_v4 *, vu0_v4 *);

/* from this repository's func_L01_0035B710 (the same shot, story version) */
/* ember_shot_update: Update of a fiery shot moby (a copy of the campaign's shot, func_L01_0035B710): state 1 moves it by its velocity, frees it past the map edge (2 to 1021) or when its curve ends, and on a hit
 * (coll_line) moves it to the hit point, sets state 2 and applies area damage (ball_damage, 0.3 against units, 0.6 otherwise). State 2 spawns the explosion and removes it. Each frame it also leaves the ember trail.
 * @param m the shot moby.
 */
void func_L40_004179D0(M_004179D0 *moby) {
    s32 state = moby->b20;
    P_004179D0 *pvar = (P_004179D0 *)moby->p68;
    vu0_v4 previous_pos;
    vu0_v4 scratch;
    S_004179D0 damage;

    switch (state) {
    case 1: {
        vu0_v4 *old_pos = &previous_pos;
        *old_pos = moby->pos;
        vec_add_ba(&moby->pos, &pvar->vel, &moby->pos);
        func_L19_003B1A70(pvar->curve_slot, pvar, 0);
        if (moby->pos.x < 2.0f || 1021.0f < moby->pos.x || moby->pos.y < 2.0f || 1021.0f < moby->pos.y ||
            moby->pos.z < 2.0f || 1021.0f < moby->pos.z) {
            func_L01_004C8668(pvar->curve_slot);
            func_003C2880(moby);
            return;
        }
        if (func_003D3CB0(old_pos, &moby->pos, 0, moby, 0)) {
            vu0_v4 *hit_point = &D_L40_0025B980.point;

            moby->pos = *hit_point;
            moby->b20 = 2;
            scratch = pvar->vel;
            func_0038CE20(&scratch, &scratch, 0.5f);
            scratch.w = 5627.925f;
            func_L01_00446760(&damage, moby, 0x10001, pvar->damage_amount, &scratch);
            damage.b19 = state;
            damage.h1A = moby->hAA;
            damage.b18 = 0;
            if (D_L40_0025B980.moby != 0) {
                if (D_L40_0025B980.moby != pvar->shooter) func_003D4D00(hit_point, 0, moby, &damage, 0.3f);
            } else {
                func_003D4D00(hit_point, 0, moby, &damage, 0.6f);
            }
        }
        break;
    }
    case 2:
        func_L01_003303B8((u8 *)&moby->pos, 0, 0x19, 0x14, 0x14, 0x14, 0, 0, 0.25f, 0.0f, 0.0f, 0.0f,
                          0, 1, 0, 0, 1, 0, 1, 0, 0xF78E38, 0xF76300, 0xFF7F40, 0xFF2000, 0x8FFF,
                          0xFF6430, 0x7FFFA060, 0x280000FF, 0xFF6430, 0);
        func_L01_004C8668(pvar->curve_slot);
        func_003C2880(moby);
        return;
    }
    scratch = moby->pos;
    func_L40_00417CC0((u8 *)moby, &scratch, &previous_pos);
}
/* localdecomp:end func_L40_004179D0 */

/* localdecomp:start func_L40_00417CC0 */
#include "vu0.h"

extern f32 func_0038CEA8(void *);
extern void func_0038CF68(void *, void *, f32);
extern void func_0038CE20(void *, void *, f32);
extern void func_0038CDF8(void *, void *, void *, f32);
extern void func_L39_005BC330(void *, void *, s32);
extern f32 func_L39_005B4410(f32, f32);
extern f32 func_L39_005B4468(f32, f32);
extern s32 func_L39_005B4398(s32);
extern s32 func_L39_005B43C8(s32, s32);
extern s32 func_19D510(void);
extern u8 *func_L01_0046A610(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
extern u8 *func_L01_0046FB40(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
extern u8 D_L40_0029AF58[];
extern u8 D_L40_00242930[1];

#define RANDF(lo, hi) ({ f32 _lo = (lo), _hi = (hi); func_L39_005B4410(_lo, _hi); })
#define JITTER(c, r) ({ f32 _c = (c), _r = (r); func_L39_005B4468(_c, _r); })
#define RANDI(lo, hi) ({ s32 _lo = (lo), _hi = (hi); func_L39_005B43C8(_lo, _hi); })

/* ember_shot_trail_emit: Emits the trail of an ember shot: ember particles every 0.1 along the segment from the previous to the current position, and 50 flame particles round the shot.
 * @param self the shot moby.
 * @param a1 the current position.
 * @param a2 the previous position.
 */
void func_L40_00417CC0(u8 *moby, vu0_v4 *now, vu0_v4 *before) {
    vu0_v4 current;
    vu0_v4 previous;
    vu0_v4 particle_velocity;
    vu0_v4 emit_pos;
    vu0_v4 step;
    vu0_v4 up;
    vu0_v4 flame_pos;
    u8 *pvar;
    s32 ember_count;
    s32 i;
    s32 j;
    f32 travel;

    current = *now;
    pvar = *(u8 **)(moby + 0x68);
    previous = *before;
    travel = func_0038CEA8(pvar);
    emit_pos = previous;
    vec_sub_ab(&step, &current, &previous);
    ember_count = (s32)(travel / 0.1f);
    func_0038CF68(&step, &step, travel / (f32)ember_count);
    func_L39_005BC330(moby + 0x10, &up, 1);
    for (i = 0; i < ember_count; i++) {
        s32 spin;
        s32 k;
        s32 alpha;
        s32 color;
        u8 *p;
        u8 *particle_table = D_L40_0029AF58;
        {
            f32 sf = JITTER(1.0f, 3.0f);
            spin = (s32)sf;
        }
        {
            f32 sp = -(RANDF(0.1f, 0.2f) * 0.020000001f);
            func_0038CE20(&particle_velocity, &up, sp);
        }
        k = RANDI(6, 9);
        if (func_19D510() & 2) {
            alpha = 0x60;
            color = 0xBB7F40;
        } else {
            alpha = 0x7F;
            color = 0xFF4040;
        }
        p = func_L01_0046A610(&emit_pos, &particle_velocity, (k * 5 + 2) / 6, alpha, color, spin, 1050.0f, 10000.0f, 1.0f, 0.0f, 0.0f);
        vec_add_ab(&emit_pos, &emit_pos, &step);
        if (p != 0) {
            p[2] = (*(u8 **)(particle_table + 0x184))[7];
            p[3] = (alpha == 0x60) ? 0x48 : 0x44;
        }
    }
    for (j = 0; j < 50; j++) {
        f32 size;
        s32 k;
        u8 *p;
        u8 *particle_table = D_L40_0029AF58;
        vu0_v4 *q = &flame_pos;
        func_0038CDF8(q, pvar + 0x10, moby + 0x10, RANDF(0.0f, 1.0f));
        k = func_L39_005B4398(0xFF);
        size = RANDF(0.2f, 0.35f);
        flame_pos.x += JITTER(0.0f, 0.02f);
        flame_pos.y += JITTER(0.0f, 0.02f);
        flame_pos.z += JITTER(0.0f, 0.02f);
        p = func_L01_0046FB40(q, D_L40_00242930, 7, 0xFF1010, k, 0x30, 0, size * 210000.0f, size * 0.2f * 210000.0f, 0.0f, 0);
        if (p != 0) {
            p[2] = **(u8 **)(particle_table + 0x16C);
        }
        size *= 0.5f;
        p = func_L01_0046FB40(&flame_pos, D_L40_00242930, 7, 0x808080, k, 0x30, 0, size * 210000.0f, size * 0.2f * 210000.0f, 0.0f, 0);
        if (p != 0) {
            p[2] = **(u8 **)(particle_table + 0x16C);
        }
    }
}
/* localdecomp:end func_L40_00417CC0 */

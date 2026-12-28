#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_07.h"
#include "names/us/levels/shared.h"
#include "pvars/annihilation_nation.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/annihilation_nation_records.h"
#include "structs/gameplay_types.h"
/* localdecomp:start func_L07_0030FDF0 */
#include "vu0.h"
#include "vu0.h"
extern u8 *sphere_hit_mobys_l07_us[];
extern struct Hero hero_us;
extern f32 angle_wrap_us(f32);
extern f32 fast_cos_us(f32);
extern f32 fast_sin_us(f32);
extern void dir_from_angles_us(void *, f32, f32, f32);

static inline f32 Angle_00310160(struct Angle00310160Record *e, struct Moby *m) {
    extern f32 fast_atan2_us(f32, f32);
    return fast_atan2_us(e->unk_10 - m->position.x, e->unk_14 - m->position.y);
}

/* Damages the mobys the wave's front has reached: within 42.5 degrees of its heading, from 2
   below to 0.2 above it, and beyond 95% of the current radius (speed times age). Each gets a
   damage record pushing it away. It then traces collision lines along the two halves of the arc;
   the results are not used further. */
void cone_wave_damage_us(void *moby, struct ConeWaveL07Vars *pvars) {
    extern s32 ball_damage_us(f32, void *, s32, void *, s32);
    extern f32 fast_atan2_us(f32, f32);
    extern f32 angle_between_us(f32, f32);
    extern f32 dist2_xy(void *, void *);
    extern void damage_queue(void *, void *);
    extern f32 angle_add_us(f32, f32);
    extern void moby_set_triggered(void *, s32);
    extern s32 coll_line_us(void *, void *, s32, void *, s32);
    ObaniShockwaveScratch tmp;
    struct Moby *m = moby;
    ConeWaveDamageConeWaveVars *s = pvars;
    f32 r;
    f32 dz;
    f32 lim;
    f32 ang;
    f32 sgn;
    f32 a0;
    f32 a1;
    s32 n;
    s32 i;
    s32 k;
    s32 j;

    r = s->unk_70 * s->unk_78;
    if (r < 0.75f) {
        r = 0.75f;
    }
    n = ball_damage_us(r, &m->position, 0x10, m->parent, 0);
    for (i = 0; i < n; i++) {
        if (sphere_hit_mobys_l07_us[i] == (u8 *)m->parent) {
            continue;
        }
        if (s->unk_78 > 0.0f) {
            if (DEG_TO_RAD(42.5f) < angle_between_us(Angle_00310160(sphere_hit_mobys_l07_us[i], m),
                                           m->rotation.z)) continue;
            dz = ((struct Moby *)sphere_hit_mobys_l07_us[i])->position.z - m->position.z;
            if (0.2f < dz) {
                continue;
            }
            if (dz < -2.0f) {
                continue;
            }
            lim = r * 0.95f;
            if (dist2_xy(&m->position, sphere_hit_mobys_l07_us[i] + 0x10) < lim * lim) {
                continue;
            }
        }
        tmp.hit.owner = m->parent;
        tmp.hit.flags = 0x430001;
        tmp.hit.damage = s->damage;
        tmp.hit.g = 0x430000;
        tmp.hit.a = 2;
        tmp.hit.b = 3;
        tmp.hit.oclass = m->oclass;
        ang = Angle_00310160(sphere_hit_mobys_l07_us[i], m);
        tmp.hit.dir.x = fast_cos_us(ang);
        tmp.hit.dir.y = fast_sin_us(ang);
        tmp.hit.dir.z = 1.0f;
        tmp.hit.dir.w = 5627.9248f;
        if (sphere_hit_mobys_l07_us[i] == (u8 *)hero_us.body_moby) {
            moby_set_triggered(m->parent, 1);
        }
        damage_queue(sphere_hit_mobys_l07_us[i], &tmp.hit);
    }
    for (k = 0; k < 2; k++) {
        sgn = (k & 1) ? 1.0f : -1.0f;
        j = 0;
        do {
            vu0_q qp, qv;
            a0 = angle_wrap_us(j * sgn * DEG_TO_RAD(40.0f) / 5.0f);
            a1 = angle_wrap_us((j + 1) * sgn * DEG_TO_RAD(40.0f) / 5.0f);
            dir_from_angles_us(&tmp.v[0], r, angle_add_us(a0, m->rotation.z), -m->rotation.y);
            dir_from_angles_us(&tmp.v[1], r, angle_add_us(a1, m->rotation.z), -m->rotation.y);
            __asm__("lqc2 %0, %1" : "=j"(qp) : "m"(m->position));
            __asm__("lqc2 %0, %1" : "=j"(qv) : "m"(tmp.v[0]));
            *(vu0_q *)&tmp.v[3] = qp;
            __asm__("vadd.xyz %0, %1, %2" : "=j"(qv) : "j"(qv), "j"(qp));
            __asm__("sqc2 %1, %0" : "=m"(tmp.v[0]) : "j"(qv));
            *(vu0_q *)&tmp.v[2] = qv;
            __asm__("lqc2 %0, %1" : "=j"(qp) : "m"(tmp.v[1]));
            __asm__("lqc2 %0, %1" : "=j"(qv) : "m"(tmp.v[3]));
            __asm__("vadd.xyz %0, %1, %2" : "=j"(qp) : "j"(qp), "j"(qv));
            __asm__("sqc2 %1, %0" : "=m"(tmp.v[1]) : "j"(qp));
            *(vu0_q *)&tmp.v[2] = qp;
            if (coll_line_us(&tmp.v[0], &tmp.v[1], 0x12, m->parent, 0) != 0) {
                dir_from_angles_us(&tmp.v[2], 0.333333343f, m->rotation.z, -m->rotation.y);
            }
            j++;
        } while (j < 5);
    }
}
/* localdecomp:end func_L07_0030FDF0 */

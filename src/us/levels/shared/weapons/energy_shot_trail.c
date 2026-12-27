#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_07.h"
#include "names/us/levels/shared.h"
#include "structs/shared_weapons_records.h"
#include "structs/moby.h"
#include "structs/weapons_types.h"

extern f32 angle_add_us(f32, f32);

/* localdecomp:start func_L07_0035D738 */
#include "vu0.h"
extern u8 *D_L07_0021EC98_0035D738[];
extern vu0_v4 hero_gravity_down_us;
extern f32 D_L07_001E0FB0_0035D738[] __attribute__((section(".sdata")));
extern f32 D_L07_001DD760_0035D738;
__asm__(".extern D_L07_001DD760_0035D738, 4");
extern f32 D_L07_001DD764_0035D738;
__asm__(".extern D_L07_001DD764_0035D738, 4");
extern f32 energy_shot_trail_spin_rate_x_us;
__asm__(".extern D_L07_001DD770, 4");
extern f32 energy_shot_trail_spin_rate_y_us;
extern f32 energy_shot_trail_spin_rate_z_us;
extern u8 D_L07_001DD730_0035D738[8];
__asm__(".extern D_L07_001DD730_0035D738, 8");
extern f32 vec_length_us(void *);
extern void vec_set_length_us(void *, void *, f32);
extern f32 rand_range_signed_us(f32, f32);
extern f32 rand_range_us(f32, f32);
extern void vec_scale_us(void *, void *, f32);
extern s32 rand_int_us(s32, s32);
extern s32 random_next_us(void);
extern struct EnergyShotTrailParticle *particle_spawn_ember_us(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
extern s32 rand_below_us(s32);
extern void vec_jitter_us(f32 *, f32);
extern struct EnergyShotTrailParticle *particle_spawn_fire_puff_us(void *, void *, s32, s32, s32, s32, s32, s32, s32, f32);
extern void mat3_from_euler_vu0_us(void *, void *);
extern void vec_rotate_by_matrix_us(void *, void *, void *);
extern struct EnergyShotTrailParticle *particle_spawn_sprite_us(void *, void *, s32, u32, s32, s32, s32, f32, f32, f32, s32);

/* Emits the energy shot's trail between its previous and current positions: a line of sparks, an
   occasional puff of fire, and three particles from offsets that rotate around it. */
void energy_shot_trail_us(void *o, vu0_v4 *pa, vu0_v4 *pb) {
    struct Moby *m = o;
    vu0_v4 a;
    vu0_v4 b;
    vu0_v4 v30;
    vu0_v4 c;
    vu0_v4 d;
    vu0_v4 v60;
    vu0_v4 m70[3];
    vu0_v4 vA0;
    EnergyShotTrailEnergyShotVars *p;
    u8 *vp;
    f32 len;
    s32 n;
    s32 i;
    s32 j;
    a = *pa;
    p = m->pvar;
    b = *pb;
    len = vec_length_us(p);
    n = (s32)(len / 0.1f);
    c = b;
    vec_sub_ab(&d, &a, &b);
    vec_set_length_us(&d, &d, len / (f32)n);
    for (i = 0; i < n; i++) {
        s32 life = (s32)rand_range_signed_us(1.0f, 3.0f);
        f32 sc = rand_range_us(0.1f, 0.2f);
        s32 r;
        s32 size;
        s32 color;
        struct EnergyShotTrailParticle *q;
        vec_scale_us(&v30, &hero_gravity_down_us, -(sc * 0.016666668f));
        r = rand_int_us(3, 6);
        if (random_next_us() & 2) {
            size = 0x40;
            color = 0xFF7F40;
        } else {
            size = 0x60;
            color = 0xFF4040;
        }
        q = particle_spawn_ember_us(&c, &v30, r, size, color, life, 126000.01f, 10000.0f, 1.0f, 0.0f, 0.0f);
        vec_add_ab(&c, &c, &d);
        if (q != 0) {
            q->unk_02 = *D_L07_0021EC98_0035D738[0x5C / 4];
            q->unk_03 = (size == 0x40) ? 0x48 : 0x44;
        }
    }
    if (rand_below_us(2)) {
        s32 color;
        struct EnergyShotTrailParticle *q;
        vec_scale_us(&v60, p, -0.033333335f);
        color = 0x7F80DFFF;
        vec_jitter_us(&v60.x, 0.10000001f);
        v60.z += 0.050000004f;
        if (rand_below_us(2)) color = 0x7F407FFF;
        j = rand_int_us(10, 0x14);
        q = particle_spawn_fire_puff_us(&m->position, &v60, color, 0xFF0000, j, 0, -1, -1, 0, 157500.0f);
        if (q != 0) {
            q->unk_2C = 0.0016666667f;
            q->unk_02 = *D_L07_0021EC98_0035D738[0xD4 / 4];
        }
    }
    D_L07_001E0FB0_0035D738[0] = angle_add_us(D_L07_001E0FB0_0035D738[0], energy_shot_trail_spin_rate_x_us * 0.017453292f * 0.016666668f);
    D_L07_001E0FB0_0035D738[1] = angle_add_us(D_L07_001E0FB0_0035D738[1], energy_shot_trail_spin_rate_y_us * 0.017453292f * 0.016666668f);
    D_L07_001E0FB0_0035D738[2] = angle_add_us(D_L07_001E0FB0_0035D738[2], energy_shot_trail_spin_rate_z_us * 0.017453292f * 0.016666668f);
    mat3_from_euler_vu0_us(m70, D_L07_001E0FB0_0035D738);
    for (j = 0; j < 3; j++) {
        struct EnergyShotTrailParticle *q;
        s32 life;
        vu0_q q1, q2;
        vec_rotate_by_matrix_us(&vA0, &D_L07_001DD730_0035D738[j * 0x10], m70);
        if (p->unk_14 >= 6) {
            vec_set_length_us(&vA0, &vA0, D_L07_001DD760_0035D738);
        } else {
            vec_set_length_us(&vA0, &vA0, 0.0f);
        }
        __asm__("lqc2 %0, %1" : "=j"(q2) : "m"(vA0));
        __asm__("lqc2 %0, %1" : "=j"(q1) : "m"(m->position));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(q2) : "j"(q2), "j"(q1));
        __asm__("sqc2 %1, %0" : "=m"(vA0) : "j"(q2));
        __asm__("lqc2 %0, %1" : "=j"(q1) : "m"(vA0));
        __asm__("lqc2 %0, %1" : "=j"(q2) : "m"(m->position));
        __asm__("vsub.xyz %0, %1, %2" : "=j"(q1) : "j"(q1), "j"(q2));
        __asm__("sqc2 %1, %0" : "=m"(v60) : "j"(q1));
        vec_set_length_us(&v60, &v60, D_L07_001DD764_0035D738 * 0.016666668f);
        life = (s32)rand_range_signed_us(2.0f, 5.0f);
        q = particle_spawn_sprite_us(&vA0, &v60, 0xF, 0x802020, life, 0x6F, 0, 126000.01f, rand_range_us(0.12f, 0.18f) * 210000.0f,
                              0.0f, 6);
        if (q != 0) {
            q->unk_03 = rand_below_us(4) ? 0x48 : 0x44;
        }
    }
}
/* localdecomp:end func_L07_0035D738 */

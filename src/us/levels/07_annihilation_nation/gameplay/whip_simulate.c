#include "common.h"
#include "names/us/levels/level_07.h"

#include "structs/moby.h"
#include "vu0.h"
#include "structs/annihilation_nation_records.h"

/* localdecomp:start func_U_L07_003A5E00 */
typedef struct {
    f32 unk_00;
    f32 unk_04;
    f32 unk_08;
    f32 unk_0C;
    f32 unk_10;
    u8 unk_14;
    u8 unk_15;
    u8 unk_16;
    u8 unk_17;
} R_003A5E00;
extern s32 whip_startup_frame_count_us;
__asm__(".extern D_L07_001DE410, 4");
extern f32 whip_startup_velocity_scale_us;
__asm__(".extern D_L07_001DE418, 4");
extern void whip_shape_lerp(R_003A5E00 *, f32, void *, void *);
extern void whip_constrain_points(void *, void *, s32, s32, f32);
extern void func_U_0040CA00(void *, void *, f32);
extern void func_U_0040C7A0(void *, void *, f32);
extern void func_U_0044D078(struct Moby *, void *, s32, s32);
extern void func_U_0040CBE0(void *, void *, void *);
extern f32 func_U_0040C8A0(void *);

typedef struct {
    /* 0x000 */ u8 pad_00[0x140];
    /* 0x140 */ vu0_q unk_140;
} WhipSimulateData;


/* Simulates one frame of the rope: holds the first points rigid along the joint, moves the rest
   with damping and gravity, keeps neighbors at segment length and keeps points off the floor and
   away from the owner. */
void whip_simulate_us(void *object) {
    u8 *o = object;
    u8 *s = ((struct Moby *)o)->pvar;
    R_003A5E00 r;
    vu0_v4 g;
    vu0_v4 t;
    vu0_v4 p;
    vu0_v4 d;
    vu0_v4 e;
    u8 *pp;
    u8 *w;
    s32 a;
    s32 i;
    s32 j;
    s32 jj;
    s32 k;
    s32 m;
    f32 len;
    f32 f20;
    f32 x;
    vu0_v4 *q;
    vu0_v4 *q2;
    vu0_v4 *p3;

    whip_shape_lerp(&r, (f32)*(u16 *)&((struct Moby *)o)->state_time * ((struct WhipSimulateRecord *)s)->unk_29C, ((struct WhipSimulateRecord *)s)->unk_290, ((struct WhipSimulateRecord *)s)->unk_294);
    if (((struct Moby *)o)->state_time < whip_startup_frame_count_us) {
        r.unk_08 = whip_startup_velocity_scale_us;
    }
    *(vu0_q *)&t = 0;
    t.z = r.unk_04;
    w = s + 0x280;
    g = t;
    func_U_0044D078(((struct Moby *)o)->parent, object, s[0x2BA], 0);
    ((struct Moby *)o)->mode_flags = ((struct Moby *)o)->mode_flags & 0xFFFD;
    *(vu0_q *)s = *(vu0_q *)&((struct Moby *)o)->position;
    ((WhipSimulateData *)s)->unk_140 = *(vu0_q *)&((struct Moby *)o)->position;
    func_U_0040CA00(&t, o + 0xC0, r.unk_00);
    pp = (u8 *)&p;
    for (a = 1; a < r.unk_15; a++) {
        vec_add_ab(s + a * 16, s + a * 16 - 16, &t);
        ((vu0_q *)s)[a + 20] = ((vu0_q *)s)[a];
    }
    q = (vu0_v4 *)s + r.unk_15;
    q2 = (vu0_v4 *)s + (r.unk_15 + 20);
    for (j = r.unk_15; j < 20; j++, q++, q2++) {
        p = *q;
        vec_sub_ba(&d, q, q2);
        func_U_0040C7A0(&d, &d, r.unk_08);
        vec_add_ab(q, q, &d);
        vec_add_ba(q, q, &g);
        *(vu0_q *)q2 = *(vu0_q *)&p;
    }
    for (k = 0; k < r.unk_14; k++) {
        for (p3 = (vu0_v4 *)s, jj = 0; jj < 19; p3++, jj++) {
            m = 1;
            if (r.unk_17 != 0 && jj + 1 < 20) {
                for (;;) {
                    s32 ok;
                    f32 dist = (f32)m * r.unk_00;
                    whip_constrain_points(p3, p3 + m, jj >= r.unk_15, jj + m >= r.unk_15, dist * dist);
                    m++;
                    ok = (jj + m < 20);
                    if (m > r.unk_17 || !ok) {
                        break;
                    }
                }
            }
        }
    }
    func_U_0040CBE0(pp, w, *(u8 **)&((struct Moby *)o)->parent + 0xC0);
    vec_add_ba(&p, &p, *(u8 **)&((struct Moby *)o)->parent + 0x10);
    for (q = (vu0_v4 *)s, i = 0; i < 20; i++, q++) {
        f32 minz = r.unk_0C + ((struct WhipSimulateRecord *)s)->unk_298;
        if (q->z < minz) {
            q->z = minz;
        }
        if (i < r.unk_16) {
            continue;
        }
        vec_sub_ab(&d, &p, q);
        f20 = r.unk_10 * r.unk_10;
        len = func_U_0040C8A0(&d);
        x = f20 / (len + f20) - 0.5f;
        if (0.0f < x) {
            func_U_0040C7A0(&e, &d, x + x);
            vec_sub_ab(q, q, &e);
        }
        if (!(q->z < p.z)) {
            continue;
        }
        d.z = 0.0f;
        len = func_U_0040C8A0(&d);
        x = f20 / (len + f20) - 0.5f;
        if (0.0f < x) {
            func_U_0040C7A0(&e, &d, x + x);
            vec_sub_ab(q, q, &e);
        }
    }
}
/* localdecomp:end func_U_L07_003A5E00 */

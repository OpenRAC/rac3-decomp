#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_effects.h"
#include "structs/moby.h"
#include "common.h"
#include "vu0.h"
#include "structs/effects_types.h"

/* localdecomp:start func_L01_003B7640 */
/* rac2's twin is InitRailGroupMembers (OpenRAC/rac2-decomp, L02_0038BD00-g8.c): the copy loops walk
   scaled/walker, the destination and the source with pointers as there (its qcopy is a plain copy here). */
extern s16 *moby_groups_us[];
extern s32 moby_array_base_veldin_us;
extern s32 level_current_us;

extern u8 *map_path_table_veldin_us[];
extern u8 D_001D5470_003B7640[8];
__asm__(".extern D_001D5470_003B7640, 16");
__asm__(".extern D_L01_001DE7C0, 4");
extern s32 D_L01_001DE7C0;
extern s32 D_L01_001DE7C0_003B7640[2];
__asm__(".extern D_L01_001DE7C0_003B7640, 16");
__asm__(".extern D_L01_001DE7C8, 4");
extern f32 rail_member_bob_rate_range_us;
extern f32 D_L01_001DE7C8_003B7640[2];
__asm__(".extern D_L01_001DE7C8_003B7640, 16");
extern vu0_q rail_exhaust_offsets_9b0_us[];
extern vu0_q rail_exhaust_offsets_1c87_us[];
extern vu0_q rail_exhaust_offsets_1a78_us[];
extern vu0_q rail_exhaust_offsets_1d94_us[];
extern vu0_q rail_exhaust_offsets_1c4d_us[];
extern vu0_q rail_exhaust_offsets_1340_us[];
extern f32 vec_distance_us(void *, void *);
extern f32 rand_angle_us(void);
extern f32 rand_range_signed_us(f32, f32);

extern s32 rand_below_us(s32);

extern s32 moby_set_class(void *, s32);

extern void moby_anim_blend_us(void *, s32, s32, s32);

extern void moby_update_bounds_us(void *);

extern f32 rand_range_us(f32, f32);

extern s32 rand_int_us(s32, s32);

extern void vec_scale_us(void *, void *, f32);

/* Sets up the members of the given rail group on the controller's spline: shuffles their order,
   spaces them along it, randomizes bobbing and roll, and fills in each class's exhaust and glow
   offsets scaled to the member's size. */
void rail_group_init_us(struct Moby *self, s32 idx) {
    s16 *fp;
    u8 *t;
    struct Moby *m;
    struct RailGroupVars *w;
    u8 *r;
    f32 len;
    f32 inv;
    f32 fn;
    f32 fc;
    f32 d;
    f32 sp1;
    f32 q;
#ifdef VERSION_KR
    f32 km16;
    f32 k55;
    f32 km015;
    f32 km55;
#else
    f32 km015;
    f32 km55;
    f32 km16;
    f32 k55;
#endif
    f32 k10;
    f32 k20;
    f32 km50;
    s32 n;
    s32 cnt;
    s32 i;
    s32 j;
    s32 k;
    s32 l;
    s16 tmp;
    RailOffset V[10];
    RailOffset *scaled;

    fp = moby_groups_us[idx];
    if (fp == 0) {
        return;
    }
    self->update_dist = 0xff;
    w = self->pvar;
    t = map_path_table_veldin_us[w->map_path_index];
    len = vec_distance_us(t + 0x10, t + 0x20);
    fn = *(s32 *)t;
    inv = 1.0f / len;
    len = vec_distance_us(t + 0x10, t + *(s32 *)t * 16);
    w->loop = len < 5.0f;
    w->speed = w->unk_08 * NTSC_FRAME_TIME * inv;
    w->spline = t;
    fp = moby_groups_us[idx];
    i = 0;
    cnt = 1;
    while (!(fp[i] & 0x8000)) {
        if (i > 0) {
            j = rand_below_us(i);
            tmp = fp[j];
            fp[j] = fp[i];
            fp[i] = tmp;
        }
        i++;
        cnt++;
    }
    d = (f32)*(s32 *)t * 0.400000006f / (f32)cnt;
    sp1 = w->speed * 0.25f / d;
    fp = moby_groups_us[idx];
    n = cnt - 1;
    k20 = 2.0f;
    k10 = 1.0f;
    km16 = -1.60000002f;
    km015 = -0.150000006f;
    km50 = -5.0f;
    k55 = 5.5f;
    km55 = -5.5f;
    do {
        m = (struct Moby *)(moby_array_base_veldin_us + ((*(u16 *)fp & 0x7fff) << 8));
        w = m->pvar;
        if (m != self) {
            m->mode_flags |= 2;
        }
        if (m->oclass != 0x1d3e && D_001D5470_003B7640[6] != 0) {
            moby_set_class(m, 0x1d3e);
            m->scale = m->pclass->scale * 1.5f;
            moby_anim_blend_us(m, 5, 0, 0);
            moby_update_bounds_us(m);
        }
        w->unk_10 = (f32)n / (f32)cnt * fn;
        w->bob_amplitude = d;
        w->unk_94 = sp1 * rand_range_us(0.75f, 1.25f);
        w->unk_90 = rand_angle_us();
        qzero(&w->unk_20);
        w->unk_82 = 1;
        *(f32 *)&w->unk_20.z = w->unk_04 * rand_range_signed_us(0.5f, 1.0f);
        w->unk_86 = rand_int_us(D_L01_001DE7C0, D_L01_001DE7C0_003B7640[1]);
        w->unk_78 = rand_angle_us();
        w->unk_7C = rand_range_signed_us(rail_member_bob_rate_range_us, D_L01_001DE7C8_003B7640[1]) * DEG_TO_RAD(1.0f) * NTSC_FRAME_TIME;
        w->scale = m->scale / m->pclass->scale;
        w->unk_18 = -1;
        w->unk_1C = 0;
        w->unk_98 = 0;
        if (m->oclass == 0x9b0) {
            V[0].q = 0;
            V[1].q = 0;
            V[2].q = 0;
            V[0].f[1] = 0.75f;
            V[1].f[0] = V[0].f[0] = -2.0999999f;
            V[1].f[1] = -0.75f;
            V[1].f[2] = V[0].f[2] = 0.860000014f;
            V[2].f[0] = -3.0f;
            V[2].f[2] = -0.670000017f;
            vec_scale_us(&V[0], &V[0], w->scale);
            *(vu0_q *)&w->unk_30 = V[0].q;
            vec_scale_us(&V[1], &V[1], w->scale);
            *(vu0_q *)&w->unk_40 = V[1].q;
            vec_scale_us(&V[2], &V[2], w->scale);
            {
                vu0_q T0 = rail_exhaust_offsets_9b0_us[0];
                vu0_q T1 = rail_exhaust_offsets_9b0_us[1];
                vu0_q TV = V[2].q;
                vu0_q T2 = rail_exhaust_offsets_9b0_us[2];
                *(vu0_q *)&w->unk_50 = TV;
                V[3].q = T0;
                V[4].q = T1;
                V[5].q = T2;
            }
            for (k = 0; k < 3; k++) {
                vec_scale_us((u8 *)&w->unk_B0 + k * 16, &V[3 + k], w->scale);
            }
        }
        if (m->oclass == 0x1c87) {
            V[0].q = 0;
            V[1].q = 0;
            V[0].f[0] = -3.70000005f;
            V[0].f[1] = -1.70000005f;
            V[0].f[2] = 4.0f;
            V[1].f[0] = -3.70000005f;
            V[1].f[1] = 1.70000005f;
            V[1].f[2] = 4.0f;
            vec_scale_us(&V[0], &V[0], w->scale);
            *(vu0_q *)&w->unk_30 = V[0].q;
            vec_scale_us(&V[1], &V[1], w->scale);
            {
                vu0_q T0 = rail_exhaust_offsets_1c87_us[0];
                vu0_q T1 = rail_exhaust_offsets_1c87_us[1];
                *(vu0_q *)&w->unk_40 = V[1].q;
                V[2].q = T0;
                V[3].q = T1;
            }
            for (k = 0; k < 2; k++) {
                vec_scale_us((u8 *)&w->unk_B0 + k * 16, &V[2 + k], w->scale);
            }
        }
        if (m->oclass == 0x1a78) {
            V[0].q = 0;
            V[1].q = 0;
            V[0].f[0] = -3.75f;
            V[0].f[1] = 2.5999999f;
            V[0].f[2] = k20;
            V[0].f[3] = k10;
            V[1].f[0] = -3.75f;
            V[1].f[1] = -2.5999999f;
            V[1].f[2] = k20;
            V[1].f[3] = k10;
            vec_scale_us(&V[0], &V[0], w->scale);
            *(vu0_q *)&w->unk_30 = V[0].q;
            vec_scale_us(&V[1], &V[1], w->scale);
            {
                vu0_q T0 = rail_exhaust_offsets_1a78_us[0];
                vu0_q T1 = rail_exhaust_offsets_1a78_us[1];
                *(vu0_q *)&w->unk_40 = V[1].q;
                V[2].q = T0;
                V[3].q = T1;
            }
            for (k = 0; k < 2; k++) {
                vec_scale_us((u8 *)&w->unk_B0 + k * 16, &V[2 + k], w->scale);
            }
        }
        if (m->oclass == 0x1c46) {
            V[0].q = 0;
            V[0].f[0] = km16;
            V[0].f[2] = km015;
            V[0].f[3] = k10;
            vec_scale_us(&V[0], &V[0], w->scale);
            *(vu0_q *)&w->unk_30 = V[0].q;
            V[1].q = 0;
            V[1].f[0] = km16;
            V[1].f[2] = km015;
            V[1].f[3] = k10;
            vec_scale_us(&w->unk_B0, &V[1], w->scale);
        }
        if (m->oclass == 0xb13) {
            V[0].q = 0;
            V[1].q = 0;
            V[0].f[0] = -3.67799997f;
            V[0].f[1] = 0.808000028f;
            V[0].f[2] = 0.100000001f;
            V[0].f[3] = k10;
            V[1].f[0] = -3.67799997f;
            V[1].f[1] = -0.808000028f;
            V[1].f[2] = 0.100000001f;
            V[1].f[3] = k10;
            vec_scale_us(&V[0], &V[0], w->scale);
            *(vu0_q *)&w->unk_30 = V[0].q;
            vec_scale_us(&V[1], &V[1], w->scale);
            *(vu0_q *)&w->unk_40 = V[1].q;
        }
        if (m->oclass == 0x1d94) {
            V[0].q = 0;
            V[1].q = 0;
            V[2].q = 0;
            V[3].q = 0;
            V[0].f[0] = km50;
            V[0].f[1] = k55;
            V[0].f[2] = 4.5f;
            V[0].f[3] = k10;
            V[1].f[0] = km50;
            V[1].f[1] = km55;
            V[1].f[2] = 4.5f;
            V[1].f[3] = k10;
            V[2].f[0] = km50;
            V[2].f[1] = k55;
            V[2].f[2] = k20;
            V[2].f[3] = k10;
            V[3].f[0] = km50;
            V[3].f[1] = km55;
            V[3].f[2] = k20;
            V[3].f[3] = k10;
            vec_scale_us(&V[0], &V[0], w->scale);
            *(vu0_q *)&w->unk_30 = V[0].q;
            vec_scale_us(&V[1], &V[1], w->scale);
            *(vu0_q *)&w->unk_40 = V[1].q;
            vec_scale_us(&V[2], &V[2], w->scale);
            *(vu0_q *)&w->unk_50 = V[2].q;
            vec_scale_us(&V[3], &V[3], w->scale);
            {
                vu0_q T0 = rail_exhaust_offsets_1d94_us[0];
                vu0_q T1 = rail_exhaust_offsets_1d94_us[1];
                vu0_q T2 = rail_exhaust_offsets_1d94_us[2];
                vu0_q TV = V[3].q;
                vu0_q T3 = rail_exhaust_offsets_1d94_us[3];
                *(vu0_q *)&w->unk_60 = TV;
                V[6].q = T0;
                V[7].q = T1;
                V[8].q = T2;
                V[9].q = T3;
            }
            for (k = 0; k < 4; k++) {
                vec_scale_us((u8 *)&w->unk_B0 + k * 16, &V[6 + k], w->scale);
            }
        }
        if (m->oclass == 0x127d) {
            V[0].q = 0;
            V[1].q = 0;
            V[0].f[0] = -0.165000007f;
            V[0].f[1] = 0.699999988f;
            V[0].f[2] = -0.160999998f;
            V[0].f[3] = k10;
            V[1].f[0] = -0.165000007f;
            V[1].f[1] = -0.699999988f;
            V[1].f[2] = -0.160999998f;
            V[1].f[3] = k10;
            vec_scale_us(&V[0], &V[0], w->scale);
            *(vu0_q *)&w->unk_30 = V[0].q;
            vec_scale_us(&V[1], &V[1], w->scale);
            *(vu0_q *)&w->unk_40 = V[1].q;
            {
                RailOffset *walker;
                u8 *dst;
                vu0_q *s;
                scaled = &V[2];
                walker = scaled;
                dst = &w->unk_B0;
                s = (vu0_q *)&w->unk_30;
                for (l = 0; l < 2; l++) {
                    V[2 + l].q = *s;
                    vec_scale_us(dst, walker, w->scale);
                    dst += 16;
                    walker++;
                    s++;
                }
            }
        }
        if (m->oclass == 0x1c4d) {
            V[0].q = 0;
            V[1].q = 0;
            V[0].f[0] = -1.89999998f;
            V[0].f[1] = 0.839999974f;
            V[0].f[2] = -0.200000003f;
            V[0].f[3] = k10;
            V[1].f[0] = -1.89999998f;
            V[1].f[1] = -0.839999974f;
            V[1].f[2] = -0.200000003f;
            V[1].f[3] = k10;
            vec_scale_us(&V[0], &V[0], w->scale);
            *(vu0_q *)&w->unk_30 = V[0].q;
            vec_scale_us(&V[1], &V[1], w->scale);
            {
                vu0_q T0 = rail_exhaust_offsets_1c4d_us[0];
                vu0_q T1 = rail_exhaust_offsets_1c4d_us[1];
                *(vu0_q *)&w->unk_40 = V[1].q;
                V[2].q = T0;
                V[3].q = T1;
            }
            for (k = 0; k < 2; k++) {
                vec_scale_us((u8 *)&w->unk_B0 + k * 16, &V[2 + k], w->scale);
            }
        }
        if (m->oclass == 0x1290) {
            V[0].q = 0;
            V[1].q = 0;
            V[2].q = 0;
            V[0].f[0] = -0.823000014f;
            V[0].f[1] = 0.698000014f;
            V[0].f[2] = -0.218999997f;
            V[0].f[3] = k10;
            V[1].f[0] = -0.823000014f;
            V[1].f[1] = -0.698000014f;
            V[1].f[2] = -0.218999997f;
            V[1].f[3] = k10;
            V[2].f[0] = -1.37600005f;
            V[2].f[2] = 0.208000004f;
            V[2].f[3] = k10;
            vec_scale_us(&V[0], &V[0], w->scale);
            *(vu0_q *)&w->unk_30 = V[0].q;
            vec_scale_us(&V[1], &V[1], w->scale);
            *(vu0_q *)&w->unk_40 = V[1].q;
            vec_scale_us(&V[2], &V[2], w->scale);
            *(vu0_q *)&w->unk_50 = V[2].q;
            {
                RailOffset *walker;
                u8 *dst;
                vu0_q *s;
                scaled = &V[3];
                walker = scaled;
                dst = &w->unk_B0;
                s = (vu0_q *)&w->unk_30;
                for (l = 0; l < 3; l++) {
                    V[3 + l].q = *s;
                    vec_scale_us(dst, walker, w->scale);
                    dst += 16;
                    walker++;
                    s++;
                }
            }
        }
        if (m->oclass == 0x1340) {
            V[0].q = 0;
            V[1].q = 0;
            V[0].f[0] = -0.215000004f;
            V[0].f[1] = 2.13199997f;
            V[0].f[2] = -0.319000006f;
            V[0].f[3] = k10;
            V[1].f[0] = -0.215000004f;
            V[1].f[1] = -2.13199997f;
            V[1].f[2] = -0.319000006f;
            V[1].f[3] = k10;
            vec_scale_us(&V[0], &V[0], w->scale);
            *(vu0_q *)&w->unk_30 = V[0].q;
            vec_scale_us(&V[1], &V[1], w->scale);
            {
                vu0_q T0 = rail_exhaust_offsets_1340_us[0];
                vu0_q T1 = rail_exhaust_offsets_1340_us[1];
                *(vu0_q *)&w->unk_40 = V[1].q;
                V[2].q = T0;
                V[3].q = T1;
            }
            for (k = 0; k < 2; k++) {
                vec_scale_us((u8 *)&w->unk_B0 + k * 16, &V[2 + k], w->scale);
            }
        }
        m->state = 1;
        if (level_current_us != 0x10 && level_current_us != 1 && level_current_us != 5 && level_current_us != 0xe) {
            m->draw_dist = 0xbe;
        }
        n--;
    } while (*fp++ >= 0);
}
/* localdecomp:end func_L01_003B7640 */

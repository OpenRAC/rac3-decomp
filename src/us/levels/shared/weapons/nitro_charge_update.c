#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_00361FA8 (src/levels/shared/L01_0035F480.c). */
#include "common.h"

typedef int s128 __attribute__((mode(TI)));
typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} __attribute__((aligned(16))) S_38C110v;

#include "vu0.h"
typedef struct { f32 x,y,z,w; } __attribute__((aligned(16))) V_0035FEC8;
extern u8 nitro_weapon_row_us[];
typedef struct { u8 pad; u8 kind; u8 rest[238]; } Row_0035FEC8;
extern Row_0035FEC8 D_L01_002C5600_0035FEC8[];
extern u8 *D_L01_00221098[];
#include "vu0.h"
extern f32 D_L01_001DD710;
extern u8 hero_position_us[];
extern void func_L01_00361D60_003609D0(void *);
extern void func_L01_003609D0(void *);
extern void func_L01_00361AC0_003609D0();
extern void fe_func_003A9440(s32, s32);
extern void fe_func_0038AF30(s32, s32, s32, s32, unsigned long);
extern s16 screen_state_us[];
#include "vu0.h"
typedef struct {
    u8 pad00[0x18];
    f32 f18;
    u8 pad1C[0x14];
    f32 f30;
    f32 f34;
} S_00360A48;
typedef struct {
    vu0_v4 p[4];
    s32 c40, c44, c48, c4C;
    f32 uv[4][2];
    long tag0, texture, tag1, tag2;
} Strip_00360A48;
typedef struct { u8 p0; u8 kind; u8 pad[0xEE]; } Gun_00360A48;
extern f32 D_L01_001DD718;
extern f32 D_L01_001DD71C;
extern f32 agents_marker_red_colours;
extern f32 D_L01_001DD724;
extern f32 agents_out_count_us;
extern f32 agent_bullet_glow_texture;
extern u8 D_L01_001E2A40[];
extern u8 hero_gravity_down_us[];
extern f32 D_L01_0028C6B0[][3];
extern s32 D_L01_0028C8A8[];
extern f32 D_L01_0028C950[];
extern void fe_func_003A9440_003612E0(s32, unsigned long);
extern long fe_func_00389598(s32);
extern void fe_func_0038C750(void);
extern f32 fe_func_0038DB48(f32);
extern f32 func_00388960(f32);
extern void fe_func_00382760(void *, f32, f32, f32);
extern void fe_func_0038D028(void *, void *, void *);
extern void fe_func_003D3A24(s32, void *, void *, void *, s32);
extern void fe_func_0038D328(s128 *, S_38C110v *);
extern void fe_func_0038D640(s128 *, void *, s128 *);
extern void func_003886E8(s128 *, s128 *, f32);
extern void func_L01_003612E0(s128 *, f32, f32, f32, s32, f32, s32, s32);
#include "vu0.h"
extern u8 nitro_weapon_row_us[];
typedef struct { u8 pad0; u8 active; u8 pad2[238]; } Row_00361690;
extern Row_00361690 D_L01_002C5600_00361690[];
extern u8 *hero_moby[];
extern f32 D_L01_001DD718;
extern f32 D_L01_001DD724;
extern f32 D_L01_001DD71C;
extern f32 D_L01_001DD728_00361690;
extern f32 agents_marker_red_colours;
extern f32 agent_bullet_glow_texture;
extern f32 D_L01_001DD70C;
extern f32 D_L01_001E1AA0;
extern f32 D_L01_001E1AA4;
extern f32 D_L01_001E1AA8;
extern f32 D_L01_001E1AAC;
extern f32 D_L01_001E1AB0;
extern f32 D_L01_001E1AB4;
#include "vu0.h"
typedef struct {
    S_38C110v p[4];
    s32 c40,c44,c48,c4C;
    f32 uv[4][2];
    unsigned long tag0, texture, tag1, tag2;
} Strip_00361AC0;
extern s32 agent_bullet_glow_color, agent_bullet_spin_degrees, agent_bullet_spark_size, agent_bullet_glow_size, agent_bullet_tracer_distance, D_L01_001DD744;
extern s32 D_L01_001DD748;
extern f32 D_L01_001DD704;
extern u8 nitro_weapon_row_us[];
typedef struct { u8 p0; u8 kind; u8 pad[0xEE]; } Gun_00361AC0;
extern Gun_00361AC0 weapon_table_l01_us_l01[];
extern s16 D_L01_002B3080[][8];
extern S_38C110v D_L01_002B2B80[];
extern f32 D_L01_002B3480[][2];
extern f32 D_L01_002B3484[][2];
typedef struct { u8 pad[0x25C0]; u8 *moby; } Hero_00361AC0;
extern Hero_00361AC0 D_001A4BE0_00361AC0;
#include "vu0.h"
typedef struct {
    S_38C110v p[4];
    s32 c40,c44,c48,c4C;
    f32 uv[4][2];
    unsigned long tag0, texture, tag1, tag2;
} Strip_00361D60;
extern s32 agent_bullet_glow_color, agent_bullet_spin_degrees, agent_bullet_spark_size, agent_bullet_glow_size, agent_bullet_tracer_distance, D_L01_001DD744;
extern s32 D_L01_001DD748;
extern f32 D_L01_001DD704;
extern s16 D_L01_002B3080[][8];
extern S_38C110v D_L01_002B2B80[];
extern f32 D_L01_002B3480[][2];
extern f32 D_L01_002B3484[][2];
typedef struct { u8 pad[0x25C0]; u8 *moby; } Hero_00361D60;
extern Hero_00361D60 D_001A4BE0_00361D60;


/* localdecomp:start func_L01_00361218 */
typedef struct {
    vu0_v4 v0;
    u8 p10[0x20];
    vu0_v4 v30;
    u8 p40[4];
    s32 w44;
    s32 w48;
    s32 w4C;
    s32 w50;
    s32 w54;
    s32 w58;
} S_00361FA8;
typedef struct { u8 pad[0x25C0]; u8 *moby; } Hero_00361FA8;
extern Hero_00361FA8 hero_us;
extern u8 *coll_hit_moby_us[];
extern s32 level_current_us;
extern u8 D_L01_001DB030;
extern u8 coll_result_us[];
extern u8 coll_hit_point_us_l01[];
extern u8 coll_hit_normal_us[];
extern u8 D_L01_001DD790_00361218[8];
__asm__(".extern D_L01_001DD790_00361218, 8");
extern s32 D_L01_001E1178;
__asm__(".extern D_L01_001E1178, 4");
extern void blob_shadow_add(void *, f32);
extern f32 func_00389380(f32, f32);
extern void gravity_up(void *, void *);
extern void func_00388830(void *, void *, f32);
extern void func_00388758(void *, void *, void *);
extern f32 func_00388730(void *, void *);
extern f32 func_00388978(f32);
extern f32 func_00388960(f32);
extern void func_003890D8(void *, void *);
extern void func_00388EB8(void *, void *, void *);
extern void projectile_curve_update(s32, void *, s32);
extern void projectile_gravity(void *, void *, f32);
extern s32 hero_ground_carry_check(void);
extern void vec_copy_unless_flag(void *, void *);
extern s32 func_003CE740(void *, void *, s32, void *, s32);
extern s32 func_003BF5E0();
extern void moby_set_state(void *, s32, s32);
extern void vec_reflect(void *, void *, void *);
extern s32 coll_sphere_push(void *, s32, void *, f32);
extern f32 dist2_xy(void *, void *);
extern s32 func_00388398(void *);
extern f32 func_0037E250(f32, f32);
extern void *nitro_blast_spawn_us(s32, void *, void *, s32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32);
extern void *eruptor_blast_spawn_us(void *, void *, void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32);
extern void func_0039FE80(s32, s32, s32);
extern void func_003BD360(void *);

void nitro_charge_update_us(u8 *o) {
    S_00361FA8 *s;
    vu0_v4 v20;
    vu0_v4 *p20;
    vu0_v4 v30;
    vu0_v4 v40;
    vu0_v4 v50;
    vu0_v4 v60;
    vu0_v4 m70[4];
    vu0_v4 vb0;
    u8 *hero;
    u8 *t;
    u8 *gq;
    f32 f;
    f32 g;
    s32 h;
    s32 idx;

    s = *(S_00361FA8 **)(o + 0x68);
    blob_shadow_add(o, 0.75f);
    switch (o[0x20]) {
    case 0:
        *(f32 *)(o + 0xF0) = func_00389380(*(f32 *)(o + 0xF0), 0.069813177f);
        *(f32 *)(o + 0xF4) = func_00389380(*(f32 *)(o + 0xF4), 0.189077333f);
        gravity_up(o + 0x10, &v30);
        func_00388830(&v40, o + 0xE0, 1.0f);
        func_00388758(&v60, &v40, &v30);
        f = func_00388730(&v40, &v30) * 0.5f;
        func_003886E8((s128 *)&v50, (s128 *)&v60, func_00388978(f));
        v50.w = func_00388960(f);
        func_003890D8(&v50, m70);
        func_00388EB8(o + 0xC0, m70, o + 0xC0);
        p20 = &v20;
        *p20 = *(vu0_v4 *)(o + 0x10);
        vec_add_ab(o + 0x10, o + 0x10, s);
        projectile_curve_update(s->w44, s, 0);
        projectile_gravity(o + 0x10, s, 0.00333333341f);
        if (hero_ground_carry_check() != 0) {
            vec_copy_unless_flag(o + 0x10, o + 0x10);
        }
        *(s32 *)(hero_us.moby + 0x98) = 0;
        if (func_003CE740(p20, o + 0x10, 0, o, 0) != 0) {
            t = coll_hit_moby_us[0];
            if (t == 0) {
                goto l23c;
            }
            h = *(s16 *)(t + 0xAA);
            if (h == 0x1865 || h == 0 || h == 0x1885) {
                moby_set_state(o, 0, -1);
            } else {
                if (func_003BF5E0(t) != 0) {
                    goto l23c;
                }
                moby_set_state(o, 1, -1);
            }
            goto l274;
l23c:
            moby_set_state(o, 2, -1);
            s->w4C = 10;
            s->v30 = *(vu0_v4 *)coll_hit_normal_us;
            vec_reflect(s, s, &s->v30);
        }
l274:
        hero = hero_us.moby;
        *(s32 *)(hero + 0x98) = *(s32 *)(*(u8 **)(hero + 0x24) + 0x10);
        if (coll_sphere_push(o + 0x10, 0, hero_us.moby, 1.5f) != 0) {
            gq = coll_result_us;
            t = *(u8 **)(gq + 0x18);
            if (t != 0 && func_003BF5E0(t) == 0) {
                t = *(u8 **)(gq + 0x18);
                if (t != 0 && *(u8 **)(t + 0x24) != 0 && *(u8 *)(*(u8 **)(t + 0x24) + 0x46) == 5) {
                    if (*(s16 *)(t + 0xAA) != 0x1AE6) {
                        moby_set_state(o, 1, -1);
                    }
                }
            }
        }
        if (D_L01_001DB030 != 0) {
            if (level_current_us == 5) {
                if (*(f32 *)(o + 0x18) <= 32.5f) {
                    moby_set_state(o, 1, -1);
                } else {
                    g = dist2_xy(D_L01_001DD790_00361218, o + 0x10);
                    if (400.0f < g) {
                        moby_set_state(o, 1, -1);
                    }
                }
            }
        }
        gravity_up(o + 0x10, &m70[3]);
        func_00388830(&m70[3], &m70[3], -1.0f);
        vec_add_ab(&m70[3], o + 0x10, &m70[3]);
        func_00388398(&s->w48);
        if (s->w48 < 10) {
            if (func_003CE740(o + 0x10, &m70[3], 0, o, 0) != 0) {
                moby_set_state(o, 1, -1);
            }
        }
        break;
    case 2:
        if (func_00388398(&s->w4C) == 0) {
            vec_add_ab(o + 0x10, o + 0x10, s);
            projectile_curve_update(s->w44, s, 0);
            projectile_gravity(o + 0x10, s, 0.00333333341f);
            vec_copy_unless_flag(o + 0x10, o + 0x10);
        } else {
            moby_set_state(o, 1, -1);
        }
        break;
    case 1:
        gravity_up(o + 0x10, &vb0);
        func_00388830(&vb0, &vb0, -20.0f);
        vec_add_ba(&vb0, &vb0, o + 0x10);
        if (func_003CE740(o + 0x10, &vb0, 2, o, 0) != 0) {
            vb0 = *(vu0_v4 *)coll_hit_point_us_l01;
        }
        if (s->w50 == 0) {
            nitro_blast_spawn_us(s->w54, o + 0x10, &vb0, 0x18, 0x41, 0x1AFF2020, 0x1AFF2020, 0xFF2020, 0xFF2020, 120, s->w58,
                                       func_0037E250(0.0145444116f, 0.0290888231f), 0.09f, 5.0f, 1.5f);
        } else {
            eruptor_blast_spawn_us(o + 0x10, &vb0, s, 0x18, 0x41, 0x1AFF2020, 0x1AFF2020, 0xFF2020, 0xFF2020, 120,
                                       func_0037E250(0.0145444116f, 0.0290888231f), 0.09f, 5.0f, 1.5f);
        }
        func_0039FE80(0, 0, (s32)o);
        D_L01_001E1178 = 0;
        func_003BD360(o);
        break;
    case 3:
        D_L01_001E1178 = 0;
        func_003BD360(o);
        break;
    }
}
/* localdecomp:end func_L01_00361218 */

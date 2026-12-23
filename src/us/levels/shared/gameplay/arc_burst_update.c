#include "common.h"
#include "names/us/levels/level_05.h"
#include "names/us/levels/shared.h"
#include "vu0.h"

/* NTSC-U counterpart of func_L05_0036B268 (src/levels/shared/L05_0036B268.c) */
/* localdecomp:start func_L05_00369D58 */
typedef int u128_00369D58 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_00369D58;
typedef struct { V_00369D58 v0; u8 pad10[0x20]; } ArcBurstDamageInfo;
typedef struct { s32 w0; s32 w4; s32 w8; } ArcBurstPvars;
typedef struct { u8 pad00[1]; u8 b1; u8 pad02[0x6A]; f32 f6C; u8 pad70[0x80]; } ArcBurstWeaponRow;
typedef struct { u8 pad00[0x25C0]; u8 *w25C0; } ArcBurstHero;

extern ArcBurstHero hero_us;
extern u8 item_weapon_rows_us[];
extern ArcBurstWeaponRow weapon_table_daxx_us[];
extern u8 *coll_query_moby_list_daxx_us[];
extern u128_00369D58 collision_hit_point_us;
extern u8 D_L05_0028DE80[];
extern void arc_burst_draw(u8 *);
extern s32 func_00388398(void *);
extern void arc_burst_spawn_effects_us(u8 *);
extern s32 func_003CF790(void *, s32, void *, s32, f32);
extern u8 *func_0037E0B8(void *);
extern void gravity_up(void *, void *);
extern void func_00388830(void *, void *, f32);
extern void arc_add(u8 *, u8 *, s32);
extern void func_L01_0034BF98(void *, s32, s32);
extern void damage_info_fill(void *, void *, s32, f32, void *);
extern void damage_queue(void *, void *);
extern f32 func_0037E2A8(void);
extern void func_0037E4B8(void *, f32, f32, f32);
extern s32 func_003CE740(void *, void *, s32, void *, s32);
extern void arcs_update();
extern void func_L01_004026A0_00369D58(void *, void *);
extern void func_003BD360(void *);

void arc_burst_update(u8 *o) {
    ArcBurstPvars *p;
    V_00369D58 a;
    V_00369D58 c;
    V_00369D58 b;
    ArcBurstDamageInfo cc;
    s32 n;
    s32 i;
    u8 **ps;
    f32 r1;
    f32 sc;

    p = *(ArcBurstPvars **)(o + 0x68);
    if (func_00388398(p) == 0) {
        arc_burst_spawn_effects_us(o);
        n = func_003CF790(o + 0x10, 1, o, 0, 10.0f);
        if (n != 0 && weapon_table_daxx_us[item_weapon_rows_us[0x3F]].b1 != 0 && n > 0) {
            ps = coll_query_moby_list_daxx_us;
            for (i = n; i != 0; i--, ps++) {
                u8 *t = func_0037E0B8(*ps);
                if (t == 0) {
                    continue;
                }
                if ((*(u16 *)(*ps + 0x34) & 0x4000) == 0) {
                    continue;
                }
                if (*ps == hero_us.w25C0) {
                    continue;
                }
                gravity_up(o + 0x10, &c);
                func_00388830(&c, &c, *(f32 *)(t + 0x10));
                vec_add_ba(&a, *ps + 0x10, &c);
                arc_add(o, (u8 *)&a, 5);
                if (p->w0 == 0x1D) {
                    if (weapon_table_daxx_us[item_weapon_rows_us[0x3F]].b1 >= 2) {
                        func_L01_0034BF98(*ps, 0x3F, p->w4);
                    }
                }
                vec_sub_ba(&b, *ps + 0x10, o + 0x10);
                func_00388830(&b, &b, 1.5f);
                func_00388830(&cc, &cc, 2.0f);
                {
                    ArcBurstWeaponRow *r = &weapon_table_daxx_us[item_weapon_rows_us[0x3F]];
                    sc = r->f6C * 0.001f;
                }
                if (p->w8 != 0) {
                    damage_info_fill(&cc, o, 0x110000, sc, &b);
                } else {
                    damage_info_fill(&cc, o, 0x210000, sc, &b);
                }
                cc.v0 = b;
                *(s32 *)((u8 *)&cc + 0x20) = 1;
                cc.v0.w = 5627.925f;
                *((u8 *)&cc + 0x18) = 5;
                *((u8 *)&cc + 0x19) = 3;
                *(u16 *)((u8 *)&cc + 0x1A) = *(u16 *)(*ps + 0xAA);
                damage_queue(*ps, &cc);
            }
        }
        r1 = func_0037E2A8();
        func_0037E4B8(&a, 7.0f, r1, func_0037E2A8());
        vec_add_ab(&a, &a, o + 0x10);
        if (func_003CE740(o + 0x10, &a, 0, o, 0) != 0) {
            *(u128_00369D58 *)&a = collision_hit_point_us;
        }
        arc_add(o, (u8 *)&a, 5);
        arcs_update(o);
        func_L01_004026A0_00369D58(arc_burst_draw, o);
    } else {
        s32 j;
        for (j = 15; j >= 0; j--) {
            u8 *e = D_L05_0028DE80 + j * 0xB0;
            *(s32 *)(e + 0x9C) = 0;
        }
        func_003BD360(o);
    }
}
/* localdecomp:end func_L05_00369D58 */

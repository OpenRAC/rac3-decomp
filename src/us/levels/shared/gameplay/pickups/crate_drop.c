#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_0033C030 (src/levels/shared/L01_0033C030.c). */
#include "common.h"
#include "vu0.h"
/* localdecomp:start func_L01_0033B940 */
typedef struct {
    u8 p0[0x230];
    s32 w230;
    u8 p234[0x28C8 - 0x234];
    u8 b28C8;
} CrateDropHero;

typedef struct {
    u8 p0[0xF6];
    s16 hF6;
    u8 pF8[3];
    u8 bFB;
    u8 pFC[0x30];
    u8 *w12C;
} CrateDropVars;

extern s32 crate_debris_count_us;
__asm__(".extern D_L01_001DCFF0, 4");
extern u8 help_slots_us[];
extern CrateDropHero hero_us;
extern u8 *particle_type_textures_us[];
extern u8 zero_vector_us_l01[] __attribute__((section(".sdata")));
extern u16 crate_1fa_help_count_us[];

extern s32 func_0037E1D8(s32);
extern void moby_killed_us(void *, s32, s32);
extern s32 help_show(s32, s32);
extern void func_L01_0044EBF8(void *, s32, f32);
extern f32 rand_range_signed(f32, f32);
extern u8 *particle_spawn_ember_us(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
extern void func_0037E2F0(void *, f32, f32);
extern void func_00388830(void *, void *, f32);
extern void particle_spawn_ray_us(void *, void *, s32, f32);
extern s32 ammo_crate_pick(void *, s32 *);
extern void ammo_pickup_spawn_us(void *, s32, s32, s32);

void crate_drop_us(u8 *self) {
    CrateDropVars *t;
    s32 lv;
    s32 k;
    s32 n;
    s32 cnt;
    s32 x;
    s32 sel;
    u8 *sv;
    u8 *p;
    vu0_v4 v0;
    vu0_v4 v1;
    vu0_v4 v2;
    f32 big;

    t = *(CrateDropVars **)(self + 0x68);
    x = t->hF6 == 0;
    if (*(s16 *)(self + 0xAA) == 0x1F5 || *(s16 *)(self + 0xAA) == 0x200 ||
        *(s16 *)(self + 0xAA) == 0x1F7 || *(s16 *)(self + 0xAA) == 0x1FA) {
        x = 0;
    }
    if (x != 0) {
        lv = crate_debris_count_us;
        if (lv >= 21) {
            k = 0;
        } else if (lv >= 11) {
            k = 1;
        } else {
            k = 2;
        }
        moby_killed_us(self, 0x100, func_0037E1D8(2) + k);
        return;
    }
    if (*(s16 *)(self + 0xAA) == 0x1F5 || *(s16 *)(self + 0xAA) == 0x200) {
        goto tail;
    }
    if (*(s16 *)(self + 0xAA) == 0x1F7) {
        sv = help_slots_us;
        if (*(u16 *)(sv + 0xF048) == 0) {
            help_show(0x1406, 0x108);
            if (*(u16 *)(sv + 0xF048) == 0) {
                *(u16 *)(sv + 0xF048) = 1;
            }
        }
        hero_us.b28C8 = hero_us.b28C8 + 1;
        big = 157500.0f;
        hero_us.w230 = hero_us.w230 + 1800;
        func_L01_0044EBF8(self, 1, 0.0f);
        k = 1;
        *(vu0_q *)&v0 = *(vu0_q *)(self + 0x10);
        v0.z = v0.z + 0.5f;
        do {
            p = particle_spawn_ember_us(&v0, zero_vector_us_l01, 60, 6, 0x904020, (s32)rand_range_signed(1.0f, -1.0f),
                                  big * 6.0f, 1000.0f, 0.0f, 0.0f, 0.0f);
            if (p != 0) {
                p[2] = particle_type_textures_us[0x170 / 4][1];
            }
            k--;
        } while (k >= 0);
        k = 1;
        do {
            p = particle_spawn_ember_us(&v0, zero_vector_us_l01, 60, 0x7F, 0x804020, (s32)rand_range_signed(1.0f, -1.0f),
                                  big * 5.0f, 1000.0f, 0.0f, 0.0f, 0.0f);
            if (p != 0) {
                p[2] = particle_type_textures_us[0x170 / 4][0];
            }
            k--;
        } while (k >= 0);
        n = 0x1D;
        do {
            func_0037E2F0(&v1, 1.5f, 2.0f);
            vec_add_ab(&v1, &v1, &v0);
            vec_sub_ab(&v2, &v0, &v1);
            func_00388830(&v2, &v2, 0.333333343f);
            particle_spawn_ray_us(&v1, &v2, 0x2D, 5.0f);
            n--;
        } while (n >= 0);
        goto tail;
    }
    if (*(s16 *)(self + 0xAA) == 0x1FA) {
        t->w12C[0xBC] = 1;
        *(s32 *)(t->w12C + 0xB8) = 0;
        if (crate_1fa_help_count_us[0] == 0) {
            help_show(0x1409, 0x10B);
        }
        goto tail;
    }
    switch (t->bFB) {
    case 1: sel = 0x27; break;
    case 2: sel = 0x2F; break;
    case 3: sel = 0x47; break;
    case 4: sel = 0x37; break;
    case 5: sel = 0x6F; break;
    case 6: sel = 0x3F; break;
    case 7: sel = 0x5F; break;
    case 8: sel = 0x11; break;
    case 9: sel = 0x7F; break;
    case 10: sel = 0x77; break;
    case 11: sel = 0x57; break;
    case 12: sel = 0x4F; break;
    case 13: sel = 0x67; break;
    case 14: sel = 0x97; break;
    case 15: sel = 0x13; break;
    case 16: sel = 0x16; break;
    case 0:
    default: sel = -1; break;
    }
    x = sel;
    cnt = ammo_crate_pick(self, &x);
    for (k = 0; k < cnt; k++) {
        ammo_pickup_spawn_us(self + 0x10, x, -1, 0);
    }
tail:
    if (*(s16 *)(self + 0xB4) != 0) {
        *(s16 *)(self + 0xB4) = 0;
    }
    moby_killed_us(self, 0x100, 0);
}
/* localdecomp:end func_L01_0033B940 */

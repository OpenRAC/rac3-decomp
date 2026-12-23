#include "common.h"

typedef struct {
    u8 p0[0x34];
    u16 h34;
    u8 p36[0x66];
    s32 w9C;
} M_004BB3E0;
typedef struct {
    u8 p0[0x1A0];
    s32 w1A0;
} P_004BB3E0;
typedef struct {
    u8 p0[0xBF4];
    M_004BB3E0 *wBF4;
    M_004BB3E0 *wBF8;
    u8 pBFC[4];
    f32 fC00;
    f32 fC04;
    u8 pC08[0xAC4];
    f32 f16CC;
    u8 p16D0[0x380];
    s32 w1A50;
    u8 p1A54[4];
    s32 w1A58;
    u8 p1A5C[0x28];
    s32 w1A84;
    u8 p1A88[0x108];
    u8 a1B90[0x150];
    u8 a1CE0[0x8E0];
    M_004BB3E0 *w25C0;
    u8 p25C4[0x20];
    u8 b25E4;
    u8 p25E5;
    u8 b25E6;
    u8 p25E7[0x269];
    s32 w2850;
    s32 w2854;
    u16 h2858;
} G_004BB3E0;

/* localdecomp:start func_L30_004BB3E0 */
/* Ps2EeAs only uses $gp for this if it knows the size before the use. */
__asm__(".extern D_L30_001DBBD8, 4");
extern G_004BB3E0 D_001A4BE0;
extern P_004BB3E0 *D_001D52FC;
extern s32 D_001D545C;
extern s32 D_001D4BA0;
extern f32 D_L30_001DBBD8;
extern void func_00394F48();
extern void func_00394F90();
extern void func_00395478();
extern void func_00393348(s32, s32, void *, void *, void *, s32, s32);
extern void func_L01_0041C828(s32);
extern void func_L01_00425FE0(s32);
extern void func_L01_0044E740(void *);
extern void func_L01_004436F4(void *);
extern void func_L01_004E04E8(void);
extern void func_L01_004E1560(void);
extern void func_L01_004E2ED0(void);
extern void func_L01_004EAA80(void);
extern void func_L01_004ED188(void);
extern void func_L01_0050FDD8(s32, s32);
extern void func_L01_0050FED0(void);
extern void func_L01_005108C0(s32);
extern void func_L01_004ED658(s32);
extern void func_L30_004BC210(s32);
extern void func_L30_004CF4B0(s32, s32);

/* Changes the hero's body to the given kind and moby if it differs: stops firing and sounds,
   sets up health and per-body values (Clank, or the vid-comic form with its movement limits),
   then enters the given state. */
void func_L30_004BB3E0(s32 body_kind, s32 state, M_004BB3E0 *body_moby) {
    G_004BB3E0 *hero_data = &D_001A4BE0;

    if (hero_data->b25E4 != body_kind) {
        if (hero_data->b25E4 != 0) {
            func_L01_004ED658(0);
        }
        body_moby->h34 &= 0xFFBE;
        func_L01_004EAA80();
        hero_data->b25E6 = 1;
        func_L01_004ED188();
        hero_data->w25C0 = hero_data->wBF8;
        func_L01_0044E740(hero_data->a1B90);
        func_L01_0044E740(hero_data->a1CE0);
        hero_data->w25C0->w9C = -1;
        func_L01_005108C0(1);
        func_L01_004E1560();
        func_L01_004E04E8();
        hero_data->b25E4 = body_kind;
        hero_data->wBF4 = body_moby;
        hero_data->w25C0 = body_moby;
        if (hero_data->b25E4 == 2) {
            hero_data->f16CC = D_L30_001DBBD8;
        }
        if (hero_data->b25E4 == 1) {
            hero_data->f16CC = 1.1f;
            if (D_001D52FC->w1A0 & 0x10) {
                func_00393348(0x23, 0, func_00394F48, func_00394F90, func_00395478, 0, 0);
                func_L01_0041C828(3);
            }
        }
        func_L30_004BC210(1);
        {
            G_004BB3E0 *hero_data2 = &D_001A4BE0;

            hero_data2->w25C0->h34 |= 6;
            hero_data2->fC00 = 1.0f;
            hero_data2->fC04 = 1.0f;
            func_L01_0050FED0();
            func_L01_004436F4(hero_data2->w25C0);
            func_L01_004E2ED0();
            switch (body_kind) {
            case 1:
                hero_data2->h2858 = *(u16 *)&hero_data2->w2850;
                hero_data2->w2850 = hero_data2->w2854;
                if (hero_data2->w2854 >= 5) {
                    hero_data2->w2850 = 4;
                }
                hero_data2->w1A50 = 0;
                hero_data2->w1A58 = 0;
                if (D_001D545C == 0x17 && D_001D4BA0 != body_kind) {
                    func_L01_00425FE0(1);
                }
                func_L01_0050FDD8(0x14, 0);
                break;
            case 3:
                break;
            case 5:
                *(s32 *)((u8 *)hero_data2 + 0x98) = 0;
                *(f32 *)((u8 *)hero_data2 + 0x1B0C) = *(f32 *)((u8 *)hero_data2 + 0x84);
                *(f32 *)((u8 *)hero_data2 + 0x1AF4) = *(f32 *)((u8 *)hero_data2 + 0x1AF0) = *(f32 *)((u8 *)hero_data2 + 0x1AEC) = 14.5f;
                *(f32 *)((u8 *)hero_data2 + 0x1AE4) = *(f32 *)((u8 *)hero_data2 + 0x1AE0) = 1.0f;
                *(f32 *)((u8 *)hero_data2 + 0x1AE8) = 3.0f;
                *(s32 *)((u8 *)hero_data2 + 0x1B34) = -1;
                *(s32 *)((u8 *)hero_data2 + 0x1B04) = 1;
                *(s32 *)((u8 *)hero_data2 + 0x1B08) = 0;
                break;
            }
            func_L30_004CF4B0(state, 2);
        }
    }
}
/* localdecomp:end func_L30_004BB3E0 */

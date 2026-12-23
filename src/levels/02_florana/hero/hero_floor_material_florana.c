#include "common.h"

/* localdecomp:start func_L02_004BDA00 */
typedef struct B_4BDA00 { char p0[0x1A8]; s32 x1A8; } B_4BDA00;
typedef struct A_4BDA00 { char p0[0x24]; B_4BDA00 *x24; } A_4BDA00;
typedef struct S_4BDA00 {
    char p0[0x88]; f32 x88;
    char p1[0x118 - 0x8C]; f32 x118;
    char p2[0x1DC - 0x11C]; s16 hurt_repeat_timer; s16 x1DE;
    char p3[0x338 - 0x1E0]; f32 x338; f32 x33C;
    char p4[0x350 - 0x340]; f32 water_height; f32 x354;
    char p5[0x360 - 0x358]; s32 x360;
    char p6[4]; s16 x368;
    char p7[2]; s16 x36C;
    char p8[0x46E - 0x36E]; u8 x46E;
    char p9[0x1470 - 0x46F]; s16 floor_material;
    char p10[0x1474 - 0x1472]; u8 x1474; u8 x1475; u8 x1476; u8 x1477; u8 x1478; u8 x1479;
    u8 x147A; u8 x147B; u8 x147C; u8 x147D; u8 x147E; u8 x147F;
    char p11[0x25C0 - 0x1480]; A_4BDA00 *x25C0; s32 state;
    char p12[4]; s32 x25CC;
    char p13[0x25E4 - 0x25D0]; u8 body;
    char p14[0x25EA - 0x25E5]; u8 x25EA;
    char p15[3]; u8 x25EE;
    char p16[0x2848 - 0x25EF]; f32 x2848;
    char p17[4]; s32 x2850;
} S_4BDA00;

extern S_4BDA00 D_001A4BE0;
extern u8 D_00142CAD_4BDA00[];
__asm__(".extern D_00142CAD_4BDA00, 16");
extern s32 D_00142668_4BDA00[];
__asm__(".extern D_00142668_4BDA00, 16");
extern void func_0038CBA0();
extern void func_L01_004DFEA0();
extern void func_L01_004E7C88();
extern s32 func_L02_004D36C0();

/* Florana's floor material check: clears the per-frame material flags, sets those for the
   material under the hero, hurts him on material 0x11 for an eighth of the value at D_00142668
   (probably maximum health), and changes his state for liquid or hazard surfaces. */
void func_L02_004BDA00(void) {
    s16 material;
    u8 saved_byte;
    s32 grounded;
    material = D_001A4BE0.floor_material;
    saved_byte = D_001A4BE0.x147F;
    func_0038CBA0(&D_001A4BE0.floor_material, 0x10);
    D_001A4BE0.x147F = saved_byte;
    D_001A4BE0.floor_material = material;
    D_001A4BE0.x25EA = 0;
    D_001A4BE0.x368 = 0;
    if (D_001A4BE0.x25EE != 0) return;
    grounded = 0;
    if (D_001A4BE0.x360 != 0 || (D_001A4BE0.state == 0x80 && D_001A4BE0.x33C < 0.4f)) grounded = 1;
    if (material == -1) return;
    if (material == 2 || material == 0x11 || material == 0x12) {
        if (D_001A4BE0.x1DE == 0 && (D_001A4BE0.x36C == 0 || D_001A4BE0.x33C < 2.5f)) {
            D_001A4BE0.x1479 = 1;
            if (D_001A4BE0.body == 0 && D_00142CAD_4BDA00[0] != 0) D_001A4BE0.x368 = 1;
        }
    }
    if (material == 0x11) {
        if (D_001A4BE0.hurt_repeat_timer == 0 && D_001A4BE0.x36C == 0 && D_001A4BE0.x25CC != 7) {
            func_L01_004DFEA0(D_00142668_4BDA00[0] / 8);
            D_001A4BE0.hurt_repeat_timer = 0x4B;
            func_L02_004D36C0(0xB1, 1);
        }
    }
    if (material == 0xE) {
        D_001A4BE0.x1476 = 1;
        D_001A4BE0.x2848 = 0.2f;
        D_001A4BE0.water_height = D_001A4BE0.x338 + 0.2f;
    }
    if (material == 0) {
        f32 water_depth = D_001A4BE0.water_height - D_001A4BE0.x338;
        D_001A4BE0.x2848 = water_depth;
        if (water_depth < 0.85f && 0.25f < water_depth) D_001A4BE0.x25EA = 1;
        D_001A4BE0.x1476 = 1;
    }
    if (material == 3) D_001A4BE0.x1478 = 1;
    if (material == 0xB) D_001A4BE0.x147D = 1;
    if (material == 7) D_001A4BE0.x1474 = 1;
    if (material == 0xD) D_001A4BE0.x147E = 1;
    if (material == 1) D_001A4BE0.x1477 = material;
    if (material == 8 || material == 0x12) D_001A4BE0.x147C = 1;
    if (material == 0xC) D_001A4BE0.x147C = 1;
    if (D_001A4BE0.x1477 != 0 && grounded != 0 && (D_001A4BE0.state != 0x38 || D_001A4BE0.x46E != 0)) {
        func_L01_004E7C88();
        if (D_001A4BE0.x2850 != 0) { func_L02_004D36C0(0x38, 1); return; }
        if (D_001A4BE0.x25C0->x24->x1A8 != 0) { func_L02_004D36C0(0x7E, 1); return; }
        func_L02_004D36C0(0x39, 1); return;
    }
    if (D_001A4BE0.body == 1) {
        if (D_001A4BE0.x147E != 0 && D_001A4BE0.state != 0x50) {
            f32 hero_z = D_001A4BE0.x88; f32 surface_z = D_001A4BE0.water_height;
            f32 gap = __builtin_fabsf(surface_z - (hero_z + 0.15f));
            if (gap < 0.5f && 0.0f < surface_z - hero_z && (D_001A4BE0.x118 < 0.0f || D_001A4BE0.state == 0x80)) {
                func_L02_004D36C0(0x50, 1); return;
            }
        }
    } else if (D_001A4BE0.x147E != 0 && D_001A4BE0.state != 0x81) {
        f32 hero_z = D_001A4BE0.x88; f32 surface_z = D_001A4BE0.water_height;
        f32 gap = __builtin_fabsf(surface_z - (hero_z + 0.25f));
        if (gap < 1.0f && 0.0f < surface_z - hero_z && (D_001A4BE0.x118 < 0.0f || D_001A4BE0.state == 0x80)) {
            func_L01_004E7C88();
            func_L02_004D36C0(0x81, 1); return;
        }
    }
    if (D_001A4BE0.x1478 != 0 && D_001A4BE0.state != 0x6A) {
        s32 state = D_001A4BE0.state;
        if (state != 0x7D) {
            f32 hero_z = D_001A4BE0.x88; f32 surface_z = D_001A4BE0.x354;
            f32 gap = __builtin_fabsf(surface_z - (hero_z + 0.25f));
            if (gap < 1.0f) {
                if (!(0.0f < surface_z - hero_z)) goto l10;
                if (!(state == 0x6B && D_001A4BE0.x46E == 0) && (D_001A4BE0.x118 < 0.0f || state == 0x80)) {
                    func_L01_004E7C88();
                    if (D_001A4BE0.x2850 == 0) { func_L02_004D36C0(0x7D, 1); return; }
                    func_L02_004D36C0(0x6A, 1); return;
                }
            }
        }
    }
l10:
    if (D_001A4BE0.x147D != 0 && D_001A4BE0.state != 0x7D && D_001A4BE0.state != 0x79) {
        f32 hero_z = D_001A4BE0.x88; f32 surface_z = D_001A4BE0.x354;
        f32 gap = __builtin_fabsf(surface_z - (hero_z + 0.25f));
        if (gap < 1.0f && 0.0f < surface_z - hero_z && (D_001A4BE0.x118 < 0.0f || D_001A4BE0.state == 0x80)) {
            func_L01_004E7C88();
            func_L02_004D36C0(0x7D, 1);
        }
    }
}
/* localdecomp:end func_L02_004BDA00 */

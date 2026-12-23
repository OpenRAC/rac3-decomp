#include "common.h"
#include "names/us/levels/level_02.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L02_004BDA00 (src/levels/02_florana/L02_004BDA00.c): 75 -> 90 */
/* localdecomp:start func_L02_004B97B8 */
typedef struct HeroMobyClassView { char p0[0x1A8]; s32 x1A8; } HeroMobyClassView;
typedef struct HeroMobyView { char p0[0x24]; HeroMobyClassView *x24; } HeroMobyView;
typedef struct HeroFloorMaterialView {
    char p0[0x88]; f32 x88;
    char p1[0x118 - 0x8C]; f32 x118;
    char p2[0x1DC - 0x11C]; s16 x1DC; s16 x1DE;
    char p3[0x338 - 0x1E0]; f32 x338; f32 x33C;
    char p4[0x350 - 0x340]; f32 x350; f32 x354;
    char p5[0x360 - 0x358]; s32 x360;
    char p6[4]; s16 x368;
    char p7[2]; s16 x36C;
    char p8[0x46E - 0x36E]; u8 x46E;
    char p9[0x1470 - 0x46F]; s16 x1470;
    char p10[0x1474 - 0x1472]; u8 x1474; u8 x1475; u8 x1476; u8 x1477; u8 x1478; u8 x1479;
    u8 x147A; u8 x147B; u8 x147C; u8 x147D; u8 x147E; u8 x147F;
    char p11[0x25C0 - 0x1480]; HeroMobyView *x25C0; s32 x25C4;
    char p12[4]; s32 x25CC;
    char p13[0x25E4 - 0x25D0]; u8 x25E4;
    char p14[0x25EA - 0x25E5]; u8 x25EA;
    char p15[3]; u8 x25EE;
    char p16[0x2848 - 0x25EF]; f32 x2848;
    char p17[4]; s32 x2850;
} HeroFloorMaterialView;

extern HeroFloorMaterialView hero_us;
extern u8 gravity_boots_owned_us[];
__asm__(".extern D_00142CAD, 16");
extern s32 hero_max_health_us[];
__asm__(".extern D_00142668, 16");
extern void func_0038CBA0();
extern void hero_damage_us();
extern void hero_guise_end();
extern void hero_change_state_florana_us();

/* Handles a pending hit on the hero: saves and clears the hero block at 0x1470, then by the hit id
 * sets flags, may call hero_damage with a stored value divided by 8 and sets a damage timer of
 * 0x5A. */
void hero_floor_material_florana_us(void) {
    s16 id;
    u8 sv;
    s32 t;
    id = hero_us.x1470;
    sv = hero_us.x147F;
    func_0038CBA0(&hero_us.x1470, 0x10);
    hero_us.x147F = sv;
    hero_us.x1470 = id;
    hero_us.x25EA = 0;
    hero_us.x368 = 0;
    if (hero_us.x25EE != 0) return;
    t = 0;
    if (hero_us.x360 != 0 || (hero_us.x25C4 == 0x80 && hero_us.x33C < 0.4f)) t = 1;
    if (id == -1) return;
    if (id == 2 || id == 0x11 || id == 0x12) {
        if (hero_us.x1DE == 0 && (hero_us.x36C == 0 || hero_us.x33C < 2.5f)) {
            hero_us.x1479 = 1;
            if (hero_us.x25E4 == 0 && gravity_boots_owned_us[0] != 0) hero_us.x368 = 1;
        }
    }
    if (id == 0x11) {
        if (hero_us.x1DC == 0 && hero_us.x36C == 0 && hero_us.x25CC != 7) {
            hero_damage_us(hero_max_health_us[0] / 8);
            hero_us.x1DC = 0x5A;
            hero_change_state_florana_us(0xB1, 1);
        }
    }
    if (id == 0xE) {
        hero_us.x1476 = 1;
        hero_us.x2848 = 0.2f;
        hero_us.x350 = hero_us.x338 + 0.2f;
    }
    if (id == 0) {
        f32 d = hero_us.x350 - hero_us.x338;
        hero_us.x2848 = d;
        if (d < 0.85f && 0.25f < d) hero_us.x25EA = 1;
        hero_us.x1476 = 1;
    }
    if (id == 3) hero_us.x1478 = 1;
    if (id == 0xB) hero_us.x147D = 1;
    if (id == 7) hero_us.x1474 = 1;
    if (id == 0xD) hero_us.x147E = 1;
    if (id == 1) hero_us.x1477 = id;
    if (id == 8 || id == 0x12) hero_us.x147C = 1;
    if (id == 0xC) hero_us.x147C = 1;
    if (hero_us.x1477 != 0 && t != 0 && (hero_us.x25C4 != 0x38 || hero_us.x46E != 0)) {
        hero_guise_end();
        if (hero_us.x2850 != 0) { hero_change_state_florana_us(0x38, 1); return; }
        if (hero_us.x25C0->x24->x1A8 != 0) { hero_change_state_florana_us(0x7E, 1); return; }
        hero_change_state_florana_us(0x39, 1); return;
    }
    if (hero_us.x25E4 == 1) {
        if (hero_us.x147E != 0 && hero_us.x25C4 != 0x50) {
            f32 a = hero_us.x88; f32 b = hero_us.x350;
            f32 e = __builtin_fabsf(b - (a + 0.15f));
            if (e < 0.5f && 0.0f < b - a && (hero_us.x118 < 0.0f || hero_us.x25C4 == 0x80)) {
                hero_change_state_florana_us(0x50, 1); return;
            }
        }
    } else if (hero_us.x147E != 0 && hero_us.x25C4 != 0x81) {
        f32 a = hero_us.x88; f32 b = hero_us.x350;
        f32 e = __builtin_fabsf(b - (a + 0.25f));
        if (e < 1.0f && 0.0f < b - a && (hero_us.x118 < 0.0f || hero_us.x25C4 == 0x80)) {
            hero_guise_end();
            hero_change_state_florana_us(0x81, 1); return;
        }
    }
    if (hero_us.x1478 != 0 && hero_us.x25C4 != 0x6A) {
        s32 c = hero_us.x25C4;
        if (c != 0x7D) {
            f32 a = hero_us.x88; f32 b = hero_us.x354;
            f32 e = __builtin_fabsf(b - (a + 0.25f));
            if (e < 1.0f) {
                if (!(0.0f < b - a)) goto l10;
                if (!(c == 0x6B && hero_us.x46E == 0) && (hero_us.x118 < 0.0f || c == 0x80)) {
                    hero_guise_end();
                    if (hero_us.x2850 == 0) { hero_change_state_florana_us(0x7D, 1); return; }
                    hero_change_state_florana_us(0x6A, 1); return;
                }
            }
        }
    }
l10:
    if (hero_us.x147D != 0 && hero_us.x25C4 != 0x7D && hero_us.x25C4 != 0x79) {
        f32 a = hero_us.x88; f32 b = hero_us.x354;
        f32 e = __builtin_fabsf(b - (a + 0.25f));
        if (e < 1.0f && 0.0f < b - a && (hero_us.x118 < 0.0f || hero_us.x25C4 == 0x80)) {
            hero_guise_end();
            hero_change_state_florana_us(0x7D, 1);
        }
    }
}
/* localdecomp:end func_L02_004B97B8 */

#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_09.h"
#include "names/levels/shared.h"

typedef struct HeroMobyClassView { char p0[0x1A8]; s32 x1A8; } HeroMobyClassView;
typedef struct HeroMobyView { char p0[0x24]; HeroMobyClassView *x24; } HeroMobyView;
typedef struct HeroFloorMaterialView {
    char p0[0x88]; f32 x88;
    char p1[0x118 - 0x8C]; f32 x118;
    char p2[0x1DC - 0x11C]; s16 hurt_repeat_timer; s16 x1DE;
    char p3[0x338 - 0x1E0]; f32 x338; f32 x33C;
    char p4[0x350 - 0x340]; f32 x350; f32 x354;
    char p5[0x360 - 0x358]; s32 x360;
    char p6[4]; s16 x368;
    char p7[2]; s16 x36C;
    char p8[0x46E - 0x36E]; u8 x46E;
    char p9[0x1470 - 0x46F]; s16 floor_material;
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

/* localdecomp:start func_L09_005012D8 */
/* rac3 src/levels/02_florana/L02_004BDA00.c: `hero_floor_material_tyhrranosis`, matched on master */


extern HeroFloorMaterialView hero;
extern u8 gravity_boots_owned[];
__asm__(".extern D_00142CAD, 16");
extern s32 hero_max_health[];
__asm__(".extern D_00142668, 16");
extern void zero_qwords();
extern void hero_damage();
extern void hero_guise_end();
extern void hero_change_state_tyhrranosis();

/* Reacts to the collision material under the hero: clears and then sets the per-material flags,
   hurts him on material 0x11 for an eighth of maximum health, and changes hero state on other
   materials (probably bouncy surfaces and water). */
void hero_floor_material_tyhrranosis(void) {
    s16 material;
    u8 saved_flag;
    material = hero.floor_material;
    saved_flag = hero.x147F;
    zero_qwords(&hero.floor_material, 0x10);
    hero.x147F = saved_flag;
    hero.floor_material = material;
    hero.x25EA = 0;
    hero.x368 = 0;
    if (hero.x25EE != 0) return;
    if (hero.x360 != 0) {
        if (material == -1) return;
    } else {
        if (material == -1) return;
    }
    if (material == 2 || material == 0x11 || material == 0x12) {
        if (hero.x1DE == 0 && (hero.x36C == 0 || hero.x33C < 2.5f)) {
            hero.x1479 = 1;
            if (hero.x25E4 == 0 && gravity_boots_owned[0] != 0) hero.x368 = 1;
        }
    }
    if (material == 0x11) {
        if (hero.hurt_repeat_timer == 0 && hero.x36C == 0 && hero.x25CC != 7) {
            hero_damage(hero_max_health[0] / 8);
            hero.hurt_repeat_timer = 0x4B;
            hero_change_state_tyhrranosis(0xB1, 1);
        }
    }
    if (material == 0xE) {
        hero.x1476 = 1;
        hero.x2848 = 0.2f;
        hero.x350 = hero.x338 + 0.2f;
    }
    if (material == 0) {
        f32 d = hero.x350 - hero.x338;
        hero.x2848 = d;
        if (d < 0.85f && 0.25f < d) hero.x25EA = 1;
        hero.x1476 = 1;
    }
    if (material == 3) hero.x1478 = 1;
    if (material == 0xB) hero.x147D = 1;
    if (material == 7) hero.x1474 = 1;
    if (material == 0xD) hero.x147E = 1;
    if (material == 8 || material == 0x12) hero.x147C = 1;
    if (material == 0xC) hero.x147C = 1;
    if (hero.x25E4 == 1) {
        if (hero.x147E != 0 && hero.x25C4 != 0x50) {
            f32 a = hero.x88; f32 b = hero.x350;
            f32 e = __builtin_fabsf(b - (a + 0.15f));
            if (e < 0.5f && 0.0f < b - a && (hero.x118 < 0.0f || hero.x25C4 == 0x80)) {
                hero_change_state_tyhrranosis(0x50, 1); return;
            }
        }
    } else if (hero.x147E != 0 && hero.x25C4 != 0x81) {
        f32 a = hero.x88; f32 b = hero.x350;
        f32 e = __builtin_fabsf(b - (a + 0.25f));
        if (e < 1.0f && 0.0f < b - a && (hero.x118 < 0.0f || hero.x25C4 == 0x80)) {
            hero_guise_end();
            hero_change_state_tyhrranosis(0x81, 1); return;
        }
    }
    if (hero.x1478 != 0 && hero.x25C4 != 0x6A) {
        s32 c = hero.x25C4;
        if (c != 0x7D) {
            f32 a = hero.x88; f32 b = hero.x354;
            f32 e = __builtin_fabsf(b - (a + 0.25f));
            if (e < 1.0f) {
                if (!(0.0f < b - a)) goto l10;
                if (!(c == 0x6B && hero.x46E == 0) && (hero.x118 < 0.0f || c == 0x80)) {
                    hero_guise_end();
                    if (hero.x2850 == 0) { hero_change_state_tyhrranosis(0x7D, 1); return; }
                    hero_change_state_tyhrranosis(0x6A, 1); return;
                }
            }
        }
    }
l10:
    if (hero.x147D != 0 && hero.x25C4 != 0x7D && hero.x25C4 != 0x79) {
        f32 a = hero.x88; f32 b = hero.x354;
        f32 e = __builtin_fabsf(b - (a + 0.25f));
        if (e < 1.0f && 0.0f < b - a && (hero.x118 < 0.0f || hero.x25C4 == 0x80)) {
            hero_guise_end();
            hero_change_state_tyhrranosis(0x7D, 1);
        }
    }
}
/* localdecomp:end func_L09_005012D8 */

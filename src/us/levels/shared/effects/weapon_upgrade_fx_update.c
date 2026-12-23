#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_003912E0 (src/levels/shared/L01_0038EB80.c). */
#include "common.h"
#include "vu0.h"

typedef int s128 __attribute__((mode(TI)));

/* localdecomp:start func_L01_0038FEF0 */
typedef struct {
    u8 pad0[0x1200]; u8 *moby;
    u8 pad1204[0x1228 - 0x1204]; s32 index;
    u8 pad122C[0x28C9 - 0x122C]; u8 active;
} WeaponUpgradeHero;
typedef struct { u8 pad0[0x1A0]; u8 *table; } ParticleTypeTextures;
extern u8 hero_us[];
extern s32 weapon_upgrade_fx_moby_us;
__asm__(".extern D_L01_001DE028, 4");
extern u8 item_weapon_rows_us[];
typedef struct { u8 pad0; u8 kind; u8 pad2[0xEE]; } WeaponUpgradeRowKind;
extern u8 weapon_table_l01_us[];
extern u8 *particle_type_textures_us[];
extern u8 zero_vector_us_l01[] __attribute__((section(".sdata")));
void weapon_upgrade_fx_update_us(u8 *moby) {
    extern s32 func_00388398(void *);
    extern void func_003BD360(u8 *);
    extern f32 func_00388960(f32);
    extern void func_003BDA38(u8 *, s32, void *);
    extern void weapon_upgrade_fx_strand_spawn_us(u8 *);
    extern void weapon_upgrade_fx_sparks_spawn_us(u8 *);
    extern s32 func_0037E208(s32, s32);
    extern u8 *particle_spawn_sprite(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
    extern void light_remove(s32);
    extern void weapon_upgrade_fx_strands_update(u8 *);
    extern void weapon_upgrade_fx_glows_update(u8 *);
    extern void weapon_upgrade_fx_draw_us(u8 *);
    extern void draw_callback_add(void (*)(u8 *), u8 *);
    f32 position[4] __attribute__((aligned(16)));
    f32 point[4] __attribute__((aligned(16)));
    WeaponUpgradeHero *hero = (WeaponUpgradeHero *)hero_us;
    u8 *vars = *(u8 **)(moby + 0x68);
    *(u8 **)(vars + 0x18) = hero->moby;
    hero->active = 1;
    if (!*(u8 **)(vars + 0x18)) { hero->active = 0; return; }
    func_003BDA38(*(u8 **)(vars + 0x18), 0, moby + 0x10);
    switch (moby[0x20]) {
    case 0:
        moby[0x20] = 3;
        *(s32 *)(vars + 4) = 120;
        *(s32 *)(vars + 0x14) = 0;
        break;
    case 3: {
        s32 colour, i;
        s32 kind;
        u8 *particle;
        if ((*(s32 *)(vars + 4) & 7) == 0) weapon_upgrade_fx_strand_spawn_us(moby);
        func_00388398(vars + 4);
        weapon_upgrade_fx_sparks_spawn_us(moby);
        *(s128 *)position = *(s128 *)(hero->moby + 0x10);
        func_003BDA38(hero->moby, 0, point);
        kind = ((WeaponUpgradeRowKind *)(item_weapon_rows_us[hero->index] * 0xF0 + (s32)weapon_table_l01_us))->kind;
        if (kind == 1) colour = 0x0080FF20;
        else if (kind == 2) colour = 0x00FF1010;
        else if (kind == 3) colour = 0x00FF8020;
        else colour = 0x00601010;
        i = 1;
        do {
            s32 life = func_0037E208(10, 20);
            particle = particle_spawn_sprite(point, zero_vector_us_l01, life, colour, func_0037E208(-1, -3), 0x30, 0, 31500.001953125f, 157500.0f, -0.000277777785f, 0);
            if (particle) {
                s32 index = func_0037E208(0, 3);
                particle[2] = ((ParticleTypeTextures *)particle_type_textures_us)->table[index];
            }
            i--;
        } while (i >= 0);
        if (*(s32 *)(vars + 4) < 41) moby[0x20] = 4;
        break;
    }
    case 4:
        if (func_00388398(vars + 4) && *(s32 *)vars == 0) {
            if (*(u8 **)(vars + 8)) func_003BD360(*(u8 **)(vars + 8));
            if (*(u8 **)(vars + 12)) func_003BD360(*(u8 **)(vars + 12));
            if (*(s32 *)(vars + 16) != -1) light_remove(*(s32 *)(vars + 16));
            hero->active = 0;
            weapon_upgrade_fx_moby_us = 0;
            func_003BD360(moby);
            return;
        }
        break;
    }
    func_00388960((1.0f - (f32)*(s32 *)(vars + 4) / 120.0f) * 6.2831854820251465f - 3.1415927410125732f);
    weapon_upgrade_fx_strands_update(moby);
    weapon_upgrade_fx_glows_update(moby);
    draw_callback_add(weapon_upgrade_fx_draw_us, moby);
}
/* localdecomp:end func_L01_0038FEF0 */

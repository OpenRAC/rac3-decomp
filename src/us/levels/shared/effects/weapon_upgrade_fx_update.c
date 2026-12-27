#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_effects.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "common.h"
#include "vu0.h"
#include "structs/effects_types.h"
#include "structs/particle.h"


/* localdecomp:start func_L01_0038FEF0 */
extern struct Hero hero_us;
extern s32 weapon_upgrade_fx_moby_us;
__asm__(".extern D_L01_001DE028, 4");
extern u8 item_weapon_rows_us[];
typedef struct {
    /* 0x00 */ u8 pad0;
    /* 0x01 */ u8 kind;
    /* 0x02 */ u8 pad2[0xEE];
} WeaponUpgradeRowKind;
extern u8 weapon_table_l01_us[];
extern u8 *particle_type_textures_us[];
extern u8 zero_vector_us_l01[] __attribute__((section(".sdata")));
/* Update of the effect attached to the hero's held weapon (class 0x188D): for 120 frames it
   spawns swirling strands, glows and particles colored by the weapon row's type, then deletes
   itself once its glows have faded. */
void weapon_upgrade_fx_update_us(struct Moby *moby) {
    extern s32 timer_tick_us(void *);
    extern void moby_remove_us(void *);
    extern f32 fast_cos_us(f32);
    extern void moby_point_position_us(u8 *, s32, void *);
    extern void weapon_upgrade_fx_strand_spawn_us(struct Moby *);
    extern void weapon_upgrade_fx_sparks_spawn_us(struct Moby *);
    extern s32 rand_int_us(s32, s32);
    extern struct Particle *particle_spawn_sprite_us(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
    extern void light_remove(s32);
    extern void weapon_upgrade_fx_strands_update(struct Moby *);
    extern void weapon_upgrade_fx_glows_update(struct Moby *);
    extern void weapon_upgrade_fx_draw_us(u8 *);
    extern void draw_callback_add(void (*)(u8 *), struct Moby *);
    f32 position[4] __attribute__((aligned(16)));
    f32 point[4] __attribute__((aligned(16)));
    struct Hero *hero = (struct Hero *)(&hero_us);
    struct WeaponUpgradeFxVars *vars = moby->pvar;
    vars->moby3 = *(u8 **)&hero->item_slots[0].moby;
    hero->unk_28C9 = 1;
    if (!vars->moby3) { hero->unk_28C9 = 0; return; }
    moby_point_position_us(vars->moby3, 0, &moby->position);
    switch (moby->state) {
    case 0:
        moby->state = 3;
        vars->timer = 120;
        vars->unk_14 = 0;
        break;
    case 3: {
        s32 colour, i;
        s32 kind;
        struct Particle *particle;
        if ((vars->timer & 7) == 0) weapon_upgrade_fx_strand_spawn_us(moby);
        timer_tick_us(&vars->timer);
        weapon_upgrade_fx_sparks_spawn_us(moby);
        *(vu0_q *)position = *(vu0_q *)&((struct Moby *)*(u8 **)&hero->item_slots[0].moby)->position;
        moby_point_position_us(*(u8 **)&hero->item_slots[0].moby, 0, point);
        kind = ((WeaponUpgradeRowKind *)(item_weapon_rows_us[hero->item_slots[0].item] * 0xF0 + weapon_table_l01_us))->kind;
        if (kind == 1) colour = 0x0080FF20;
        else if (kind == 2) colour = 0x00FF1010;
        else if (kind == 3) colour = 0x00FF8020;
        else colour = 0x00601010;
        i = 1;
        do {
            s32 life = rand_int_us(10, 20);
            /* BUG: the limits are the wrong way round, so this is always -1. */
            particle = particle_spawn_sprite_us(point, zero_vector_us_l01, life, colour, rand_int_us(-1, -3), 0x30, 0, 31500.001953125f, 157500.0f, -0.000277777785f, 0);
            if (particle) {
                s32 index = rand_int_us(0, 3);
                particle->texture = ((WeaponUpgradeFxUpdateParticleTypeTextures *)particle_type_textures_us)->table[index];
            }
            i--;
        } while (i >= 0);
        if (vars->timer < 41) moby->state = 4;
        break;
    }
    case 4:
        if (timer_tick_us(&vars->timer) && vars->timer2 == 0) {
            if (vars->moby) moby_remove_us(vars->moby);
            if (vars->moby2) moby_remove_us(vars->moby2);
            if (vars->slot != -1) light_remove(vars->slot);
            hero->unk_28C9 = 0;
            weapon_upgrade_fx_moby_us = 0;
            moby_remove_us(moby);
            return;
        }
        break;
    }
    fast_cos_us((1.0f - (f32)vars->timer / 120.0f) * 6.2831854820251465f - 3.1415927410125732f);
    weapon_upgrade_fx_strands_update(moby);
    weapon_upgrade_fx_glows_update(moby);
    draw_callback_add(weapon_upgrade_fx_draw_us, moby);
}
/* localdecomp:end func_L01_0038FEF0 */

#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_effects.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/weapon.h"
#include "structs/effects_types.h"

extern struct WeaponRow D_L01_002C5640_00344D68[];

/*
 * NTSC-U version of `flux_shot_spawn` in src/levels/shared/weapons/small_missile_draw.c: shot
 * speed and lifetime use 60 Hz.
 */
/* localdecomp:start func_L01_003463A0 */
__asm__(".extern D_L01_001DD350_003463A0, 4");
__asm__(".extern D_L01_001DD354_003463A0, 4");
__asm__(".extern D_L01_001DD358_003463A0, 4");
__asm__(".extern D_L01_001DD360_003463A0, 4");
__asm__(".extern D_L01_001DD3E8, 4");
__asm__(".extern D_L01_001DD3EC, 4");
__asm__(".extern D_L01_001DD3F0, 4");
__asm__(".extern D_L01_001DD3F4, 4");
__asm__(".extern D_L01_001DD348_003463A0, 4");
__asm__(".extern D_L01_001DD34C_003463A0, 4");
__asm__(".extern D_L01_001DD36C, 4");
__asm__(".extern D_L01_001DD370, 4");
__asm__(".extern D_L01_001DD374_003463A0, 4");
__asm__(".extern D_L01_001DD378_003463A0, 4");
__asm__(".extern D_L01_001DD3A0, 4");
__asm__(".extern D_L01_001DD3A4, 4");
__asm__(".extern D_L01_001DD3A8, 4");
__asm__(".extern D_L01_001DD3B8_003463A0, 4");
__asm__(".extern D_L01_001DD3BC_003463A0, 4");
__asm__(".extern D_L01_001DD3C8, 4");
__asm__(".extern D_L01_001DD3CC, 4");
__asm__(".extern D_L01_001DD3FC, 4");
__asm__(".extern D_L01_001DD400_003463A0, 4");
extern f32 D_L01_001DD350_003463A0;
extern f32 D_L01_001DD354_003463A0;
extern f32 D_L01_001DD358_003463A0;
extern f32 D_L01_001DD360_003463A0;
extern f32 flux_sprite_start_size_min_us;
extern f32 flux_sprite_start_size_max_us;
extern f32 flux_sprite_end_size_min_us;
extern f32 flux_sprite_end_size_max_us;
extern s32 D_L01_001DD348_003463A0;
extern s32 D_L01_001DD34C_003463A0;
extern s32 flux_ribbon_core_start_color_us;
extern s32 flux_ribbon_glow_start_color_us;
extern s32 D_L01_001DD374_003463A0;
extern s32 D_L01_001DD378_003463A0;
extern s32 flux_tube_ring_rgb_us;
extern s32 flux_tube_ring_first_color_us;
extern s32 flux_sprite_start_size_min;
extern s32 D_L01_001DD3B8_003463A0;
extern s32 D_L01_001DD3BC_003463A0;
extern s32 flux_tube_outer_first_color_us;
extern s32 flux_tube_outer_rgb_us;
extern s32 flux_sprite_color_high_us;
extern s32 D_L01_001DD400_003463A0;
extern u8 item_weapon_rows_us[];
extern s32 flux_sprite_texture_us;
extern u8 D_L01_001E2A40_003463A0[];

/* Spawns a shot of the current weapon level (tier tables set per level) at a0 heading a1. */
struct Moby *flux_shot_spawn_us(u8 *a0, u8 *a1, s32 a2, s32 a3) {
    extern s32 entity_slot_is_held(s32, s32);
    extern char *entity_slot_data(s32, s32);
    extern struct Moby *moby_spawn_us(s32, s32);
    extern void carry_position_by_delta(void *, void *, void *);
    extern void gravity_direction_us(void *, void *, s32);
    extern void vec_scale_us(void *, void *, f32);
    extern void flux_shot_orient(struct Moby *, void *);
    extern void flux_trail_tube_add_us(struct Moby *);
    extern f32 vec_length_us(void *);
    extern void vec_set_length_us(void *, void *, f32);
    extern s32 flux_shot_hit(struct Moby *, void *);
    SpawnExplosionEffectsView tmp, tmp2;
    SpawnExplosionEffectsView *pos;
    struct Moby *o;
    struct FluxShotVars *v;
    struct WeaponRow *row;
    s32 c, life, n;
    f32 f;

    if (a2 == -1) return 0;
    if (entity_slot_is_held(0xC04, a2) == 0) return 0;
    o = moby_spawn_us(0xCF7, 0x80);
    if (o != 0) {
        v = o->pvar;
        c = D_L01_002C5640_00344D68[item_weapon_rows_us[0x6F]].level;
        if (c == 0) {
            D_L01_001DD350_003463A0 = 0.10000000149011612f;
            D_L01_001DD354_003463A0 = 1.0f;
            D_L01_001DD358_003463A0 = 1.0f;
            D_L01_001DD360_003463A0 = 0.30000001192092896f;
            flux_ribbon_core_start_color_us = 0x408000;
            flux_ribbon_glow_start_color_us = 0x10FF10;
            D_L01_001DD374_003463A0 = 0xFF00FF00;
            D_L01_001DD378_003463A0 = 0x80408000;
            flux_tube_ring_rgb_us = 0x404010;
            flux_tube_ring_first_color_us = 0x7FFF00;
            flux_sprite_start_size_min = 0x40;
            D_L01_001DD3B8_003463A0 = 0x7FFF00;
            D_L01_001DD3BC_003463A0 = 0xFF7F00;
            flux_tube_outer_first_color_us = 0x20FFFF;
            flux_tube_outer_rgb_us = 0xFF00;
        } else if (c == 1) {
            D_L01_001DD350_003463A0 = 0.15000000596046448f;
            D_L01_001DD354_003463A0 = 3.0f;
            D_L01_001DD358_003463A0 = 3.0f;
            D_L01_001DD360_003463A0 = 0.44999998807907104f;
            flux_ribbon_core_start_color_us = 0x804000;
            flux_ribbon_glow_start_color_us = 0xFF1010;
            D_L01_001DD374_003463A0 = -0x100;
            D_L01_001DD378_003463A0 = 0x80404000;
            flux_tube_ring_rgb_us = 0x804020;
            flux_tube_ring_first_color_us = 0x804020;
            flux_sprite_start_size_min = 0x40;
            D_L01_001DD3B8_003463A0 = 0x804020;
            D_L01_001DD3BC_003463A0 = 0x804020;
            flux_tube_outer_first_color_us = 0x7F7F7F;
            flux_tube_outer_rgb_us = 0x804020;
        } else if (c == 2) {
            D_L01_001DD350_003463A0 = 0.20000000298023224f;
            D_L01_001DD354_003463A0 = 4.0f;
            D_L01_001DD358_003463A0 = 4.0f;
            D_L01_001DD360_003463A0 = 0.44999998807907104f;
            flux_ribbon_core_start_color_us = 0xFF8040;
            flux_ribbon_glow_start_color_us = 0xFF8040;
            D_L01_001DD374_003463A0 = -0x100;
            D_L01_001DD378_003463A0 = 0x80404000;
            flux_tube_ring_rgb_us = 0xFF2080;
            flux_tube_ring_first_color_us = 0xFF2080;
            flux_sprite_start_size_min = 0x40;
            D_L01_001DD3B8_003463A0 = 0xFF2040;
            D_L01_001DD3BC_003463A0 = 0xFF2040;
            flux_tube_outer_first_color_us = 0xFF2040;
            flux_tube_outer_rgb_us = 0xFF7F00;
            flux_sprite_color_high_us = 0xFF8040;
            D_L01_001DD400_003463A0 = 0xFF4020;
            flux_sprite_texture_us = 0x36;
            flux_sprite_start_size_min_us = 0.30000001192092896f;
            flux_sprite_start_size_max_us = 0.5f;
            flux_sprite_end_size_min_us = 0.75f;
            flux_sprite_end_size_max_us = 1.25f;
        } else if (c == 3) {
            D_L01_001DD350_003463A0 = 0.20000000298023224f;
            D_L01_001DD354_003463A0 = 5.0f;
            D_L01_001DD358_003463A0 = 5.0f;
            D_L01_001DD360_003463A0 = 0.44999998807907104f;
            flux_ribbon_core_start_color_us = 0x4080;
            flux_ribbon_glow_start_color_us = 0x1010FF;
            D_L01_001DD374_003463A0 = 0xFF00FFFF;
            D_L01_001DD378_003463A0 = 0x80004040;
            flux_tube_ring_rgb_us = 0x104040;
            flux_tube_ring_first_color_us = 0xFF;
            flux_sprite_start_size_min = 0x40;
            D_L01_001DD3B8_003463A0 = 0x4040;
            D_L01_001DD3BC_003463A0 = 0xFF;
            flux_tube_outer_first_color_us = 0xFFFF;
            flux_tube_outer_rgb_us = 0xFF;
            flux_sprite_color_high_us = 0x307F7F;
            D_L01_001DD400_003463A0 = 0x30307F;
            flux_sprite_texture_us = 0x36;
            flux_sprite_start_size_min_us = 0.30000001192092896f;
            flux_sprite_start_size_max_us = 0.5f;
            flux_sprite_end_size_min_us = 0.75f;
            flux_sprite_end_size_max_us = 1.25f;
        } else if (c >= 4) {
            D_L01_001DD350_003463A0 = 0.20000000298023224f;
            D_L01_001DD354_003463A0 = 5.0f;
            D_L01_001DD358_003463A0 = 5.0f;
            D_L01_001DD360_003463A0 = 0.44999998807907104f;
            flux_ribbon_core_start_color_us = 0x4080;
            flux_ribbon_glow_start_color_us = 0x1010FF;
            D_L01_001DD374_003463A0 = 0xFF00FFFF;
            D_L01_001DD378_003463A0 = 0x80004040;
            flux_tube_ring_rgb_us = 0x104040;
            flux_tube_ring_first_color_us = 0xFF;
            flux_sprite_start_size_min = 0x40;
            D_L01_001DD3B8_003463A0 = 0x4040;
            D_L01_001DD3BC_003463A0 = 0xFF;
            flux_tube_outer_first_color_us = 0xFFFF;
            flux_tube_outer_rgb_us = 0xFF;
            flux_sprite_color_high_us = 0x307F7F;
            D_L01_001DD400_003463A0 = 0x30307F;
            flux_sprite_texture_us = 9;
            flux_sprite_start_size_min_us = 0.30000001192092896f;
            flux_sprite_start_size_max_us = 0.5f;
            flux_sprite_end_size_min_us = 0.75f;
            flux_sprite_end_size_max_us = 1.25f;
        }
        o->draw_dist = o->update_dist = 0xFF;
        o->in_view = 1;
        pos = (SpawnExplosionEffectsView *)&o->position;
        *pos = *(SpawnExplosionEffectsView *)a0;
        o->state = 0;
        carry_position_by_delta(v, a1, a0);
        row = &D_L01_002C5640_00344D68[item_weapon_rows_us[0x6F]];
        f = row->shot_speed * 0.0166666675f;
        v->slot = a2;
        n = (s32)(128.0f / f);
        life = n;
        v->life = life;
        v->unk_14 = 1.0f / (f32)life;
        {
            char *p = entity_slot_data(0xC04, a2);
            v->unk_22 = D_L01_001DD34C_003463A0;
            v->unk_1C = p;
        }
        v->unk_20 = 0;
        v->unk_28 = a3;
        v->unk_24 = 1.0f / (f32)v->unk_22;
        gravity_direction_us(pos, &tmp, 1);
        vec_scale_us(&tmp, &tmp, -1.0f);
        flux_shot_orient(o, &tmp);
        if ((u32)D_L01_001DD348_003463A0 >= 4) D_L01_001DD348_003463A0 = 0;
        {
            s32 next = (D_L01_001DD348_003463A0 + 1) % 3;
            v->unk_18 = D_L01_001DD348_003463A0;
            D_L01_001DD348_003463A0 = next;
        }
        flux_trail_tube_add_us(o);
        if (a3 == 1) {
            *(SpawnExplosionEffectsView *)&v->unk_40 = *(SpawnExplosionEffectsView *)D_L01_001E2A40_003463A0;
            vec_set_length_us(&v->unk_30, D_L01_001E2A40_003463A0 + 0x20, vec_length_us(a1));
        }
        if (a3 == 2) {
            *(SpawnExplosionEffectsView *)&tmp2 = *(SpawnExplosionEffectsView *)a0;
            vec_add_ab(pos, a0, a1);
            if (flux_shot_hit(o, &tmp2)) o->state = a3;
        }
    }
    return o;
}
/* localdecomp:end func_L01_003463A0 */

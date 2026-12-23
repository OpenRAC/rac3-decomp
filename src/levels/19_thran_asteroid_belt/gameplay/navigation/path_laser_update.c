#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_19.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_19.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L19_003CFC58 */
#include "vu0.h"
typedef struct {
    s32 count;
    u8 pad4[0xC];
    vu0_v4 pts[1];
} PathLaserPath;

typedef struct {
    s32 w0;
    u8 pad4[0x1C];
    s32 w20;
    f32 f24;
    f32 f28;
    u8 b2C;
    u8 b2D;
    u8 b2E;
    u8 b2F;
    u8 pad30[0x24];
    PathLaserPath *w54;
    f32 f58;
    s32 w5c;
    s32 w60;
    s32 w64;
    u8 pad68[8];
    vu0_v4 v70;
    vu0_v4 v80;
    vu0_v4 v90;
    vu0_v4 va0;
    s32 wb0;
    s32 wb4;
    s32 wb8;
    s32 wbc;
} PathLaser;

extern PathLaserPath *map_path_table[];
extern u8 sound_slots_base[];
extern u8 zero_vector[8];
extern s32 hero_max_health[];
extern u8 *coll_hit_moby[];
extern char jagged_curve_params_thran[] __attribute__((section(".sdata")));
extern void moby_remove(void *);
extern void refresh_moby_spatial_bounds_from_basis(void *);
extern void fx_curve_wobble_init(void *, void *);
extern void curve_handles_wobble(void *, void *);
extern s32 timer_tick_seconds(void *);
extern void moby_set_state(void *, s32, s32);
extern void sound_stop(s32);
extern s32 moby_play_sound(s32, s32, u8 *);
extern u8 *particle_spawn_sparkle(u8 *position, s32 life, f32 size, f32 start_size, s32 colour, s32 roll_kind,
                             s32 spin, void *velocity, f32 unk, s32 delay);
extern void draw_callback_add(void *, void *);
extern void path_laser_draw(void *arg0);
extern s32 damage_scale_for_armor(s32 a);
extern s32 coll_line_damage(void *, void *, void *, s32, s32, s32, s32, f32, f32);

/* Update of a laser beam that steps along the point path in pvars+0: it spans one pair of
   consecutive points while on, for pvars+0x24 seconds each, and after the last pair goes off for
   pvars+0x28 seconds. While on it damages what it crosses and plays a sound. */
void path_laser_update(u8 *moby) {
    PathLaser *pvars = *(PathLaser **)(moby + 0x68);
    u8 *sound_slot;
    s32 point_offset;

    switch (moby[0x20]) {
    case 0:
        if (pvars->w0 == -1) {
            moby_remove(moby);
            return;
        }
        moby[0x31] = 0;
        *(u16 *)(moby + 0x34) |= 1;
        pvars->w5c = 0;
        pvars->w54 = map_path_table[pvars->w0];
        pvars->v90 = pvars->v70 = pvars->w54->pts[0];
        pvars->va0 = pvars->v80 = pvars->w54->pts[1];
        pvars->wb0 = -1;
        pvars->wb4 = -1;
        pvars->wb8 = (pvars->b2F << 24) | (pvars->b2E << 16) | (pvars->b2D << 8) | pvars->b2C;
        pvars->wbc = (pvars->b2F << 24) | (pvars->b2E << 16) | (pvars->b2D << 8) | pvars->b2C;
        fx_curve_wobble_init(&pvars->v90, jagged_curve_params_thran);
        if (pvars->w20 == 0) {
            pvars->f58 = (pvars->f28 * 5.0f + 2.0f) / 6.0f;
            moby_set_state(moby, 2, -1);
        } else {
            pvars->f58 = (pvars->f24 * 5.0f + 2.0f) / 6.0f;
            moby_set_state(moby, 1, -1);
        }
        return;
    case 2:
        if (pvars->w60 != -1) {
            sound_slot = sound_slots_base + (pvars->w60 << 7);
            if (*(u8 **)(sound_slot + 0xDC) == moby && sound_slot[0xD0] != 0) {
                sound_stop(pvars->w60);
            }
        }
        pvars->w60 = -1;
        if (timer_tick_seconds(&pvars->f58) != 0) {
            pvars->f58 = (pvars->f24 * 5.0f + 2.0f) / 6.0f;
            moby_set_state(moby, 1, -1);
        }
        return;
    case 1:
        if (timer_tick_seconds(&pvars->f58) != 0) {
            pvars->w5c = pvars->w5c + 1;
            if (pvars->w5c >= pvars->w54->count - 1) {
                pvars->w5c = 0;
                pvars->f58 = (pvars->f28 * 5.0f + 2.0f) / 6.0f;
                moby_set_state(moby, 2, -1);
            } else {
                pvars->f58 = (pvars->f24 * 5.0f + 2.0f) / 6.0f;
            }
            /* Byte offset of the current point in the path block, then of the next one. */
            point_offset = (pvars->w5c << 4) + 0x10;
            pvars->v90 = pvars->v70 = *(vu0_v4 *)((u8 *)pvars->w54 + point_offset);
            point_offset += 0x10;
            pvars->va0 = pvars->v80 = *(vu0_v4 *)((u8 *)pvars->w54 + point_offset);
            *(vu0_v4 *)(moby + 0x10) = pvars->v80;
            refresh_moby_spatial_bounds_from_basis(moby);
            if (moby[0x20] == 2) {
                return;
            }
        }
        if (pvars->w60 == -1 || (sound_slot = sound_slots_base + (pvars->w60 << 7), *(u8 **)(sound_slot + 0xDC) != moby) || sound_slot[0xD0] == 0) {
            pvars->w60 = moby_play_sound(0, 4, moby);
        }
        particle_spawn_sparkle((u8 *)&pvars->v70, 1, 1.0f, 1.0f, (pvars->b2F << 24) | (pvars->b2E << 16) | (pvars->b2D << 8) | pvars->b2C,
                          0, 0, zero_vector, 0.0f, 0);
        particle_spawn_sparkle((u8 *)&pvars->v80, 1, 1.0f, 1.0f, (pvars->b2F << 24) | (pvars->b2E << 16) | (pvars->b2D << 8) | pvars->b2C,
                          0, 0, zero_vector, 0.0f, 0);
        curve_handles_wobble(&pvars->v90, jagged_curve_params_thran);
        draw_callback_add(path_laser_draw, moby);
        if (coll_line_damage(moby, &pvars->v70, &pvars->v80, 0x410001, 0, 1, 0,
                              (f32)damage_scale_for_armor(hero_max_health[0] / 5 + 1), 1.0f) != 0
            && coll_hit_moby[0] != 0 && pvars->w64 <= 0) {
            moby_play_sound(1, 0, moby);
            pvars->w64 = 0x11;
        }
        break;
    }
}
/* localdecomp:end func_L19_003CFC58 */

/* localdecomp:start func_L19_003D0108 */
/* m2c3 */
void jagged_curve_draw(s32, s32 *);              /* extern */
extern s32 D_001D64E0;

/* Draw callback of the path laser: draws its jagged beam. */
void path_laser_draw(void *moby) {
    jagged_curve_draw((*(s32 *)((u8 *)(moby) + 0x68)) + 0x90, &D_001D64E0);
}
/* localdecomp:end func_L19_003D0108 */

/* localdecomp:start func_L19_003D0130 */
extern s16 armor_worn[];

/* Divides an amount of damage by a factor picked by the armor worn (0.33, 0.5, 0.67 or 0.8;
   unchanged without armor), probably so that armor does not reduce it. */
s32 damage_scale_for_armor(s32 damage) {
    f32 armor_factor = 0.0f;

    switch (armor_worn[0]) {
    case 0:
        armor_factor = 0.0f;
        break;
    case 1:
        armor_factor = 0.33f;
        break;
    case 2:
        armor_factor = 0.5f;
        break;
    case 3:
        armor_factor = 0.67f;
        break;
    case 4:
        armor_factor = 0.8f;
        break;
    }
    if (armor_factor <= 0.0f) {
        return damage;
    }
    return (s32)((f32)damage / armor_factor);
}
/* localdecomp:end func_L19_003D0130 */

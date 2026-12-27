#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_19.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_19.h"
#include "names/levels/shared.h"
#include "pvars/thran_asteroid_belt.h"
#include "structs/moby.h"
#include "structs/thran_asteroid_belt_records.h"
#include "structs/sound.h"
#include "structs/globals_gameplay.h"

/* localdecomp:start func_L19_003CFC58 */
#include "vu0.h"


extern struct MapPathTable *map_path_table[];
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
extern s32 moby_play_sound(s32, s32, struct Moby *);
extern u8 *particle_spawn_sparkle(u8 *position, s32 life, f32 size, f32 start_size, s32 colour, s32 roll_kind,
                             s32 spin, void *velocity, f32 unk, s32 delay);
extern void draw_callback_add(void *, void *);
extern void path_laser_draw(struct Moby *arg0);
extern s32 damage_scale_for_armor(s32 a);
extern s32 coll_line_damage(void *, void *, void *, s32, s32, s32, s32, f32, f32);

/* Update of a laser beam that steps along the point path in pvars+0: it spans one pair of
   consecutive points while on, for pvars+0x24 seconds each, and after the last pair goes off for
   pvars+0x28 seconds. While on it damages what it crosses and plays a sound. */
void path_laser_update(struct Moby *moby) {
    struct PathLaserVars *pvars = moby->pvar;
    struct SoundSlot *sound_slot;
    s32 point_offset;

    switch (moby->state) {
    case 0:
        if (pvars->map_path_index == -1) {
            moby_remove(moby);
            return;
        }
        moby->in_view = 0;
        moby->mode_flags |= 1;
        pvars->unk_5C = 0;
        pvars->unk_54 = map_path_table[pvars->map_path_index];
        pvars->curve = pvars->from = ((struct MapPathTable *)pvars->unk_54)->pts[0];
        pvars->unk_A0 = pvars->position = ((struct MapPathTable *)pvars->unk_54)->x;
        pvars->unk_B0 = -1;
        pvars->unk_B4 = -1;
        pvars->unk_B8 = (pvars->unk_2F << 24) | (pvars->unk_2E << 16) | (pvars->unk_2D << 8) | pvars->unk_2C;
        pvars->unk_BC = (pvars->unk_2F << 24) | (pvars->unk_2E << 16) | (pvars->unk_2D << 8) | pvars->unk_2C;
        fx_curve_wobble_init(&pvars->curve, jagged_curve_params_thran);
        if (pvars->unk_20 == 0) {
            pvars->timer = (pvars->timer22 * 5.0f + 2.0f) / 6.0f;
            moby_set_state(moby, 2, -1);
        } else {
            pvars->timer = (pvars->timer2 * 5.0f + 2.0f) / 6.0f;
            moby_set_state(moby, 1, -1);
        }
        return;
    case 2:
        if (pvars->sound != -1) {
            sound_slot = sound_slots_base + (pvars->sound << 7);
            if (sound_slot->owner == moby && sound_slot->state != 0) {
                sound_stop(pvars->sound);
            }
        }
        pvars->sound = -1;
        if (timer_tick_seconds(&pvars->timer) != 0) {
            pvars->timer = (pvars->timer2 * 5.0f + 2.0f) / 6.0f;
            moby_set_state(moby, 1, -1);
        }
        return;
    case 1:
        if (timer_tick_seconds(&pvars->timer) != 0) {
            pvars->unk_5C = pvars->unk_5C + 1;
            if (pvars->unk_5C >= ((struct MapPathTable *)pvars->unk_54)->count - 1) {
                pvars->unk_5C = 0;
                pvars->timer = (pvars->timer22 * 5.0f + 2.0f) / 6.0f;
                moby_set_state(moby, 2, -1);
            } else {
                pvars->timer = (pvars->timer2 * 5.0f + 2.0f) / 6.0f;
            }
            /* Byte offset of the current point in the path block, then of the next one. */
            point_offset = (pvars->unk_5C << 4) + 0x10;
            pvars->curve = pvars->from = *(vu0_v4 *)((u8 *)pvars->unk_54 + point_offset);
            point_offset += 0x10;
            pvars->unk_A0 = pvars->position = *(vu0_v4 *)((u8 *)pvars->unk_54 + point_offset);
            moby->position = pvars->position;
            refresh_moby_spatial_bounds_from_basis(moby);
            if (moby->state == 2) {
                return;
            }
        }
        if (pvars->sound == -1 || (sound_slot = sound_slots_base + (pvars->sound << 7), sound_slot->owner != moby) || sound_slot->state == 0) {
            pvars->sound = moby_play_sound(0, 4, moby);
        }
        particle_spawn_sparkle(&pvars->from, 1, 1.0f, 1.0f, (pvars->unk_2F << 24) | (pvars->unk_2E << 16) | (pvars->unk_2D << 8) | pvars->unk_2C,
                          0, 0, zero_vector, 0.0f, 0);
        particle_spawn_sparkle(&pvars->position, 1, 1.0f, 1.0f, (pvars->unk_2F << 24) | (pvars->unk_2E << 16) | (pvars->unk_2D << 8) | pvars->unk_2C,
                          0, 0, zero_vector, 0.0f, 0);
        curve_handles_wobble(&pvars->curve, jagged_curve_params_thran);
        draw_callback_add(path_laser_draw, moby);
        if (coll_line_damage(moby, &pvars->from, &pvars->position, 0x410001, 0, 1, 0,
                              (f32)damage_scale_for_armor(hero_max_health[0] / 5 + 1), 1.0f) != 0
            && coll_hit_moby[0] != 0 && pvars->unk_64 <= 0) {
            moby_play_sound(1, 0, moby);
            pvars->unk_64 = 0x11;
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
void path_laser_draw(struct Moby *moby) {
    jagged_curve_draw(((s32)(moby)->pvar) + 0x90, &D_001D64E0);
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

#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_19.h"
#include "names/us/levels/shared.h"
#include "pvars/thran_asteroid_belt.h"
#include "structs/moby.h"
#include "structs/thran_asteroid_belt_records.h"
#include "structs/sound.h"
#include "structs/globals_gameplay.h"

/*
 * NTSC-U version of `path_laser_update`: the path timer takes f24 and f28 as they are, without
 * PAL's (x * 5 + 2) / 6, and the cooldown is 20 frames instead of 17.
 */

/* localdecomp:start func_L19_003CDA90 */
#include "vu0.h"


extern struct MapPathTable *map_path_table_thran_us[];
extern u8 sound_slots_base_us[];
extern u8 zero_vector_thran_us[8];
extern s32 hero_max_health_us[];
extern u8 *coll_hit_moby_thran_us[];
extern char jagged_curve_params_thran_us[] __attribute__((section(".sdata")));
extern void moby_remove_us(void *);
extern void refresh_moby_spatial_bounds_from_basis_us(void *);
extern void fx_curve_wobble_init_us(void *, void *);
extern void curve_handles_wobble(void *, void *);
extern s32 timer_tick_seconds(void *);
extern void moby_set_state(void *, s32, s32);
extern void sound_stop_us(s32);
extern s32 moby_play_sound_us(s32, s32, struct Moby *);
extern u8 *particle_spawn_sparkle(u8 *position, s32 life, f32 size, f32 start_size, s32 colour, s32 roll_kind,
                             s32 spin, void *velocity, f32 unk, s32 delay);
extern void draw_callback_add(void *, void *);
extern void path_laser_draw(void *arg0);
extern s32 damage_scale_for_armor(s32 a);
extern s32 coll_line_damage(void *, void *, void *, s32, s32, s32, s32, f32, f32);

/* Update of a laser beam that steps along the point path in pvars+0: it spans one pair of
   consecutive points while on, for pvars+0x24 seconds each, and after the last pair goes off for
   pvars+0x28 seconds. While on it damages what it crosses and plays a sound. */
void path_laser_update_us(struct Moby *obj) {
    struct PathLaserVars *v = obj->pvar;
    struct SoundSlot *s;
    s32 off;

    switch (obj->state) {
    case 0:
        if (v->map_path_index == -1) {
            moby_remove_us(obj);
            return;
        }
        obj->in_view = 0;
        obj->mode_flags |= 1;
        v->unk_5C = 0;
        v->unk_54 = map_path_table_thran_us[v->map_path_index];
        v->curve = v->from = ((struct MapPathTable *)v->unk_54)->pts[0];
        v->unk_A0 = v->position = ((struct MapPathTable *)v->unk_54)->x;
        v->unk_B0 = -1;
        v->unk_B4 = -1;
        v->unk_B8 = (v->unk_2F << 24) | (v->unk_2E << 16) | (v->unk_2D << 8) | v->unk_2C;
        v->unk_BC = (v->unk_2F << 24) | (v->unk_2E << 16) | (v->unk_2D << 8) | v->unk_2C;
        fx_curve_wobble_init_us(&v->curve, jagged_curve_params_thran_us);
        if (v->unk_20 == 0) {
            v->timer = v->timer22;
            moby_set_state(obj, 2, -1);
        } else {
            v->timer = v->timer2;
            moby_set_state(obj, 1, -1);
        }
        return;
    case 2:
        if (v->sound != -1) {
            s = sound_slots_base_us + (v->sound << 7);
            if (s->owner == obj && s->state != 0) {
                sound_stop_us(v->sound);
            }
        }
        v->sound = -1;
        if (timer_tick_seconds(&v->timer) != 0) {
            v->timer = v->timer2;
            moby_set_state(obj, 1, -1);
        }
        return;
    case 1:
        if (timer_tick_seconds(&v->timer) != 0) {
            v->unk_5C = v->unk_5C + 1;
            if (v->unk_5C >= ((struct MapPathTable *)v->unk_54)->count - 1) {
                v->unk_5C = 0;
                v->timer = v->timer22;
                moby_set_state(obj, 2, -1);
            } else {
                v->timer = v->timer2;
            }
            /* Byte offset of the current point in the path block, then of the next one. */
            off = (v->unk_5C << 4) + 0x10;
            v->curve = v->from = *(vu0_v4 *)((u8 *)(void *)v->unk_54 + off);
            off += 0x10;
            v->unk_A0 = v->position = *(vu0_v4 *)((u8 *)(void *)v->unk_54 + off);
            obj->position = v->position;
            refresh_moby_spatial_bounds_from_basis_us(obj);
            if (obj->state == 2) {
                return;
            }
        }
        if (v->sound == -1 || (s = sound_slots_base_us + (v->sound << 7), s->owner != obj) || s->state == 0) {
            v->sound = moby_play_sound_us(0, 4, obj);
        }
        particle_spawn_sparkle(&v->from, 1, 1.0f, 1.0f, (v->unk_2F << 24) | (v->unk_2E << 16) | (v->unk_2D << 8) | v->unk_2C,
                          0, 0, zero_vector_thran_us, 0.0f, 0);
        particle_spawn_sparkle(&v->position, 1, 1.0f, 1.0f, (v->unk_2F << 24) | (v->unk_2E << 16) | (v->unk_2D << 8) | v->unk_2C,
                          0, 0, zero_vector_thran_us, 0.0f, 0);
        curve_handles_wobble(&v->curve, jagged_curve_params_thran_us);
        draw_callback_add(path_laser_draw, obj);
        if (coll_line_damage(obj, &v->from, &v->position, 0x410001, 0, 1, 0,
                              (f32)damage_scale_for_armor(hero_max_health_us[0] / 5 + 1), 1.0f) != 0
            && coll_hit_moby_thran_us[0] != 0 && v->unk_64 <= 0) {
            moby_play_sound_us(1, 0, obj);
            v->unk_64 = 0x14;
        }
        break;
    }
}
/* localdecomp:end func_L19_003CDA90 */

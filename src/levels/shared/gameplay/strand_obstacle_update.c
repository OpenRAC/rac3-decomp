#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_19.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/gameplay/strand_obstacle_update.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/shared_gameplay_records.h"
#include "structs/sound.h"

/* localdecomp:start func_L19_00335470 */
#include "vu0.h"
extern u8 sound_slots_base[];
extern void route_node_set_enabled(s32, void *, s32);
extern void strand_obstacle_init(void *);
extern void strand_paths_recenter(void *);
extern void math_refresh_random_vector_table(void);
extern void strand_obstacle_build_points(void *);
extern void strand_obstacle_draw(void *);
extern void moby_set_state(void *, s32, s32);
extern s32 moby_state_entered(void *);
extern s32 timer_tick(void *);
extern void draw_callback_add(void *, void *);
extern s32 moby_is_triggered(void *);
extern void *explosion_l04_spawn(void *, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, void *, f32, f32);
extern void sound_stop(s32);
extern s32 moby_play_sound(s32, s32, void *);
extern void moby_remove(void *);


/* Update of an obstacle made of four waving strands that blocks a route node. It cycles through
   three timed phases, keeps a looping sound going, and when triggered bursts, reopens the node
   and removes itself. */
void strand_obstacle_update(struct Moby *moby) {
    struct StrandObstacleVars *pvars = moby->pvar;
    s32 flags;
    s32 sound_slot;
    struct SoundSlot *sound;
    u8 *pos;

    switch (moby->state) {
    case 0:
        pos = &moby->position;
        *(vu0_v4 *)&pvars->unk_00 = *(vu0_v4 *)pos;
        if (pvars->moby_index != -1 && pvars->unk_14 != 0) {
            route_node_set_enabled(pvars->moby_index, pos, 0);
        }
        strand_obstacle_init(moby);
        flags = pvars->flags;
        if (flags & 1) {
            if (flags & 0x10) {
                strand_paths_recenter(moby);
            }
        }
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        if (moby_state_entered(moby) != 0) {
            *(vu0_v4 *)&moby->position = *(vu0_v4 *)&pvars->unk_00;
        }
        if (timer_tick(&pvars->timer) != 0) {
            pvars->timer = pvars->timer2;
            moby_set_state(moby, 2, -1);
        }
        break;
    case 2:
        if (timer_tick(&pvars->timer) != 0) {
            pvars->timer = pvars->timer22;
            moby_set_state(moby, 3, -1);
        }
        break;
    case 3:
        if (timer_tick(&pvars->timer) != 0) {
            pvars->timer = pvars->timer3;
            moby_set_state(moby, 1, -1);
        }
        break;
    }
    /* Flag 0x20 stops the animation and drawing; 0x40 skips the noise update. */
    flags = pvars->flags;
    if ((flags & 0x20) == 0) {
        if ((flags & 0x40) == 0) {
            math_refresh_random_vector_table();
        }
        strand_obstacle_build_points(moby);
        draw_callback_add(strand_obstacle_draw, moby);
    }
    if (moby_is_triggered(moby) != 0) {
        vu0_v4 burst_pos = { 0.0f, 0.0f, 1.0f, 0.0f };
        vec_add_ba(&burst_pos, &burst_pos, &moby->position);
        explosion_l04_spawn(&burst_pos, 0, 0, 0, 0, 20, 45, 1, 1, 0, 0, 0, 1.0f, 20.0f);
        if (pvars->moby_index != -1 && pvars->unk_14 != 0) {
            route_node_set_enabled(pvars->moby_index, &moby->position, 1);
        }
        sound_slot = pvars->sound_slot;
        if (sound_slot != -1) {
            sound = sound_slots_base + (sound_slot << 7);
            if (sound->owner == moby && sound->state != 0) {
                sound_stop(sound_slot);
            }
        }
        pvars->sound_slot = -1;
        moby_play_sound(1, 0, moby);
        moby_remove(moby);
    } else {
        if (pvars->sound_slot != -1) {
            sound = sound_slots_base + (pvars->sound_slot << 7);
            if (sound->owner == moby && sound->state != 0) {
                return;
            }
        }
        pvars->sound_slot = moby_play_sound(0, 4, moby);
    }
}
/* localdecomp:end func_L19_00335470 */

/* localdecomp:start func_L19_00335748 */
__asm__(".extern D_L19_001DCD24, 4");
extern f32 moby_front_point_distance_l19;
extern void vec_scale(void *, void *, f32);

/* Writes the point at a fixed distance (`moby_front_point_distance_l19`) along the moby's forward row from its
   position. */
void moby_front_point_2(struct Moby *moby, u8 *out) {
    vec_scale(out, moby->matrix, moby_front_point_distance_l19);
    vec_add_ba(out, out, &moby->position);
}
/* localdecomp:end func_L19_00335748 */

#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_03.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_03.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l03_001df99c.h"
#include "names/levels/single/d_l03_001dfa80.h"
#include "names/levels/single/d_l03_001e2440.h"
#include "names/variants/levels/shared/camera/sparkle_burst_to_camera.h"
#include "pvars/levels.h"
#include "pvars/shared_camera.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/pad.h"
#include "structs/shared_camera_records.h"
#include "structs/veldin_records.h"
#include "structs/sound.h"
#include "structs/camera_types.h"
#include "structs/particle.h"


/* localdecomp:start func_L03_0034A2C0 */
extern void moby_set_state(SparkleBurstToCameraMoby *, s32, s32);
extern s32 moby_is_triggered(void *);
extern s32 moby_state_entered(struct Moby *);
extern s32 moby_play_sound(s32, s32, void *);
extern void sparkle_burst_to_camera(void *, s32);
extern void moby_sounds_stop(void *, s32);
extern f32 cycle_phase_curve(s32, s32, s32, f32, f32, f32);
extern f32 lerp(f32, f32, f32);
extern s32 colour_lerp(s32, s32, f32);
extern void moby_set_colour(struct Moby *, s32, s32, s32);
extern s32 timer_tick(void *);
extern void moby_remove(void *);
extern u8 hero_position[];
__asm__(".extern D_L03_001DF4C0, 4");
extern s32 level_frame_count;
__asm__(".extern D_L03_001DD610, 4");
extern s32 D_L03_001DD610;

/* Updates a moby that waits to be triggered, bursts into sparkles and disappears, or, in state
   3, drifts by the velocity at pvars +0 while its size, color and opacity change over the timer
   at pvars +0x2C, then removes itself. */
void sparkle_vanish_moby_update(struct Moby *moby) {
    struct SparkleVanishMobyVars *pvars;
    f32 progress;
    s32 colour;

    pvars = moby->pvar;
    switch (moby->state) {
    case 0:
        pvars->unk_24 = 0;
        moby->position.y = ((struct VeldinEventsHeroPosition *)hero_position)->position_y;
        moby_set_state((SparkleBurstToCameraMoby *)moby, 1, -1);
        break;
    case 1:
        if (moby_is_triggered(moby) != 0) {
            moby_set_state((SparkleBurstToCameraMoby *)moby, 2, -1);
        }
        break;
    case 2:
        if (moby_state_entered(moby) != 0) {
            if (level_frame_count >= 0x1F) {
                moby_play_sound(0, 0, moby);
            }
            sparkle_burst_to_camera(&moby->position, 10);
            moby->collision = 0;
            moby->mode_flags = (moby->mode_flags | 0x41) & 0xEFFF;
            moby_sounds_stop(moby, 1);
        }
        break;
    case 3:
        *(s32 *)&moby->anim_speed = 0;
        progress = cycle_phase_curve(1, 0, 0, (f32)pvars->timer, (f32)pvars->period, 1.0f);
        moby->opacity = (s32)((1.0f - progress) * 128.0f);
        if (D_L03_001DD610 != 0) {
            moby->mode_flags |= 8;
        } else {
            moby->mode_flags &= ~8;
        }
        moby->scale = lerp(pvars->unk_1C, pvars->unk_20, progress);
        colour = colour_lerp(pvars->unk_18, pvars->unk_14, progress);
        vec_add_ab(&moby->position, &moby->position, pvars);
        moby_set_colour(moby, colour & 0xFF, (colour >> 8) & 0xFF, (colour >> 16) & 0xFF);
        if (timer_tick(&pvars->timer) != 0) {
            moby_remove(moby);
        }
        break;
    }
}
/* localdecomp:end func_L03_0034A2C0 */

/* localdecomp:start func_L03_0034A4B8 */
extern vu0_v4 camera_position;
extern void vec_set_length(void *, void *, f32);
extern f32 rand_range(f32, f32);
extern s32 rand_below(s32);
extern void vec_rotate_axis(void *, void *, void *, f32);
extern f32 rand_range_signed(f32, f32);
extern struct Particle *particle_spawn_sparkle(void *position, s32 life, f32 size, f32 start_size, s32 colour, s32 roll_kind, s32 spin, void *velocity, f32 unk, s32 delay);

/* Throws count pairs of sparkle particles from a position, fanned out around the direction of
   the camera and tossed upward. */
void sparkle_burst_to_camera(void *origin, s32 count) {
    f32 *position = origin;
    vu0_v4 velocity, spawn_at, to_camera, axis, offset;
    f32 size, angle, spread, dt;
    s32 spin, i;
    struct Particle *p;
    vec_sub_ab(&to_camera, &camera_position, position);
    vec_set_length(&offset, &to_camera, 0.3f);
    to_camera.z = 0.0f;
    axis.x = 0.0f;
    axis.y = 0.0f;
    axis.z = 1.0f;
    axis.w = 1.0f;
    i = 0;
    if (count > 0) {
        dt = 0.020000001f;
        spread = to_camera.z;
        while (i < count) {
            size = rand_range(0.5f, 2.0f);
            spin = rand_below(2);
            if (spin == 0) spin--;
            angle = rand_range(-1.0471976f, 1.0471976f);
            vec_rotate_axis(&velocity, &to_camera, &axis, angle);
            vec_set_length(&velocity, &velocity, rand_range(0.05f, 3.0f) * dt);
            velocity.z = rand_range(1.0f, 5.0f) * dt;
            vec_add_ab(&spawn_at, position, &offset);
            position[0] += rand_range_signed(spread, 0.15f);
            position[1] += rand_range_signed(spread, 0.15f);
            position[2] += rand_range_signed(spread, 0.15f);
            p = particle_spawn_sparkle(&spawn_at, 50, size * 0.1f, size, 0xDD10FF10, 0, spin, &velocity, 0.0028800003f, 0);
            if (p) p->draw_range = 0x74;
            p = particle_spawn_sparkle(&spawn_at, 50, size * 0.07f, size * 0.7f, 0xDD10FF10, 1, -spin, &velocity, 0.0028800003f, 0);
            if (p) p->draw_range = 0x74;
            i++;
        }
    }
}
/* localdecomp:end func_L03_0034A4B8 */

/* localdecomp:start func_L03_0034A760 */
extern struct MobyHit *damage_queue_get(struct Moby *, s32, s32);
/*
 * Takes the moby's pending hit: if it came from a moby of class 208 or 2085, sets the byte. The
 * hit slot is then cleared.
 */
void timed_lowering_switch_take_hit(struct Moby *moby) {
    struct MobyHit *hit = damage_queue_get(moby, 0x10000, 0);
    if (hit != 0) {
        struct Moby *attacker = hit->attacker;
        if (attacker != 0) {
            s16 class_id = attacker->oclass;
            if (class_id == 208 || class_id == 2085) {
                moby->class_byte = 1;
            }
        }
    }
    moby->hit = 255;
}
/* localdecomp:end func_L03_0034A760 */

LINKER_REMNANT("asm/levels", func_L03_0034A7C8);

/* localdecomp:start func_L03_0034A7D8 */
extern void front_moby_wobble_init(void *, void *, s32, s32, void *, s32, s32, s32, void *, void *, s32);
extern void moby_anim_blend(void *, s32, s32, s32);
extern f32 moby_anim_frame_number(void *);
extern void sound_stop(s32);
extern void moby_sway_update(void *, void *, s32);
__asm__(".extern D_L03_001DD620, 4");
extern f32 timed_lowering_switch_raise_height;
__asm__(".extern D_L03_001DD624, 4");
extern f32 timed_lowering_switch_ease_rate;
extern u8 sound_slots_base[];

/* Updates a part that waits raised for a hit from one of two weapons, lowers to its base height,
   stays down for a time set by pvars +0x150 and +0x154, then rises again. The height at pvars
   +0x78 eases toward its goal each frame. */
void timed_lowering_switch_update(struct Moby *moby) {
    struct MobyHitLoweredPartVars *pvars = moby->pvar;
    s32 sound_slot;
    struct SoundSlot *sound;

    timed_lowering_switch_take_hit(moby);
    switch (moby->state) {
    case 0:
        pvars->position_z = moby->position.z;
        front_moby_wobble_init(moby, &pvars->wobble, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        *(vu0_q *)&pvars->wobble = *(vu0_q *)&moby->position;
        pvars->wobble.z += timed_lowering_switch_raise_height;
        if (moby->cur_seq != 0) {
            moby_anim_blend(moby, 0, 0, 10);
        }
        moby_set_state((SparkleBurstToCameraMoby *)moby, 4, -1);
        break;
    case 1:
        pvars->wobble.z += (pvars->position_z + timed_lowering_switch_raise_height - pvars->wobble.z) * (timed_lowering_switch_ease_rate * 1.2f);
        if (moby->class_byte != 0) {
            if (moby->cur_seq != 1) {
                moby_anim_blend(moby, 1, 0, 10);
            }
            moby_set_state((SparkleBurstToCameraMoby *)moby, 2, -1);
        }
        break;
    case 2:
        pvars->wobble.z += (pvars->position_z - pvars->wobble.z) * (timed_lowering_switch_ease_rate * 1.2f);
        if (moby_state_entered(moby)) {
            moby->collision = moby->pclass->collision;
            pvars->sound_slot = moby_play_sound(0, 4, moby);
        }
        if (moby->anim_flags & 2) {
            if (moby->cur_seq != 2) {
                moby_anim_blend(moby, 2, 0, 10);
            }
            moby_set_state((SparkleBurstToCameraMoby *)moby, 3, -1);
        }
        break;
    case 3:
        pvars->wobble.z += (pvars->position_z - pvars->wobble.z) * (timed_lowering_switch_ease_rate * 1.2f);
        if (moby_state_entered(moby)) {
            pvars->unk_148 = 200;
        }
        if ((f32)((moby->state_time)++) > ((pvars->unk_150 + pvars->unk_154) * 60.0f * 5.0f + 2.0f) / 6.0f) {
            if (moby->cur_seq != 3) {
                moby_anim_blend(moby, 3, 0, 10);
            }
            moby_set_state((SparkleBurstToCameraMoby *)moby, 4, -1);
        }
        break;
    case 4:
        pvars->wobble.z += (pvars->position_z + timed_lowering_switch_raise_height - pvars->wobble.z) * (timed_lowering_switch_ease_rate * 1.2f);
        if (moby->prev_seq == 3) {
            if (moby_anim_frame_number(moby) > 5.0f) {
                moby->collision = 0;
            }
        }
        if (moby->anim_flags & 2) {
            if (moby->cur_seq != 0) {
                moby_anim_blend(moby, 0, 0, 10);
            }
            moby->class_byte = 0;
            moby->collision = 0;
            moby_set_state((SparkleBurstToCameraMoby *)moby, 1, -1);
            sound_slot = pvars->sound_slot;
            if (sound_slot != -1) {
                sound = sound_slots_base + (sound_slot << 7);
                if (sound->owner == moby && sound->state != 0) {
                    sound_stop(sound_slot);
                }
            }
            pvars->sound_slot = -1;
        }
        break;
    }
    moby_sway_update(moby, &pvars->wobble, 0);
}
/* localdecomp:end func_L03_0034A7D8 */

/* localdecomp:start func_L03_0034AB60 */
extern void level24_message_setup(struct Moby *);
extern void level24_message_show(struct Moby *);
extern void phoenix_story_scene_show(struct Moby *);
extern u8 story_flags[];

/* State dispatcher: sets itself up, then waits for the byte at `story_flags` +0xDB to pick state 2
   or 3, and runs that state's handler. */
void phoenix_story_scene_update(struct Moby *moby) {
    switch (moby->state) {
    case 0:
        level24_message_setup(moby);
        break;
    case 1:
        if (story_flags[0xDB] == 1) {
            moby_set_state((SparkleBurstToCameraMoby *)moby, 2, -1);
        }
        if (story_flags[0xDB] == 2) {
            moby_set_state((SparkleBurstToCameraMoby *)moby, 3, -1);
        }
        break;
    case 2:
        level24_message_show(moby);
        break;
    case 3:
        phoenix_story_scene_show(moby);
        break;
    }
}
/* localdecomp:end func_L03_0034AB60 */

/* localdecomp:start func_L03_0034AC40 */
extern void hero_change_state(s32, s32);
extern void camera_scripted_set(s32, void *, void *, s32, s32, s32);
extern void camera_scripted_set_angles(s32, void *);
extern void camera_scripted_set_position(s32, void *);
extern s32 autosave_request(s32, s32);
extern void message_slot_show(s32, s32, s32, s32, s32, s32, s32);
extern void request_level_change(s32, s32);
extern s32 listed_mobys_count_unfinished(struct Moby *, s32);
extern void listed_moby_reset_to_start(void *, struct Moby *);
extern u8 game_camera_position[];
extern u8 *cuboids;
extern s32 D_L03_001E1410[] __attribute__((section(".sdata")));
typedef struct {
    u8 pad0[0x558];
    u8 unk_558;
    u8 pad559[0x5C0 - 0x559];
} P_0034AC40;
extern P_0034AC40 D_001CD0C0[];
extern struct Pad *hero_pad;
extern u8 *moby_list_head;
extern struct Moby *moby_array_0034AC40;
__asm__(".extern D_L03_001DD63C, 4");
extern s32 D_L03_001DD63C;

/* State 3 of the moby: on entry switches to a scripted camera and lists up to five of the eight
   records at D_001CD0C0 whose byte +0x558 is set. Afterwards Start requests a change to level 3,
   and the four mobys listed at pvars +0x10 are reset when fewer than two of them are left. */
void phoenix_story_scene_show(struct Moby *moby) {
    struct ClassL03_0034ac40Vars *pvars = moby->pvar;
    s32 count = 0;
    s32 i;
    s32 j;
    struct Moby *other;

    if (moby_state_entered(moby) != 0) {
        hero_change_state(0x74, 1);
        camera_scripted_set(0, game_camera_position, game_camera_position + 0x10, 1, 100, 0);
        camera_scripted_set_angles(0, cuboids + (pvars->cuboid_index2 << 7) + 0x70);
        camera_scripted_set_position(0, cuboids + (pvars->cuboid_index2 << 7) + 0x30);
        story_flags[0xDB] = 0;
        autosave_request(0, 3);
        D_L03_001DD63C = 0;
        for (j = 3; j >= 0; j--) {
            D_L03_001E1410[j] = -1;
        }
        for (j = 0; j < 8 && count < 5; j++) {
            if (D_001CD0C0[j].unk_558 != 0) {
                D_L03_001E1410[count] = j;
                count++;
            }
        }
        message_slot_show(0, 5, 0xE79, 1, 0, 0, 0);
    }
    if (hero_pad->pressed & 0x800) {
        request_level_change(3, 1);
    }
    /* With fewer than two left (states 2 and 3 not counted), every moby of class 0x1B9B has its
       byte +0xBC set. */
    if (listed_mobys_count_unfinished(moby, 1) < 2) {
        D_L03_001DD63C = 1;
        for (other = moby_list_head; other != 0; other = other->next) {
            if (other->oclass == 0x1B9B) {
                other->class_byte = 1;
            }
        }
    }
    if (listed_mobys_count_unfinished(moby, 0) < 2) {
        for (i = 0; i < 4; i++) {
            listed_moby_reset_to_start(moby, &moby_array_0034AC40[((s32 *)(pvars->unk_10))[i]]);
        }
        D_L03_001DD63C = 0;
    }
}
/* localdecomp:end func_L03_0034AC40 */

/* localdecomp:start func_L03_0034AE68 */
extern struct Moby *moby_array;
/* Counts which of the four mobys listed at pvars +0x10 are not in state 3; with the flag set,
   those in state 2 are left out as well. */
s32 listed_mobys_count_unfinished(struct Moby *moby, s32 skip_state_2) {
    s32 *indices = (s32 *)((u8 *)moby->pvar + 16);
    s32 count = 0;
    s32 i;
    for (i = 0; i < 4; i++) {
        if (indices[i] != -1) {
            u8 state = moby_array[indices[i]].state;
            if (state != 3 && (skip_state_2 == 0 || state != 2)) {
                count++;
            }
        }
    }
    return count;
}
/* localdecomp:end func_L03_0034AE68 */

/* localdecomp:start func_L03_0034AED8 */

/* Puts a moby back at the start position saved in its pvars (the offset depends on its class),
   makes it visible again and returns it to state 0. Does nothing if either argument is 0. */
void listed_moby_reset_to_start(void *owner, struct Moby *moby) {
    if (owner == 0 || moby == 0) {
        return;
    }
    if (moby->oclass == 7003) {
        *(vu0_q *)&moby->position = ((SparkleBurstToCameraVars *)moby->pvar)->unk_940;
    }
    if (moby->oclass == 7062) {
        *(vu0_q *)&moby->position = ((SparkleBurstToCameraVars *)moby->pvar)->unk_150;
    }
    if (moby->oclass == 7063) {
        *(vu0_q *)&moby->position = ((SparkleBurstToCameraVars *)moby->pvar)->unk_300;
    }
    if (moby->oclass == 7066) {
        *(vu0_q *)&moby->position = ((SparkleBurstToCameraVars *)moby->pvar)->unk_190;
    }
    moby->hit = 255;
    moby->mode_flags &= ~2;
    moby_set_state(moby, 0, -1);
}
/* localdecomp:end func_L03_0034AED8 */

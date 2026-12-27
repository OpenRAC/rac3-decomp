#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_19.h"
#include "names/levels/shared.h"
#include "pvars/thran_asteroid_belt.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/shared_gameplay_records.h"
#include "vu0.h"
#include "structs/hero_types.h"
#include "structs/stream.h"
#include "structs/globals_system.h"

/* localdecomp:start func_L19_003D98E0 */
extern struct Hero hero;
extern StreamState sound_stream_state;
extern u8 item_owned_23[];
extern u8 item_new_23[];
extern GadgetPickupUpdateView D_L19_001DF434;
__asm__(".extern D_L19_001DF434, 16");
extern s32 gadget_pickup_sequence_active_thran;

extern void moby_remove(void *);
extern void moby_set_state(void *, s32, s32);
extern s32 moby_is_triggered(void *);
extern void gadget_pickup_start(struct Moby *);
extern s32 moby_state_entered(void *);
extern s32 stream_voice_play_preloaded(void);
extern void hero_orbit_camera_update(void *);
extern void hero_anim_set(s32, s32, f32);
extern void moby_anim_blend(void *, s32, s32, s32);
extern void message_show(s32, s32, s32);
extern s32 timer_tick_short(void *);
extern void objectives_refresh_all(void);
extern void quick_select_add(s32);
extern void hero_teleport(void *, void *, s32, s32);
extern void camera_end_current(s32, s32);
extern s32 autosave_request(s32, s32);

/* Update of the pickup for item 0x23. When triggered it starts the pickup sequence, keeps itself
   on the hero while his animation plays, then gives the item, adds it to quick select, moves the
   hero back and shows a message. It removes itself if the item is already owned. */
void gadget_pickup_update(struct Moby *moby) {
    struct Moby *self = moby;
    GadgetPickupVarsUs *pvars;
    struct StreamState *voice;
    struct Hero *ratchet;

    pvars = self->pvar;
    if (self->state == 0) {
        if (item_owned_23[0] != 0) {
            moby_remove(self);
            return;
        }
        *(vu0_q *)pvars = *(vu0_q *)&self->position;
        pvars->rotation_z = self->rotation.z;
        self->in_view = 0;
        self->mode_flags = self->mode_flags | 1;
        moby_set_state(self, 1, -1);
    }

    switch (self->state) {
    case 1:
        if (moby_is_triggered(self)) {
            gadget_pickup_start(self);
        }
        break;
    case 2:
        voice = &sound_stream_state;
        if (voice->unk_76 == 0) {
            if (voice->unk_9E == 3 && voice->sound_id < 0x1B58) {
                if (moby_state_entered(self)) {
                    stream_voice_play_preloaded();
                }
            }
        }
        ratchet = &hero;
        ratchet->invulnerable_frames = 3;
        D_L19_001DF434.unk_04 = 1;
        hero_orbit_camera_update(self);
        self->position = ratchet->pos;
        self->rotation = ratchet->rot;
        if (ratchet->anim_flags & 2) {
            hero_anim_set(0, 0, 25.0f);
        }
        if (self->prev_seq == 1 && (self->anim_flags & 2)) {
            if (self->cur_seq != 0) {
                moby_anim_blend(self, 0, 0, 0);
            }
            self->in_view = 0;
            self->mode_flags = self->mode_flags | 1;
            moby_set_state(self, 3, -1);
        }
        break;
    case 4:
        if (moby_state_entered(self)) {
            message_show(0xAF5, 0x64, 0);
        }
        moby_remove(self);
        break;
    case 3:
        if (timer_tick_short(&pvars->unk_14) != 0) {
            struct Hero *hero_data;
            item_owned_23[0] = 1;
            item_new_23[0] = 1;
            objectives_refresh_all();
            quick_select_add(0x23);
            hero_data = &hero;
            hero_data->pending_item_0 = 0x23;
            gadget_pickup_sequence_active_thran = 0;
            hero_teleport(&hero_data->pos, &hero_data->rot, 0, 0);
            camera_end_current(0, 0);
            autosave_request(0, -1);
            moby_set_state(self, 4, -1);
        }
        break;
    }
}
/* localdecomp:end func_L19_003D98E0 */

/* localdecomp:start func_L19_003D9B70 */
extern u8 mirror_mode_enabled;
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern f32 angle_add(f32, f32);
extern f32 angle_sub(f32, f32);
extern void fade_to_black(s32);
extern void hero_restore_character(s32);
extern void camera_scripted_set(s32, void *, void *, s32, s32, s32);
extern void camera_scripted_set_position(s32, void *);
extern void camera_scripted_set_angles(s32, void *);
extern void stream_voice_request(s32, s32);

/* Begins the pickup sequence: places the hero 2.5 units in front of the saved point facing back
   at it, sets up the scripted camera to one side, moves the moby onto the hero and switches to
   state 2. */
void gadget_pickup_start(struct Moby *moby) {
    struct GadgetPickupVars *pvars = moby->pvar;
    f32 hero_goal[4];
    f32 hero_angles[4];
    f32 camera_pos[4];
    f32 camera_angles[4];
    struct Hero *ratchet;

    moby->in_view = 1;
    moby->mode_flags &= 0xFFFE;
    moby->scale = moby->pclass->scale;
    hero_goal[0] = fast_cos(pvars->angle) * 2.5f;
    hero_goal[1] = fast_sin(pvars->angle) * 2.5f;
    hero_goal[2] = 0.0f;
    vec_add_ab(hero_goal, hero_goal, pvars);
    qzero(hero_angles);
    hero_angles[2] = angle_add(pvars->angle, 3.1415927f);
    fade_to_black(8);
    ratchet = &hero;
    if (ratchet->body_kind == 3) {
        hero_restore_character(0);
    }
    hero_teleport(hero_goal, hero_angles, 0x74, 0);
    camera_pos[0] = fast_cos(pvars->angle) * 1.25f;
    camera_pos[1] = fast_sin(pvars->angle) * 1.25f;
    camera_pos[2] = 0.0f;
    camera_pos[0] = camera_pos[0] + fast_cos(angle_add(pvars->angle, 1.5707964f)) * 4.0f;
    camera_pos[1] = camera_pos[1] + fast_sin(angle_add(pvars->angle, 1.5707964f)) * 4.0f;
    vec_add_ab(camera_pos, camera_pos, pvars);
    camera_pos[2] = camera_pos[2] + 1.0f;
    qzero(camera_angles);
    camera_angles[2] = angle_sub(pvars->angle, 1.5707964f);
    camera_scripted_set(0, camera_pos, camera_angles, 1, 0, 0);
    camera_scripted_set_position(0, camera_pos);
    camera_scripted_set_angles(0, camera_angles);
    moby->position = ratchet->pos;
    moby->rotation = ratchet->rot;
    if (moby->cur_seq != 1) {
        moby_anim_blend(moby, 1, 2, 0);
    }
    hero_anim_set(0x66, 0, 0.0f);
    if (mirror_mode_enabled != 0) {
        moby->mode_flags |= 0x8000;
    }
    ratchet->no_hold = 1;
    gadget_pickup_sequence_active_thran = 1;
    pvars->unk_14 = 0x32;
    if (sound_stream_state.channels[1].handle == 0) {
        if (sound_stream_state.voice_request == -1 && sound_stream_state.channels[2].handle == 0) {
            stream_voice_request(0xEB8, 0);
        }
    }
    moby_set_state(moby, 2, -1);
}
/* localdecomp:end func_L19_003D9B70 */

#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_effects.h"
#include "structs/shared_effects_records.h"
#include "common.h"
#include "vu0.h"
#include "structs/moby.h"
#include "structs/shared_gameplay_records.h"
#include "structs/sound.h"
#include "structs/gameplay_types.h"
extern void vec_set_length_us(void *, void *, f32);

/* localdecomp:start func_L39_00551FD0 */

extern u8 mp_sound_state_us[];
extern u8 coll_hit_point_mp_us[];
extern void vec_scale_us(void *, void *, f32);
extern void vec3_cross_us(void *, void *, void *);
extern s32 timer_tick_us(void *);
extern u8 gravity_step_magnetic(void *, void *, void *, s32, f32);
extern f32 hero_up_component_mp(void *, void *);
extern s32 coll_line_us(void *, void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern void damage_info_fill(void *, void *, s32, f32, void *);
extern s32 ball_damage_us(void *, s32, f32, void *, void *);
extern s32 sphere_in_view_mp(void *, s32, f32);
extern void draw_callback_add(void *, void *);
extern void deployable_10a9_draw_flying_mp(u8 *);
extern void deployable_10a9_draw_mp(u8 *);
extern void deployable_10a9_draw_state4_mp(u8 *);
extern void deployable_10a9_draw_dying_mp(u8 *);
extern void deployable_10a9_trail_mp_us(void *, void *, void *);
extern s32 player_moby_list_full(s32);
extern void player_moby_list_add(void *, s32);
extern s32 moby_play_sound_mp(s32, s32, void *);
extern s32 sound_slot_is_playing_mp(void *, s32);
extern void light_remove(s32);
extern void sound_stop_mp(s32);
extern void player_moby_list_remove(void *, s32);
extern void moby_update_bounds_us(void *);
extern void moby_remove_us(void *);


/* Update of the class 0x10A9 deployable. It flies under gravity until it hits something (state
   0), joins its owner's list (1), grows to full size (2), then stays for a limited time (3 and 4)
   before fading out and being removed (5); leaving the world removes it at once. Finally updates
   the moby's bounds at its current size. */
void deployable_10a9_update_mp_us(struct Moby *self) {
    struct Deployable10a9Vars *state = self->pvar;
    struct Deployable10a9Owner *owner = state->ratchet;
    vu0_v4 prev;
    vu0_v4 t10;
    vu0_v4 t20;
    vu0_v4 t30;
    Deployable10a9UpdateView buf;
    f32 s20;
    s32 hit;
    s32 cnt;
    s32 idx;
    struct SoundSlot *rec;
    struct Moby *o2;

    switch (self->state) {
    case 0:
        prev = self->position;
        vec_set_length_us(&t10, &state->strength, 0.2f);
        vec_add_ab(&t10, &t10, &self->position);
        state->velocity = gravity_step_magnetic(&state->strength, &t10, state, state->velocity, 0.0033333334140479565f);
        vec_add_ab(&self->position, state, &self->position);
        if (self->position.x < 2.0f || self->position.x > 1021.0f ||
            self->position.y < 2.0f || self->position.y > 1021.0f ||
            self->position.z < 2.0f || self->position.z > 1021.0f) {
            goto cleanup;
        }
        hit = 0;
        if (++state->counter >= 0x1F) {
            vec_sub_ab(&t20, &self->position, &owner->position);
            if (hero_up_component_mp(owner, &t20) < 0.5f) {
                vec_set_length_us(&t20, owner->unk_40, -3.0f);
                vec_add_ab(&t20, &t20, &prev);
                if (coll_line_us(&prev, &t20, 2, 0, 0) == 0) {
                    hit = -1;
                }
            }
        }
        if (hit == 0) {
            ((struct Moby *)owner->body_moby)->collision = 0;
            hit = coll_line_us(&prev, &self->position, 0x10, self->parent, 0);
            o2 = owner->body_moby;
            o2->collision = o2->pclass->collision;
            if (hit == 0) {
                goto state0_check;
            }
        }
        if (hit != -1) {
            self->position = *(vu0_v4 *)coll_hit_point_mp_us;
            state->unk_50 = *(vu0_v4 *)coll_hit_point_mp_us;
        } else {
            self->position = prev;
            *(vu0_v4 *)&state->unk_50 = prev;
        }
        vec_set_length_us(&t20, &state->strength, 0.1f);
        vec_add_ab(&self->position, &self->position, &t20);
        state->counter = 0;
        moby_set_state(self, 1, -1);
        vec_set_length_us(&self->matrix[2], &state->strength, 1.0f);
        self->matrix[0] = ((struct Moby *)owner->body_moby)->matrix[0];
        vec3_cross_us(&self->matrix[1], &self->matrix[0], &self->matrix[2]);
        vec3_cross_us(&self->matrix[0], &self->matrix[2], &self->matrix[1]);
        vec_set_length_us(&self->matrix[1], &self->matrix[1], state->unk_18);
        vec_set_length_us(&self->matrix[2], &self->matrix[2], state->unk_1C);
        t30 = *(vu0_v4 *)&state->unk_00;
        vec_scale_us(&t30, &t30, 3.0f);
        t30.w = 5627.925f;
        damage_info_fill(&buf, self, 0x10000, 5.0f, &t30);
        buf.b[0x19] = 1;
        ((Deployable10a9SpawnView *)buf.b)->oclass = self->oclass;
        buf.b[0x18] = 0;
        ball_damage_us(&self->position, 0, 1.0f, self, &buf);
    state0_check:
        t20 = self->position;
        t20.w = 2.0f;
        if (sphere_in_view_mp(&t20, 0, 96.0f) < 0) {
            goto draw;
        }
        draw_callback_add(deployable_10a9_draw_flying_mp, self);
        t30 = self->position;
        deployable_10a9_trail_mp_us(self, &t30, &prev);
        goto draw;
    case 1:
        if (player_moby_list_full(owner->player_index) == 0) {
            player_moby_list_add(self, owner->player_index);
        }
        state->unk_44 = 0;
        state->unk_48 = 0;
        state->unk_4C = 0;
        state->unk_34 = 0;
        state->unk_38 = 0;
        state->unk_3C = 0;
        state->unk_40 = 0;
        moby_play_sound_mp(1, 0, self);
        moby_set_state(self, 2, -1);
        goto draw;
    case 2:
        if (self->position.x < 2.0f || self->position.x > 1021.0f ||
            self->position.y < 2.0f || self->position.y > 1021.0f ||
            self->position.z < 2.0f || self->position.z > 1021.0f) {
            goto cleanup;
        }
        if (state->unk_18 < 2.2f) {
            state->unk_18 = state->unk_18 + 0.02f;
        }
        if (state->unk_1C < 1.2f) {
            state->unk_1C = state->unk_1C + 0.02f;
        }
        if (2.2f <= state->unk_18) {
            if (1.2f <= state->unk_1C) {
                moby_set_state(self, 3, -1);
            }
        }
        vec_set_length_us(&self->matrix[1], &self->matrix[1], state->unk_18);
        vec_set_length_us(&self->matrix[2], &self->matrix[2], state->unk_1C);
        vec_set_length_us(&t10, &state->strength, 0.01f);
        vec_add_ab(&self->position, &self->position, &t10);
        t20 = self->position;
        t20.w = 2.0f;
        if (sphere_in_view_mp(&t20, 0, 96.0f) < 0) {
            goto draw;
        }
        draw_callback_add(deployable_10a9_draw_mp, self);
        t30 = self->position;
        deployable_10a9_trail_mp_us(self, &t30, &prev);
        goto draw;
    case 3:
        if (++state->counter >= 0x709) {
            state->counter = 0;
            moby_set_state(self, 5, -1);
        }
        if (sound_slot_is_playing_mp(self, state->sound_slot) == 0) {
            state->sound_slot = moby_play_sound_mp(0, 4, self);
        }
        t10 = self->position;
        t10.w = 2.0f;
        if (sphere_in_view_mp(&t10, 0, 96.0f) < 0) {
            goto draw;
        }
        draw_callback_add(deployable_10a9_draw_mp, self);
        goto draw;
    case 4:
        if (++state->counter >= 0x3E9) {
            state->counter = 0;
            moby_set_state(self, 5, -1);
        }
        if (timer_tick_us(&state->timer) != 0) {
            moby_set_state(self, 2, -1);
            state->unk_40 = 0;
            state->timer = 0x1E;
        }
        t10 = self->position;
        t10.w = 2.0f;
        if (sphere_in_view_mp(&t10, 0, 96.0f) < 0) {
            goto draw;
        }
        draw_callback_add(deployable_10a9_draw_state4_mp, self);
        goto draw;
    case 5:
        if (++state->counter >= 0x15) {
        cleanup:
            if (state->slot != -1) {
                light_remove(state->slot);
            }
            state->slot = -1;
            idx = state->sound_slot;
            if (idx != -1) {
                rec = mp_sound_state_us + (idx << 7);
                if (rec->owner == self && rec->state != 0) {
                    sound_stop_mp(idx);
                }
            }
            state->sound_slot = -1;
            player_moby_list_remove(self, owner->player_index);
            moby_remove_us(self);
            return;
        }
        draw_callback_add(deployable_10a9_draw_dying_mp, self);
        goto draw;
    default:
        goto draw;
    }
draw:
    s20 = self->scale;
    self->scale = state->unk_18 * s20;
    self->hit = 0xFF;
    self->collision = self->pclass->collision;
    moby_update_bounds_us(self);
    self->scale = s20;
    self->collision = 0;
}
/* localdecomp:end func_L39_00551FD0 */

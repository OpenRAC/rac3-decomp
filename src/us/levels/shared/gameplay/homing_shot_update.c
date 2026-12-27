#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "common.h"
#include "vu0.h"
extern s32 hero_moby[];
#include "vu0.h"
extern u8 *ball_touched_mobys_us[];
#include "vu0.h"
#include "vu0.h"
#include "structs/sound.h"
#include "structs/gameplay_types.h"

/* localdecomp:start func_L01_003DA0B0 */
typedef struct {
    vu0_q direction;
    f32 life;
    s32 ticks, flag, state;
    f32 length;
    s32 lead, target;
} HomingShotVars;
extern u8 sound_slots_base_us[];
extern f32 homing_shot_cruise_speed_us;
extern f32 homing_shot_accel_us;
extern f32 D_L01_001DF548_003DA0B0;
extern s32 homing_shot_near_life_min_us;
extern s32 D_L01_001DF550_003DA0B0;
extern f32 homing_shot_hit_radius_us;
extern f32 homing_shot_roll_rate_us;
extern s32 homing_shot_loop_sound_end_us;
extern s32 homing_shot_hit_sound_next_us;
extern s32 homing_shot_hit_sound_interval_us;
extern s32 D_L01_001DFBC0_003DA0B0;
__asm__(".extern D_L01_001DF540, 4");
__asm__(".extern D_L01_001DF544, 4");
__asm__(".extern D_L01_001DF548_003DA0B0, 4");
__asm__(".extern D_L01_001DF54C, 4");
__asm__(".extern D_L01_001DF550_003DA0B0, 4");
__asm__(".extern D_L01_001DF554, 4");
__asm__(".extern D_L01_001DF55C, 4");
__asm__(".extern D_L01_001DF570, 4");
__asm__(".extern D_L01_001DF574, 4");
__asm__(".extern D_L01_001DF568, 4");
/* Returns 1 if the word at pvars+0xE8 of the moby is greater than the one at pvars+0xE4. */
static __inline__ s32 weak_003DBC80(struct Moby *moby) {
    struct WeakVars *vars = moby->pvar;
    return vars->unk_E8 > vars->unk_E4;
}
/* Update of the class 0x1D84 homing shot: accelerates it to its cruise speed, steers it, emits
   its trail, and on hitting something queues damage to every moby in range, explodes and removes
   the shot. Otherwise it moves it on. */
void homing_shot_update_us(void *object) {
    extern s32 moby_play_sound_us(s32, s32, void *);
    extern void sound_stop_us(s32);
    extern f32 angle_add_us(f32, f32);
    extern f32 angle_sub_us(f32, f32);
    extern void homing_shot_steer_us(void *, void *);
    extern void homing_shot_particles_us(struct Moby *, u8 *, void *);
    extern void damage_info_fill(void *, void *, u32, f32, void *);
    extern void damage_queue(void *, void *);
    extern f32 rand_angle_us(void);
    extern f32 fast_cos_us(f32);
    extern f32 fast_sin_us(f32);
    extern void vec_scale_us(void *, void *, f32);
    extern s32 ball_damage_us(void *, s32, f32, void *, s32);
    extern s32 rand_int_us(s32, s32);
    extern s32 timer_tick_us(void *);
    extern void moby_remove_us(struct Moby *);
    extern s32 particle_spawn_on_moby(void *, void *, u32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32);
    extern void *explosion_spawn_us(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
        s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
    struct { vu0_q next; HomingShotDamage hit; vu0_v4 temp; HomingShotDamage special; } w;
    struct SoundSlot *handle;
    f32 desired;
    struct Moby *self;
    struct HomingShotVars *v;
    s32 count, i;
    s32 weak;
    u8 **list;
    struct Moby *other;
    u8 *owner;
    f32 range;
    u32 color;
    f32 scale;
    s32 now;
    self = object;
    v = self->pvar;
    if (v->owns_sound) {
        if (v->sound_slot == -1) goto acquire;
        handle = (struct SoundSlot *)(sound_slots_base_us + (v->sound_slot << 7));
        if (handle->owner == self && handle->state != 0) goto acquired;
acquire:
        v->sound_slot = moby_play_sound_us(0, 4, self);
    acquired:;

    }
    desired = homing_shot_cruise_speed_us;
    if (v->length < desired) {
        v->length += homing_shot_accel_us;
        if (v->length > desired) v->length = desired;
    } else if (v->length > desired) {
        v->length -= D_L01_001DF548_003DA0B0;
        desired = homing_shot_cruise_speed_us;
    if (v->length < desired) v->length = homing_shot_cruise_speed_us;
    }
    if (self->uid & 1) self->rotation.x = angle_add_us(self->rotation.x, homing_shot_roll_rate_us);
    else self->rotation.x = angle_sub_us(self->rotation.x, homing_shot_roll_rate_us);
    homing_shot_steer_us(self, v);
    vec_add_ba(&w.next, &self->position, &((HomingShotVars *)v)->direction);
    damage_info_fill(&w.hit, self->parent, 0x20000001, v->damage, v);
    w.hit.kind = 3;
    w.hit.cls = self->oclass;
    w.hit.position.x = fast_cos_us(rand_angle_us()) * 3.33333349f;
    w.hit.position.y = fast_sin_us(rand_angle_us()) * 3.33333349f;
    w.hit.position.z = 0.0f;
    w.hit.position.w = 5627.9248046875f;
    w.hit.flags |= 1;
    if (v->ticks > D_L01_001DF550_003DA0B0 && !v->target_moby) {
        if (!weak_003DBC80(self->parent)) {
            range = (f32)(D_L01_001DF550_003DA0B0 + 15);
            vec_scale_us(&w.temp, v, range);
            vec_add_ab(&w.temp, &w.temp, &self->position);
            if (ball_damage_us(&self->position, 0x11, homing_shot_hit_radius_us * 1.5f, self->parent, 0)) {
                v->ticks = rand_int_us(homing_shot_near_life_min_us, D_L01_001DF550_003DA0B0);
            } else {
                vec_scale_us(&w.temp, v, range * 0.5f);
                vec_add_ab(&w.temp, &w.temp, &self->position);
                if (ball_damage_us(&self->position, 0x11, homing_shot_hit_radius_us * 1.5f, self->parent, 0))
                    v->ticks = rand_int_us(homing_shot_near_life_min_us, D_L01_001DF550_003DA0B0) / 2;
            }
        }
    }
    count = ball_damage_us(&self->position, 0x11, homing_shot_hit_radius_us, self->parent, 0);
    if (count == 0 && timer_tick_us(&v->ticks) == 0) goto no_collision;
    {
        weak = weak_003DBC80(self->parent);
        for (i = 0; i < count; i++) {
            other = ball_touched_mobys_us[i];
            if (other->oclass == 0x1AE6) {
                if (weak) {
                    damage_info_fill(&w.special, self->parent, 1, 9999.0f, v);
                    w.special.kind = 3;
                    w.special.cls = self->oclass;
                    damage_queue(other, &w.special);
                }
            } else damage_queue(other, &w.hit);
        }
        explosion_spawn_us(&self->position, 0, 20, 15, 15, 15, 35, 0, 1.75f, 0.0f, 0.0f, 2.0f,
            0, 0, 0, 0, 0, 1, 0x01010000, 0, 0x00388EF7, 0x63F7, 0x00407FFF, 0x20FF, 0x8FFF, 0x003064FF,
            0x7F60A0FF, 0x280000FF, 0x003064FF, 0);
        if (v->sound_slot != -1) {
            handle = (sound_slots_base_us + (v->sound_slot << 7));
            if (handle->owner == self && handle->state) sound_stop_us(v->sound_slot);
        }
        now = D_L01_001DFBC0_003DA0B0;
        v->sound_slot = -1;
        if (now + homing_shot_hit_sound_interval_us < homing_shot_hit_sound_next_us) homing_shot_loop_sound_end_us = -1;
        if (homing_shot_hit_sound_next_us < now || count) {
            moby_play_sound_us(1, 0, self);
            homing_shot_hit_sound_next_us = D_L01_001DFBC0_003DA0B0 + homing_shot_hit_sound_interval_us;
        }
        moby_remove_us(self);
        return;
    }
no_collision:
    {
        if (!v->trail_handle) {
            if (v->target_moby && v->target_moby == hero_moby[0]) { color = 0x7F0000FF; scale = 3.0f; }
            else { color = 0x7F10203F; scale = 2.25f; }
            qzero(&w.temp);
            w.temp.x = -1.2f;
            v->trail_handle = particle_spawn_on_moby(&w.temp, self, color, -1, 1, -1, 0, self->draw_dist, 0, 0, scale * 210000.0f, -0.1f, 1.0f);
        }
        homing_shot_particles_us(self, v, &w.next);
        *(vu0_q *)&self->position = w.next;
    }
}
/* localdecomp:end func_L01_003DA0B0 */

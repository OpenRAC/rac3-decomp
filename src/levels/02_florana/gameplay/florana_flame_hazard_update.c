#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_02.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_02.h"
#include "names/levels/shared.h"
#include "names/variants/levels/02_florana/gameplay/florana_flame_hazard_update.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/florana_records.h"
#include "structs/sound.h"
#include "structs/globals_camera.h"
#include "structs/gameplay_types.h"
#include "structs/particle.h"

/* localdecomp:start func_L02_003A0EE8 */
#include "vu0.h"
extern s32 level_current;
__asm__(".extern D_001D545C, 16");

typedef struct {
    s32 shape_group;
    u8 variant;
    u8 splashed;
    s16 unk_06;
    f32 gravity;
    s32 sound_slot;
    vu0_v4 velocity;
    s32 remove_timer;
    f32 radius;
    f32 spin_speed;
    s16 collision_delay;
    s16 bounces_left;
} FloranaFlameVars;
typedef struct FloranaFlame {
    u8 pad0[0x10];
    vu0_v4 pos;
    u8 state;
    u8 pad21[3];
    struct { u8 pad[0x10]; s32 f10; } *unk_24;
    u8 pad28[0x40];
    FloranaFlameVars *vars;
    u8 pad6C[0x2C];
    s32 unk_98;
    u8 pad9C[0xE];
    u16 unk_AA;
    u8 padAC[0x44];
    f32 angle;
    u8 padF4[4];
    f32 unk_F8;
} FloranaFlame;

struct Moby;
extern void florana_flame_hazard_init(struct Moby *);
extern s32 point_in_shape_group(void *, s32);
extern f32 angle_add(f32, f32);
extern s32 timer_tick_short(void *);
extern s32 coll_line(void *, void *, s32, void *, s32);
extern s32 coll_sphere_push(void *, s32, void *, f32);
extern void vec_reflect(void *, void *, void *);
extern f32 vec_length(void *);
extern f32 rand_range(f32, f32);
extern f32 rand_range_signed(f32, f32);
extern s32 rand_int(s32, s32);
extern s32 rand_below(s32);
extern struct Particle *particle_spawn_flame(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
extern s32 moby_play_sound(s32, s32, void *);
extern f32 vec_distance(void *, void *);
extern void blob_shadow_add(void *, f32);
extern s32 ball_damage(void *, s32, void *, s32, f32);
extern void vec_scale(void *, void *, f32);
extern s32 challenge_mode_active(void);
extern void damage_info_fill(void *, void *, s32, f32, void *);
extern void damage_info_fill_unpushed(void *, void *, s32, f32);
extern void damage_queue(void *, void *);
extern f32 raycast_down_height_front(void *, s32, s32, f32);
extern void sound_stop(s32);
extern s32 sound_slot_active_for_moby(void *, s32);
extern void vec_jitter(void *, f32);
extern void *fx_ring_spawn_level(void *, s32, f32, f32);
extern void moby_set_colour(void *, s32, s32, s32);
extern f32 rand_angle(void);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern struct Particle *particle_spawn_falling(void *, void *, s32, s32);
extern s32 timer_tick(void *);
extern void moby_remove(void *);

extern u8 hero_position[];
extern u8 sound_slots_base[];
extern struct Hero hero;
extern vu0_v4 collision_output[];
extern struct CameraTransform camera_transform_florana;
extern struct Moby *collision_hit_moby[];
extern struct Moby *collision_sphere_hits[];
extern f32 challenge_mode_damage_by_level[];
extern u8 *particle_type_textures[];
extern s32 level_current_sda;

/* Update of the Florana hazard (class 0x1976) that falls, bounces and throws flames. State 1
   waits for the hero to enter its shape group, state 2 flies and counts down its bounces, state
   3 carries on after them, state 4 falls away (splashing once below height 21) and state 5
   removes it. In states 2 and 3 it damages what it touches. */
void florana_flame_hazard_update(FloranaFlame *self) {
    FloranaFlameVars *vars;
    vu0_v4 old_position;
    FloranaFlameHazardUpdateView scratch;
    vu0_v4 temp_vec;
    vu0_v4 push;
    struct Particle *effect;
    f32 flame_size;
    f32 ground_z;
    s32 i;
    s32 target_count;
    s32 hurt_something;
    s32 coll_flags;
    s32 flame_count;
    s32 k;

    florana_flame_hazard_init((struct Moby *)self);
    vars = self->vars;
    switch (self->state) {
    case 1:
        if (vars->shape_group != -1 && point_in_shape_group(hero_position, vars->shape_group) != 0) {
            self->state = 2;
        }
        break;
    case 2:
        old_position = self->pos;
        vars->velocity.z -= vars->gravity;
        vec_add_ab(&self->pos, &self->pos, &vars->velocity);
        self->angle = angle_add(self->angle, vars->spin_speed);
        if (vars->unk_06 == 1) self->unk_F8 = 2.3561945f;
        if (self->pos.x < 2.0f || self->pos.x > 1021.0f || self->pos.y < 2.0f || self->pos.y > 1021.0f
            || self->pos.z < 2.0f || self->pos.z > 1021.0f) {
            self->state = 5;
        }
        if (timer_tick_short(&vars->collision_delay) != 0
            && (coll_line(&old_position, &self->pos, 2, self, 0) != 0
                || coll_sphere_push(&self->pos, 2, self, vars->radius) != 0)) {
            vu0_v4 *contact;
            if (vars->variant != 0) {
                vec_reflect(&vars->velocity, &vars->velocity, &collision_output[4]);
                vars->spin_speed = vec_length(&vars->velocity);
            } else {
                vec_reflect(&vars->velocity, &vars->velocity, &collision_output[4]);
                vars->velocity.z *= 0.7f;
                vars->velocity.y *= 1.15f;
                vars->velocity.x = 0.0f;
                vars->spin_speed = vec_length(&vars->velocity) * 0.6f;
                if (vars->velocity.y < -0.120000005f) vars->velocity.y = -0.18f;
                if (vars->spin_speed > 1.32f) vars->spin_speed = 1.32f;
            }
            /* Entry 2 of this collision result block is the contact point and entry 4 the
               surface normal. */
            contact = &collision_output[2];
            scratch.v[0] = *contact;
            scratch.v[0].z += 0.15f;
            flame_count = vars->bounces_left * 6;
            for (i = 0; i < flame_count; i++) {
                f32 flame_size = rand_range(0.3f, 0.6f) * 210000.0f;
                struct Particle *effect;
                scratch.v[1].x = rand_range_signed(0.0f, 0.020000001f);
                scratch.v[1].y = rand_range_signed(0.0f, 0.020000001f);
                scratch.v[1].z = rand_range(0.25f, 0.8f) * 0.020000001f;
                temp_vec = scratch.v[0];
                temp_vec.x += rand_range_signed(0.0f, 0.6f);
                temp_vec.y += rand_range_signed(0.0f, 0.6f);
                temp_vec.z += rand_range_signed(0.0f, 0.2f);
                effect = particle_spawn_flame(&temp_vec, &scratch.v[1], (rand_int(35, 60) * 5 + 2) / 6, 0x128090A0,
                                       rand_below(2) != 0 ? 1 : -1, 0x32, 0, flame_size, flame_size, 0.0f, 0);
                if (effect != 0) {
                    effect->texture = particle_type_textures[23][0];
                    effect->blend = 0x44;
                }
                if (vars->variant != 0) {
                    self->state = 3;
                    vars->velocity.z = 0.0f;
                    self->pos.z = collision_output[2].z + 0.98f;
                    vars->gravity = 0.008f;
                }
            }
            moby_play_sound(0, 0, self);
            {
            f32 dd = vec_distance(&self->pos, hero_position);
            f32 e = ((f32)vars->bounces_left * dd == 0.0f) ? 1.0f : 0.5f / dd;
            camera_transform_florana.shake = e;
            }
            camera_transform_florana.timer = 0x15;
            camera_transform_florana.timer_2C = 0;
            if (--vars->bounces_left == 0) self->state = 3;
        }
        blob_shadow_add(self, vars->unk_06 == 0 ? 0.7f : 1.1f);
        hurt_something = 0;
        target_count = ball_damage(&self->pos, 0, self, 0, vars->unk_06 == 0 ? 0.8f : 1.1f);
        if (target_count != 0) {
            s32 j;
            for (j = 0; j < target_count; j++) {
                if (collision_sphere_hits[j]->oclass != 0x18C2) {
                    if (collision_sphere_hits[j]->oclass == 0) {
                        if (hero.air_frames != 0 && hero.ground_clearance > 0.5f) {
                            push = vars->velocity;
                            vec_scale(&push, &push, 3.0f);
                            push.w = 5627.9248f;
                            self->unk_98 = self->unk_24->f10;
                            damage_info_fill(&scratch, self, 1, challenge_mode_active() != 0 ? challenge_mode_damage_by_level[level_current] : 1.0f, &push);
                        } else if (hero.state != 0x91 && hero.health != 0) {
                            if (hero.invulnerable_frames == 0) {
                                self->unk_98 = 0;
                                damage_info_fill_unpushed(&scratch, self, 8,
                                                  challenge_mode_active() != 0 ? challenge_mode_damage_by_level[level_current_sda] : 1.0f);
                                hurt_something = 1;
                            } else {
                                hero.invulnerable_frames = 0;
                                self->unk_98 = 0;
                                damage_info_fill_unpushed(&scratch, self, 8, 0.0f);
                                hurt_something = 1;
                            }
                        }
                    } else {
                        push = vars->velocity;
                        vec_scale(&push, &push, 3.0f);
                        push.w = 5627.9248f;
                        self->unk_98 = self->unk_24->f10;
                        damage_info_fill(&scratch, self, 0x10000, challenge_mode_active() != 0 ? challenge_mode_damage_by_level[level_current] : 1.0f, &push);
                        hurt_something = 1;
                    }
                    scratch.i.unk_19 = 1;
                    scratch.i.unk_1A = self->unk_AA;
                    scratch.i.unk_18 = 0;
                    damage_queue(collision_sphere_hits[j], &scratch);
                }
            }
        }
        if (hurt_something != 0) {
            if (collision_hit_moby[0] != hero.body_moby || hero.invulnerable_frames == 0) {
                moby_play_sound(2, 0, self);
            }
        }
        if ((vars->unk_06 == 0 && self->pos.y < 248.0f) || self->pos.z <= 22.0f) {
            self->state = 4;
            if (vars->sound_slot != -1) {
                struct SoundSlot *e = (struct SoundSlot *)(sound_slots_base + (vars->sound_slot << 7));
                if (e->owner == self && e->state != 0) sound_stop(vars->sound_slot);
            }
            vars->sound_slot = -1;
            self->unk_98 = self->unk_24->f10;
        }
        break;
    case 3:
        old_position = self->pos;
        vars->velocity.z -= vars->gravity;
        vec_add_ab(&self->pos, &self->pos, &vars->velocity);
        self->angle = angle_add(self->angle, vars->spin_speed);
        if (vars->unk_06 == 1) self->unk_F8 = 2.3561945f;
        if (self->pos.x < 2.0f || self->pos.x > 1021.0f || self->pos.y < 2.0f || self->pos.y > 1021.0f
            || self->pos.z < 2.0f || self->pos.z > 1021.0f) {
            self->state = 5;
        }
        if (sound_slot_active_for_moby(self, vars->sound_slot) == 0) vars->sound_slot = moby_play_sound(1, 4, self);
        if (timer_tick_short(&vars->collision_delay) != 0
            && (coll_line(&old_position, &self->pos, 2, self, 0) != 0
                || coll_sphere_push(&self->pos, 2, self, vars->radius) != 0)) {
            vu0_v4 *contact;
            f32 flame_size;
            struct Particle *effect;
            if (vars->variant != 0) {
                if (collision_hit_moby[0] != 0 && collision_hit_moby[0]->oclass == 0x18C2) {
                    self->pos.z += 0.2f;
                } else {
                    vec_reflect(&vars->velocity, &vars->velocity, &collision_output[4]);
                    vars->spin_speed = vec_length(&vars->velocity);
                    if (vars->velocity.z > 0.0f) vars->velocity.z = 0.0f;
                }
            } else {
                vec_reflect(&vars->velocity, &vars->velocity, &collision_output[4]);
                vars->velocity.z *= 0.15999997f;
                vars->velocity.y *= 1.18f;
                vars->velocity.x = 0.0f;
                vars->spin_speed = vec_length(&vars->velocity) * 0.52f;
                if (vars->velocity.y < -0.120000005f) vars->velocity.y = -0.18f;
                if (vars->spin_speed > 1.32f) vars->spin_speed = 1.32f;
            }
            contact = &collision_output[2];
            scratch.v[0] = *contact;
            vec_jitter(&scratch.v[0], 0.2f);
            *(vu0_q *)&temp_vec = 0;
            temp_vec.z = rand_range(0.05f, 0.5f) * 0.020000001f;
            scratch.v[1] = temp_vec;
            flame_size = rand_range(0.7f, 1.0f) * 210000.0f;
            effect = particle_spawn_flame(&scratch.v[0], &scratch.v[1], (rand_int(35, 60) * 5 + 2) / 6, 0x128090A0,
                                   rand_below(2) != 0 ? 1 : -1, 0x32, 0, flame_size, flame_size, 0.0f, 0);
            if (effect != 0) {
                effect->texture = particle_type_textures[23][0];
                effect->blend = 0x44;
            }
            if (vars->variant != 0) self->pos.z = contact->z + 0.98f;
        }
        blob_shadow_add(self, vars->unk_06 == 0 ? 0.7f : 1.1f);
        hurt_something = 0;
        target_count = ball_damage(&self->pos, 0, self, 0, vars->unk_06 == 0 ? 0.8f : 1.1f);
        if (target_count != 0) {
            s32 j;
            for (j = 0; j < target_count; j++) {
                if (collision_sphere_hits[j]->oclass != 0x18C2) {
                    if (collision_sphere_hits[j]->oclass == 0) {
                        if (hero.air_frames != 0 && hero.ground_clearance > 0.5f) {
                            push = vars->velocity;
                            vec_scale(&push, &push, 3.0f);
                            push.w = 5627.9248f;
                            self->unk_98 = self->unk_24->f10;
                            damage_info_fill(&scratch, self, 1, challenge_mode_active() != 0 ? challenge_mode_damage_by_level[level_current] : 1.0f, &push);
                        } else if (hero.state != 0x91 && hero.health != 0) {
                            if (hero.invulnerable_frames == 0) {
                                self->unk_98 = 0;
                                damage_info_fill_unpushed(&scratch, self, 8,
                                                  challenge_mode_active() != 0 ? challenge_mode_damage_by_level[level_current_sda] : 1.0f);
                                hurt_something = 1;
                            } else {
                                hero.invulnerable_frames = 0;
                                self->unk_98 = 0;
                                damage_info_fill_unpushed(&scratch, self, 8, 0.0f);
                                hurt_something = 1;
                            }
                        }
                    } else {
                        push = vars->velocity;
                        vec_scale(&push, &push, 3.0f);
                        push.w = 5627.9248f;
                        self->unk_98 = self->unk_24->f10;
                        damage_info_fill(&scratch, self, 0x10000, challenge_mode_active() != 0 ? challenge_mode_damage_by_level[level_current] : 1.0f, &push);
                        hurt_something = 1;
                    }
                    scratch.i.unk_19 = 1;
                    scratch.i.unk_1A = self->unk_AA;
                    scratch.i.unk_18 = 0;
                    damage_queue(collision_sphere_hits[j], &scratch);
                }
            }
        }
        if (hurt_something != 0) {
            if ((s32)collision_hit_moby[0] != (s32)hero.body_moby || hero.invulnerable_frames == 0) {
                moby_play_sound(2, 0, self);
            }
        }
        if ((vars->unk_06 == 0 && self->pos.y < 248.0f) || (ground_z = raycast_down_height_front(&self->pos, 0, 0, 0.5f), self->pos.z + 20.0f < ground_z)
            || self->pos.z <= 22.0f) {
            self->state = 4;
            if (vars->sound_slot != -1) {
                struct SoundSlot *e = (struct SoundSlot *)(sound_slots_base + (vars->sound_slot << 7));
                if (e->owner == self && e->state != 0) sound_stop(vars->sound_slot);
            }
            vars->sound_slot = -1;
            self->unk_98 = self->unk_24->f10;
        }
        break;
    case 4:
        old_position = self->pos;
        vars->velocity.z -= vars->gravity;
        vec_add_ab(&self->pos, &self->pos, &vars->velocity);
        self->angle = angle_add(self->angle, vars->spin_speed);
        if (vars->unk_06 == 1) self->unk_F8 = 2.3561945f;
        coll_flags = self->pos.z <= 22.0f ? 0xB20 : 0;
        if (timer_tick_short(&vars->collision_delay) != 0
            && (coll_line(&old_position, &self->pos, coll_flags, self, 0) != 0
                || coll_sphere_push(&self->pos, coll_flags, self, vars->radius) != 0)) {
            f32 flame_size;
            struct Particle *effect;
            vec_reflect(&vars->velocity, &vars->velocity, &collision_output[4]);
            vars->velocity.x *= 0.88f;
            vars->velocity.y *= 0.88f;
            scratch.v[0] = collision_output[2];
            vec_jitter(&scratch.v[0], 0.2f);
            *(vu0_q *)&temp_vec = 0;
            temp_vec.z = rand_range(0.05f, 0.5f) * 0.020000001f;
            scratch.v[1] = temp_vec;
            flame_size = rand_range(0.3f, 1.0f) * 210000.0f;
            effect = particle_spawn_flame(&scratch.v[0], &scratch.v[1], (rand_int(35, 60) * 5 + 2) / 6, 0x128090A0,
                                   rand_below(2) == 0 ? -1 : 1, 0x10, 0, flame_size, flame_size, 0.0f, 0);
            if (effect != 0) {
                effect->texture = particle_type_textures[23][0];
                effect->blend = 0x44;
            }
            moby_play_sound(0, 0, self);
        }
        if (vars->splashed == 0) {
            if (self->pos.z < 21.0f) {
                effect = fx_ring_spawn_level(&self->pos, 9, vars->unk_06 == 1 ? 2.5f : 2.0f, 1.1f);
                if (effect != 0) moby_set_colour(effect, 0x7F, 0x30, 0x1F);
                for (k = 0; k < 20; k++) {
                    f32 angle = rand_angle();
                    f32 dd = rand_range(0.0f, 0.060000002f);
                    struct Particle *r;
                    scratch.v[0].x = fast_cos(angle) * dd;
                    scratch.v[0].y = fast_sin(angle) * dd;
                    scratch.v[0].z = rand_range(0.060000002f, 0.16000001f);
                    r = particle_spawn_falling(&self->pos, &scratch.v[0], rand_below(2), rand_int(90, 120));
                    if (r != 0) r->texture = particle_type_textures[91][0];
                }
                vars->splashed = 1;
            }
        }
        if (timer_tick(&vars->remove_timer) != 0 || self->pos.z < 17.0f || self->pos.x < 2.0f || self->pos.x > 1021.0f
            || self->pos.y < 2.0f || self->pos.y > 1021.0f || self->pos.z < 2.0f || self->pos.z > 1021.0f) {
            self->state = 5;
        }
        break;
    case 5:
        moby_remove(self);
        break;
    }
}
/* localdecomp:end func_L02_003A0EE8 */

/* localdecomp:start func_L02_003A2320 */
typedef struct P_3A2320 {
    /* 0x00 */ u8 pad0[8];
    /* 0x08 */ float gravity;
    /* 0x0C */ u8 padC[0x14];
    /* 0x20 */ s32 remove_timer;
    /* 0x24 */ float radius;
    /* 0x28 */ float spin_speed;
    /* 0x2C */ s16 collision_delay;
    /* 0x2E */ s16 bounces_left;
} P_3A2320;
extern float rand_range(float a, float b);

/* Initialises a hazard still in state 0: random spin speed, radius, gravity, 50 frames without
   collision, 7 bounces, a 100-frame removal timer, then state 1. */
void florana_flame_hazard_init(struct Moby *moby) {
    P_3A2320 *pvars;
    if (moby->state == 0) {
        pvars = moby->pvar;
        pvars->spin_speed = rand_range(0.031415928f, 0.12566371f);
        pvars->remove_timer = 100;
        pvars->radius = 0.65f;
        pvars->collision_delay = 0x32;
        pvars->gravity = 0.00392f;
        pvars->bounces_left = 7;
        moby->state = 1;
        moby->mode_flags |= 0x808;
    }
}
/* localdecomp:end func_L02_003A2320 */

/* localdecomp:start func_L02_003A23C8 */
typedef struct P_3A23C8 {
    /* 0x00 */ u8 pad0[4];
    /* 0x04 */ u8 variant;
    /* 0x05 */ u8 pad5;
    /* 0x06 */ s16 variant2;
    /* 0x08 */ float gravity;
    /* 0x0C */ u8 padC[0x14];
    /* 0x20 */ s32 remove_timer;
    /* 0x24 */ float radius;
    /* 0x28 */ float spin_speed;
    /* 0x2C */ s16 collision_delay;
    /* 0x2E */ s16 bounces_left;
} P_3A23C8;
typedef struct O_3A23C8 {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ vu0_v4 position;
    /* 0x20 */ u8 unk_20;
    /* 0x21 */ u8 pad21[0xB];
    /* 0x2C */ float unk_2C;
    /* 0x30 */ u8 unk_30;
    /* 0x31 */ u8 unk_31;
    /* 0x32 */ s16 unk_32;
    /* 0x34 */ u8 pad34[0x34];
    /* 0x68 */ P_3A23C8 *pvars;
} O_3A23C8;
extern struct Moby *moby_spawn(int a, int b);
extern void moby_update_bounds(O_3A23C8 *o);

/* Spawns a hazard (class 0x1976) already in state 2 at one of three fixed points. arg1 picks
   which of two sets of points and, when 1, a larger version (radius 0.98, scale x 1.5). */
void florana_flame_hazard_spawn(int spot, int variant) {
    struct Moby *moby;
    P_3A23C8 *pvars;
    vu0_v4 position;
    moby = moby_spawn(0x1976, 0x80);
    if (moby != 0) {
        pvars = moby->pvar;
        pvars->spin_speed = rand_range(0.031415928f, 0.12566371f);
        pvars->remove_timer = 100;
        pvars->radius = (variant == 0) ? 0.65f : 0.98f;
        pvars->collision_delay = 0x32;
        pvars->bounces_left = 7;
        pvars->gravity = 0.00392f;
        pvars->variant = variant;
        pvars->variant2 = variant;
        if (variant == 1) moby->scale *= 1.5f;
        moby->update_dist = 0xFF;
        moby->draw_dist = 0xFF;
        moby->state = 2;
        moby->in_view = 1;
        switch (spot) {
        case 0:
            if (variant == 0) { position.x = 139.304f; position.y = 288.992f; position.z = 42.556f; position.w = 0; }
            else { position.x = 225.54f; position.y = 211.71f; position.z = 54.05f; position.w = 0; }
            break;
        case 1:
            if (variant == 0) { position.x = 141.0f; position.y = 289.023f; position.z = 42.592f; position.w = 0; }
            else { position.x = 223.19f; position.y = 213.85f; position.z = 54.05f; position.w = 0; }
            break;
        case 2:
            if (variant == 0) { position.x = 142.685f; position.y = 288.919f; position.z = 42.61f; position.w = 0; }
            else { position.x = 221.01f; position.y = 215.79f; position.z = 54.05f; position.w = 0; }
            break;
        }
        moby->position = position;
        moby_update_bounds(moby);
    }
}
/* localdecomp:end func_L02_003A23C8 */

/* localdecomp:start func_L02_003A2620 */
typedef struct FloranaFlameSpawnerVars {
    u16 period;
    s16 timer;
    s16 last_spot;
    s16 variant;
    u8 pad[4];
    s32 shape_group;
} FloranaFlameSpawnerVars;
extern void florana_flame_spawner_init(struct Moby *arg0);
extern int point_in_shape_group(void *a, int b);
extern int timer_tick_short(void *a);
extern int rand_below(int a);
extern void florana_flame_hazard_spawn(int a, int b);

typedef struct {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ s16 unk_04;
} FloranaFlameSpawnerInitVars;


/* Update of the hazard spawner: while the hero is inside its shape group, each time its timer
   runs out it spawns a hazard at one of three points, never the same point twice running. */
void florana_flame_spawner_update(struct Moby *moby) {
    FloranaFlameSpawnerVars *spawner;
    int spot;
    int state;
    florana_flame_spawner_init(moby);
    spawner = moby->pvar;
    state = moby->state;
    if (state != 2) {
        if (state < 3) {
            if (state == 1) {
                if (spawner->shape_group != -1) {
                    if (point_in_shape_group(hero_position, spawner->shape_group) != 0) {
                        moby->state = 2;
                    }
                }
            }
        }
    } else {
        if (point_in_shape_group(hero_position, spawner->shape_group) == 0) {
            moby->state = 1;
        } else if (timer_tick_short(&spawner->timer) != 0) {
            do {
                spot = rand_below(3);
            } while (spot == spawner->last_spot);
            florana_flame_hazard_spawn(spot, spawner->variant);
            spawner->timer = spawner->period;
            spawner->last_spot = spot;
        }
    }
}
/* localdecomp:end func_L02_003A2620 */

/* localdecomp:start func_L02_003A2708 */
/* Initialises the hazard spawner on its first frame: clears the last spawn point (-1) and moves
   to state 1. */
void florana_flame_spawner_init(struct Moby *moby) {
    if ((moby->state) == 0) {
        ((FloranaFlameSpawnerInitVars *)moby->pvar)->unk_04 = -1;
        moby->state = 1U;
    }
}
/* localdecomp:end func_L02_003A2708 */

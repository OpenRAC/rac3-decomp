#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_02.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_02.h"
#include "names/levels/shared.h"
#include "names/variants/levels/02_florana/gameplay/florana_flame_hazard_update.h"

/* localdecomp:start func_L02_003A0EE8 */
#include "vu0.h"
extern s32 level_current;
__asm__(".extern D_001D545C, 16");

typedef int u128_t __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3A0EE8;
typedef struct {
    s32 shape_group;
    u8 variant;
    u8 splashed;
    s16 f6;
    f32 gravity;
    s32 sound_slot;
    V4_3A0EE8 velocity;
    s32 remove_timer;
    f32 radius;
    f32 spin_speed;
    s16 collision_delay;
    s16 bounces_left;
} FloranaFlameVars;
typedef struct FloranaFlame {
    u8 pad0[0x10];
    V4_3A0EE8 pos;
    u8 state;
    u8 pad21[3];
    struct { u8 pad[0x10]; s32 f10; } *f24;
    u8 pad28[0x40];
    FloranaFlameVars *vars;
    u8 pad6C[0x2C];
    s32 f98;
    u8 pad9C[0xE];
    u16 fAA;
    u8 padAC[0x44];
    f32 fF0;
    u8 padF4[4];
    f32 fF8;
} FloranaFlame;
typedef struct { u8 pad0[0x18]; u8 f18; u8 f19; u16 f1A; u8 pad1C[4]; } DamageInfo;
typedef struct {
    u8 pad0[0x1DC]; s16 f1DC; u8 pad1DE[0x15E]; f32 f33C; u8 pad340[0x2E]; s16 f36E;
    u8 pad370[0x2250]; s32 f25C0; s32 f25C4; u8 pad25C8[0x288]; s32 f2850;
} HeroFlameFields;
typedef struct { u8 pad[0x20]; f32 f20; u8 pad24[4]; s32 f28; s32 f2C; } CameraShake;
typedef struct { u8 pad[0xAA]; s16 fAA; } HitMoby;
typedef union { V4_3A0EE8 v[2]; DamageInfo i; } A_3A0EE8;

struct O_3A2320;
extern void florana_flame_hazard_init(struct O_3A2320 *);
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
extern u8 *particle_spawn_flame(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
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
extern u8 *particle_spawn_falling(void *, void *, s32, s32);
extern s32 timer_tick(void *);
extern void moby_remove(void *);

extern u8 hero_position[];
extern u8 sound_slots_base[];
extern HeroFlameFields hero;
extern V4_3A0EE8 collision_output[];
extern CameraShake camera_transform_florana;
extern HitMoby *collision_hit_moby[];
extern HitMoby *collision_sphere_hits[];
extern f32 challenge_mode_damage_by_level[];
extern u8 *particle_type_textures[];
extern s32 level_current_sda;

/* Update of the Florana hazard (class 0x1976) that falls, bounces and throws flames. State 1
   waits for the hero to enter its shape group, state 2 flies and counts down its bounces, state
   3 carries on after them, state 4 falls away (splashing once below height 21) and state 5
   removes it. In states 2 and 3 it damages what it touches. */
void florana_flame_hazard_update(FloranaFlame *self) {
    FloranaFlameVars *vars;
    V4_3A0EE8 old_position;
    A_3A0EE8 scratch;
    V4_3A0EE8 temp_vec;
    V4_3A0EE8 push;
    u8 *effect;
    f32 flame_size;
    f32 ground_z;
    s32 i;
    s32 target_count;
    s32 hurt_something;
    s32 coll_flags;
    s32 flame_count;
    s32 k;

    florana_flame_hazard_init((struct O_3A2320 *)self);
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
        self->fF0 = angle_add(self->fF0, vars->spin_speed);
        if (vars->f6 == 1) self->fF8 = 2.3561945f;
        if (self->pos.x < 2.0f || self->pos.x > 1021.0f || self->pos.y < 2.0f || self->pos.y > 1021.0f
            || self->pos.z < 2.0f || self->pos.z > 1021.0f) {
            self->state = 5;
        }
        if (timer_tick_short(&vars->collision_delay) != 0
            && (coll_line(&old_position, &self->pos, 2, self, 0) != 0
                || coll_sphere_push(&self->pos, 2, self, vars->radius) != 0)) {
            V4_3A0EE8 *contact;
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
                u8 *effect;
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
                    effect[2] = particle_type_textures[23][0];
                    effect[3] = 0x44;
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
            camera_transform_florana.f20 = e;
            }
            camera_transform_florana.f28 = 0x15;
            camera_transform_florana.f2C = 0;
            if (--vars->bounces_left == 0) self->state = 3;
        }
        blob_shadow_add(self, vars->f6 == 0 ? 0.7f : 1.1f);
        hurt_something = 0;
        target_count = ball_damage(&self->pos, 0, self, 0, vars->f6 == 0 ? 0.8f : 1.1f);
        if (target_count != 0) {
            s32 j;
            for (j = 0; j < target_count; j++) {
                if (collision_sphere_hits[j]->fAA != 0x18C2) {
                    if (collision_sphere_hits[j]->fAA == 0) {
                        if (hero.f36E != 0 && hero.f33C > 0.5f) {
                            push = vars->velocity;
                            vec_scale(&push, &push, 3.0f);
                            push.w = 5627.9248f;
                            self->f98 = self->f24->f10;
                            damage_info_fill(&scratch, self, 1, challenge_mode_active() != 0 ? challenge_mode_damage_by_level[level_current] : 1.0f, &push);
                        } else if (hero.f25C4 != 0x91 && hero.f2850 != 0) {
                            if (hero.f1DC == 0) {
                                self->f98 = 0;
                                damage_info_fill_unpushed(&scratch, self, 8,
                                                  challenge_mode_active() != 0 ? challenge_mode_damage_by_level[level_current_sda] : 1.0f);
                                hurt_something = 1;
                            } else {
                                hero.f1DC = 0;
                                self->f98 = 0;
                                damage_info_fill_unpushed(&scratch, self, 8, 0.0f);
                                hurt_something = 1;
                            }
                        }
                    } else {
                        push = vars->velocity;
                        vec_scale(&push, &push, 3.0f);
                        push.w = 5627.9248f;
                        self->f98 = self->f24->f10;
                        damage_info_fill(&scratch, self, 0x10000, challenge_mode_active() != 0 ? challenge_mode_damage_by_level[level_current] : 1.0f, &push);
                        hurt_something = 1;
                    }
                    scratch.i.f19 = 1;
                    scratch.i.f1A = self->fAA;
                    scratch.i.f18 = 0;
                    damage_queue(collision_sphere_hits[j], &scratch);
                }
            }
        }
        if (hurt_something != 0) {
            if ((s32)collision_hit_moby[0] != hero.f25C0 || hero.f1DC == 0) {
                moby_play_sound(2, 0, self);
            }
        }
        if ((vars->f6 == 0 && self->pos.y < 248.0f) || self->pos.z <= 22.0f) {
            self->state = 4;
            if (vars->sound_slot != -1) {
                u8 *e = sound_slots_base + (vars->sound_slot << 7);
                if (*(void **)(e + 0xDC) == self && e[0xD0] != 0) sound_stop(vars->sound_slot);
            }
            vars->sound_slot = -1;
            self->f98 = self->f24->f10;
        }
        break;
    case 3:
        old_position = self->pos;
        vars->velocity.z -= vars->gravity;
        vec_add_ab(&self->pos, &self->pos, &vars->velocity);
        self->fF0 = angle_add(self->fF0, vars->spin_speed);
        if (vars->f6 == 1) self->fF8 = 2.3561945f;
        if (self->pos.x < 2.0f || self->pos.x > 1021.0f || self->pos.y < 2.0f || self->pos.y > 1021.0f
            || self->pos.z < 2.0f || self->pos.z > 1021.0f) {
            self->state = 5;
        }
        if (sound_slot_active_for_moby(self, vars->sound_slot) == 0) vars->sound_slot = moby_play_sound(1, 4, self);
        if (timer_tick_short(&vars->collision_delay) != 0
            && (coll_line(&old_position, &self->pos, 2, self, 0) != 0
                || coll_sphere_push(&self->pos, 2, self, vars->radius) != 0)) {
            V4_3A0EE8 *contact;
            f32 flame_size;
            u8 *effect;
            if (vars->variant != 0) {
                if (collision_hit_moby[0] != 0 && collision_hit_moby[0]->fAA == 0x18C2) {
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
            *(u128_t *)&temp_vec = 0;
            temp_vec.z = rand_range(0.05f, 0.5f) * 0.020000001f;
            scratch.v[1] = temp_vec;
            flame_size = rand_range(0.7f, 1.0f) * 210000.0f;
            effect = particle_spawn_flame(&scratch.v[0], &scratch.v[1], (rand_int(35, 60) * 5 + 2) / 6, 0x128090A0,
                                   rand_below(2) != 0 ? 1 : -1, 0x32, 0, flame_size, flame_size, 0.0f, 0);
            if (effect != 0) {
                effect[2] = particle_type_textures[23][0];
                effect[3] = 0x44;
            }
            if (vars->variant != 0) self->pos.z = contact->z + 0.98f;
        }
        blob_shadow_add(self, vars->f6 == 0 ? 0.7f : 1.1f);
        hurt_something = 0;
        target_count = ball_damage(&self->pos, 0, self, 0, vars->f6 == 0 ? 0.8f : 1.1f);
        if (target_count != 0) {
            s32 j;
            for (j = 0; j < target_count; j++) {
                if (collision_sphere_hits[j]->fAA != 0x18C2) {
                    if (collision_sphere_hits[j]->fAA == 0) {
                        if (hero.f36E != 0 && hero.f33C > 0.5f) {
                            push = vars->velocity;
                            vec_scale(&push, &push, 3.0f);
                            push.w = 5627.9248f;
                            self->f98 = self->f24->f10;
                            damage_info_fill(&scratch, self, 1, challenge_mode_active() != 0 ? challenge_mode_damage_by_level[level_current] : 1.0f, &push);
                        } else if (hero.f25C4 != 0x91 && hero.f2850 != 0) {
                            if (hero.f1DC == 0) {
                                self->f98 = 0;
                                damage_info_fill_unpushed(&scratch, self, 8,
                                                  challenge_mode_active() != 0 ? challenge_mode_damage_by_level[level_current_sda] : 1.0f);
                                hurt_something = 1;
                            } else {
                                hero.f1DC = 0;
                                self->f98 = 0;
                                damage_info_fill_unpushed(&scratch, self, 8, 0.0f);
                                hurt_something = 1;
                            }
                        }
                    } else {
                        push = vars->velocity;
                        vec_scale(&push, &push, 3.0f);
                        push.w = 5627.9248f;
                        self->f98 = self->f24->f10;
                        damage_info_fill(&scratch, self, 0x10000, challenge_mode_active() != 0 ? challenge_mode_damage_by_level[level_current] : 1.0f, &push);
                        hurt_something = 1;
                    }
                    scratch.i.f19 = 1;
                    scratch.i.f1A = self->fAA;
                    scratch.i.f18 = 0;
                    damage_queue(collision_sphere_hits[j], &scratch);
                }
            }
        }
        if (hurt_something != 0) {
            if ((s32)collision_hit_moby[0] != hero.f25C0 || hero.f1DC == 0) {
                moby_play_sound(2, 0, self);
            }
        }
        if ((vars->f6 == 0 && self->pos.y < 248.0f) || (ground_z = raycast_down_height_front(&self->pos, 0, 0, 0.5f), self->pos.z + 20.0f < ground_z)
            || self->pos.z <= 22.0f) {
            self->state = 4;
            if (vars->sound_slot != -1) {
                u8 *e = sound_slots_base + (vars->sound_slot << 7);
                if (*(void **)(e + 0xDC) == self && e[0xD0] != 0) sound_stop(vars->sound_slot);
            }
            vars->sound_slot = -1;
            self->f98 = self->f24->f10;
        }
        break;
    case 4:
        old_position = self->pos;
        vars->velocity.z -= vars->gravity;
        vec_add_ab(&self->pos, &self->pos, &vars->velocity);
        self->fF0 = angle_add(self->fF0, vars->spin_speed);
        if (vars->f6 == 1) self->fF8 = 2.3561945f;
        coll_flags = self->pos.z <= 22.0f ? 0xB20 : 0;
        if (timer_tick_short(&vars->collision_delay) != 0
            && (coll_line(&old_position, &self->pos, coll_flags, self, 0) != 0
                || coll_sphere_push(&self->pos, coll_flags, self, vars->radius) != 0)) {
            f32 flame_size;
            u8 *effect;
            vec_reflect(&vars->velocity, &vars->velocity, &collision_output[4]);
            vars->velocity.x *= 0.88f;
            vars->velocity.y *= 0.88f;
            scratch.v[0] = collision_output[2];
            vec_jitter(&scratch.v[0], 0.2f);
            *(u128_t *)&temp_vec = 0;
            temp_vec.z = rand_range(0.05f, 0.5f) * 0.020000001f;
            scratch.v[1] = temp_vec;
            flame_size = rand_range(0.3f, 1.0f) * 210000.0f;
            effect = particle_spawn_flame(&scratch.v[0], &scratch.v[1], (rand_int(35, 60) * 5 + 2) / 6, 0x128090A0,
                                   rand_below(2) == 0 ? -1 : 1, 0x10, 0, flame_size, flame_size, 0.0f, 0);
            if (effect != 0) {
                effect[2] = particle_type_textures[23][0];
                effect[3] = 0x44;
            }
            moby_play_sound(0, 0, self);
        }
        if (vars->splashed == 0) {
            if (self->pos.z < 21.0f) {
                effect = fx_ring_spawn_level(&self->pos, 9, vars->f6 == 1 ? 2.5f : 2.0f, 1.1f);
                if (effect != 0) moby_set_colour(effect, 0x7F, 0x30, 0x1F);
                for (k = 0; k < 20; k++) {
                    f32 angle = rand_angle();
                    f32 dd = rand_range(0.0f, 0.060000002f);
                    u8 *r;
                    scratch.v[0].x = fast_cos(angle) * dd;
                    scratch.v[0].y = fast_sin(angle) * dd;
                    scratch.v[0].z = rand_range(0.060000002f, 0.16000001f);
                    r = particle_spawn_falling(&self->pos, &scratch.v[0], rand_below(2), rand_int(90, 120));
                    if (r != 0) r[2] = particle_type_textures[91][0];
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
    u8 pad0[8]; float gravity; u8 padC[0x14];
    s32 remove_timer; float radius; float spin_speed; s16 collision_delay; s16 bounces_left;
} P_3A2320;
typedef struct O_3A2320 {
    u8 pad0[0x20]; u8 f20; u8 pad21[0x13]; u16 f34; u8 pad36[0x32]; P_3A2320 *p;
} O_3A2320;
extern float rand_range(float a, float b);

/* Initialises a hazard still in state 0: random spin speed, radius, gravity, 50 frames without
   collision, 7 bounces, a 100-frame removal timer, then state 1. */
void florana_flame_hazard_init(O_3A2320 *moby) {
    P_3A2320 *pvars;
    if (moby->f20 == 0) {
        pvars = moby->p;
        pvars->spin_speed = rand_range(0.031415928f, 0.12566371f);
        pvars->remove_timer = 100;
        pvars->radius = 0.65f;
        pvars->collision_delay = 0x32;
        pvars->gravity = 0.00392f;
        pvars->bounces_left = 7;
        moby->f20 = 1;
        moby->f34 |= 0x808;
    }
}
/* localdecomp:end func_L02_003A2320 */

/* localdecomp:start func_L02_003A23C8 */
typedef struct V4_3A23C8 { float x, y, z, w; } __attribute__((aligned(16))) V4_3A23C8;
typedef struct P_3A23C8 {
    u8 pad0[4]; u8 variant; u8 pad5; s16 f6; float gravity; u8 padC[0x14];
    s32 remove_timer; float radius; float spin_speed; s16 collision_delay; s16 bounces_left;
} P_3A23C8;
typedef struct O_3A23C8 {
    u8 pad0[0x10]; V4_3A23C8 v; u8 f20; u8 pad21[0xB]; float f2C; u8 f30; u8 f31; s16 f32;
    u8 pad34[0x34]; P_3A23C8 *p;
} O_3A23C8;
extern O_3A23C8 *moby_spawn(int a, int b);
extern float rand_range(float a, float b);
extern void moby_update_bounds(O_3A23C8 *o);

/* Spawns a hazard (class 0x1976) already in state 2 at one of three fixed points. arg1 picks
   which of two sets of points and, when 1, a larger version (radius 0.98, scale x 1.5). */
void florana_flame_hazard_spawn(int spot, int variant) {
    O_3A23C8 *moby;
    P_3A23C8 *pvars;
    V4_3A23C8 position;
    moby = moby_spawn(0x1976, 0x80);
    if (moby != 0) {
        pvars = moby->p;
        pvars->spin_speed = rand_range(0.031415928f, 0.12566371f);
        pvars->remove_timer = 100;
        pvars->radius = (variant == 0) ? 0.65f : 0.98f;
        pvars->collision_delay = 0x32;
        pvars->bounces_left = 7;
        pvars->gravity = 0.00392f;
        pvars->variant = variant;
        pvars->f6 = variant;
        if (variant == 1) moby->f2C *= 1.5f;
        moby->f30 = 0xFF;
        moby->f32 = 0xFF;
        moby->f20 = 2;
        moby->f31 = 1;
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
        moby->v = position;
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
typedef struct FloranaFlameSpawner {
    u8 pad[0x20];
    u8 state;
    u8 pad2[0x47];
    FloranaFlameSpawnerVars *p;
} FloranaFlameSpawner;
extern u8 hero_position[];
extern void florana_flame_spawner_init(void *arg0);
extern int point_in_shape_group(void *a, int b);
extern int timer_tick_short(void *a);
extern int rand_below(int a);
extern void florana_flame_hazard_spawn(int a, int b);

/* Update of the hazard spawner: while the hero is inside its shape group, each time its timer
   runs out it spawns a hazard at one of three points, never the same point twice running. */
void florana_flame_spawner_update(FloranaFlameSpawner *moby) {
    FloranaFlameSpawnerVars *spawner;
    int spot;
    int state;
    florana_flame_spawner_init(moby);
    spawner = moby->p;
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
void florana_flame_spawner_init(void *moby) {
    if ((*(u8 *)((u8 *)moby + 0x20)) == 0) {
        *(s16 *)((u8 *)((*(void **)((u8 *)moby + 0x68))) + 4) = -1;
        *(u8 *)((u8 *)moby + 0x20) = 1U;
    }
}
/* localdecomp:end func_L02_003A2708 */

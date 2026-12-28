#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_02.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "common.h"
#include "structs/moby.h"
#include "structs/florana_records.h"
#include "structs/sound.h"
#include "structs/globals_camera.h"
#include "structs/gameplay_types.h"
#include "structs/particle.h"

/* localdecomp:start func_L02_0039F148 */
#include "vu0.h"
extern s32 level_current_us;
__asm__(".extern D_001D545C, 16");

typedef struct {
    s32 zone;
    u8 variant;
    u8 splashed;
    s16 unk_06;
    f32 gravity;
    s32 sound_slot;
    vu0_v4 v;
    s32 remove_timer;
    f32 radius;
    f32 angle;
    s16 collision_delay;
    s16 timer;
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

struct O_3A2320;
extern void florana_flame_hazard_init_us(struct O_3A2320 *);
extern s32 point_in_shape_group(void *, s32);
extern f32 angle_add_us(f32, f32);
extern s32 timer_tick_short_us(void *);
extern s32 coll_line_us(void *, void *, s32, void *, s32);
extern s32 coll_sphere_push(void *, s32, void *, f32);
extern void vec_reflect(void *, void *, void *);
extern f32 vec_length_us(void *);
extern f32 rand_range_us(f32, f32);
extern f32 rand_range_signed_us(f32, f32);
extern s32 rand_int_us(s32, s32);
extern s32 rand_below_us(s32);
extern struct Particle *particle_spawn_flame(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
extern s32 moby_play_sound_us(s32, s32, void *);
extern f32 vec_distance_us(void *, void *);
extern void blob_shadow_add(void *, f32);
extern s32 ball_damage_us(void *, s32, void *, s32, f32);
extern void vec_scale_us(void *, void *, f32);
extern s32 challenge_mode_active(void);
extern void damage_info_fill(void *, void *, s32, f32, void *);
extern void damage_info_fill_unpushed(void *, void *, s32, f32);
extern void damage_queue(void *, void *);
extern f32 raycast_down_height_us(void *, s32, s32, f32);
extern void sound_stop_us(s32);
extern s32 sound_slot_active_for_moby(void *, s32);
extern void vec_jitter_us(void *, f32);
extern void *fx_ring_spawn_level(void *, s32, f32, f32);
extern void moby_set_colour(void *, s32, s32, s32);
extern f32 rand_angle_us(void);
extern f32 fast_cos_us(f32);
extern f32 fast_sin_us(f32);
extern struct Particle *particle_spawn_falling_us(void *, void *, s32, s32);
extern s32 timer_tick_us(void *);
extern void moby_remove_us(void *);

extern u8 hero_position_us[];
extern u8 sound_slots_base_us[];
extern struct Hero hero_us;
extern vu0_v4 collision_output_us[];
extern struct CameraTransform camera_transform_florana_us;
extern struct Moby *collision_hit_moby_us[];
extern struct Moby *collision_sphere_hits_us[];
extern f32 challenge_mode_damage_by_level_us[];
extern u8 *particle_type_textures_florana_us[];
extern s32 D_001D545C_sda;

/* Update of the Florana hazard (class 0x1976) that falls, bounces and throws flames. State 1
   waits for the hero to enter its shape group, state 2 flies and counts down its bounces, state 3
   carries on after them, state 4 falls away (splashing once below height 21) and state 5 removes
   it. In states 2 and 3 it damages what it touches. */
void florana_flame_hazard_update_us(FloranaFlame *self) {
    FloranaFlameVars *v;
    vu0_v4 prev;
    FloranaFlameHazardUpdateView a;
    vu0_v4 pos2;
    vu0_v4 tmp;
    struct Particle *rr;
    f32 f;
    f32 d;
    s32 i;
    s32 n;
    s32 hit;
    s32 mode;
    s32 cnt;
    s32 k;

    florana_flame_hazard_init_us((struct O_3A2320 *)self);
    v = self->vars;
    switch (self->state) {
    case 1:
        if (v->zone != -1 && point_in_shape_group(hero_position_us, v->zone) != 0) {
            self->state = 2;
        }
        break;
    case 2:
        prev = self->pos;
        v->v.z -= v->gravity;
        vec_add_ab(&self->pos, &self->pos, &v->v);
        self->angle = angle_add_us(self->angle, v->angle);
        if (v->unk_06 == 1) self->unk_F8 = DEG_TO_RAD(135.0f);
        if (self->pos.x < 2.0f || self->pos.x > 1021.0f || self->pos.y < 2.0f || self->pos.y > 1021.0f
            || self->pos.z < 2.0f || self->pos.z > 1021.0f) {
            self->state = 5;
        }
        if (timer_tick_short_us(&v->collision_delay) != 0
            && (coll_line_us(&prev, &self->pos, 2, self, 0) != 0
                || coll_sphere_push(&self->pos, 2, self, v->radius) != 0)) {
            vu0_v4 *contact;
            if (v->variant != 0) {
                vec_reflect(&v->v, &v->v, &collision_output_us[4]);
                v->angle = vec_length_us(&v->v);
            } else {
                vec_reflect(&v->v, &v->v, &collision_output_us[4]);
                v->v.z *= 0.7f;
                v->v.y *= 1.15f;
                v->v.x = 0.0f;
                v->angle = vec_length_us(&v->v) * 0.6f;
                if (v->v.y < -0.100000001f) v->v.y = -0.150000006f;
                if (v->angle > 1.10000002f) v->angle = 1.10000002f;
            }
            contact = &collision_output_us[2];
            a.v[0] = *contact;
            a.v[0].z += 0.15f;
            cnt = v->timer * 6;
            for (i = 0; i < cnt; i++) {
                f32 f = rand_range_us(0.3f, 0.6f) * 210000.0f;
                struct Particle *rr;
                a.v[1].x = rand_range_signed_us(0.0f, NTSC_FRAME_TIME);
                a.v[1].y = rand_range_signed_us(0.0f, NTSC_FRAME_TIME);
                a.v[1].z = rand_range_us(0.25f, 0.8f) * NTSC_FRAME_TIME;
                pos2 = a.v[0];
                pos2.x += rand_range_signed_us(0.0f, 0.6f);
                pos2.y += rand_range_signed_us(0.0f, 0.6f);
                pos2.z += rand_range_signed_us(0.0f, 0.2f);
                rr = particle_spawn_flame(&pos2, &a.v[1], (rand_int_us(35, 60)), 0x128090A0,
                                       rand_below_us(2) != 0 ? 1 : -1, 0x32, 0, f, f, 0.0f, 0);
                if (rr != 0) {
                    rr->texture = particle_type_textures_florana_us[23][0];
                    rr->blend = 0x44;
                }
                if (v->variant != 0) {
                    self->state = 3;
                    v->v.z = 0.0f;
                    self->pos.z = collision_output_us[2].z + 0.98f;
                    v->gravity = 0.00555555569f;
                }
            }
            moby_play_sound_us(0, 0, self);
            {
            f32 dd = vec_distance_us(&self->pos, hero_position_us);
            f32 e = ((f32)v->timer * dd == 0.0f) ? 1.0f : 0.5f / dd;
            camera_transform_florana_us.shake = e;
            }
            camera_transform_florana_us.timer = 0x19;
            camera_transform_florana_us.timer_2C = 0;
            if (--v->timer == 0) self->state = 3;
        }
        blob_shadow_add(self, v->unk_06 == 0 ? 0.7f : 1.1f);
        hit = 0;
        n = ball_damage_us(&self->pos, 0, self, 0, v->unk_06 == 0 ? 0.8f : 1.1f);
        if (n != 0) {
            s32 j;
            for (j = 0; j < n; j++) {
                if (collision_sphere_hits_us[j]->oclass != 0x18C2) {
                    if (collision_sphere_hits_us[j]->oclass == 0) {
                        if (hero_us.air_frames != 0 && hero_us.ground_clearance > 0.5f) {
                            tmp = v->v;
                            vec_scale_us(&tmp, &tmp, 3.0f);
                            tmp.w = 5627.9248f;
                            self->unk_98 = self->unk_24->f10;
                            damage_info_fill(&a, self, 1, challenge_mode_active() != 0 ? challenge_mode_damage_by_level_us[level_current_us] : 1.0f, &tmp);
                        } else if (hero_us.state != 0x91 && hero_us.health != 0) {
                            if (hero_us.invulnerable_frames == 0) {
                                self->unk_98 = 0;
                                damage_info_fill_unpushed(&a, self, 8,
                                                  challenge_mode_active() != 0 ? challenge_mode_damage_by_level_us[D_001D545C_sda] : 1.0f);
                                hit = 1;
                            } else {
                                hero_us.invulnerable_frames = 0;
                                self->unk_98 = 0;
                                damage_info_fill_unpushed(&a, self, 8, 0.0f);
                                hit = 1;
                            }
                        }
                    } else {
                        tmp = v->v;
                        vec_scale_us(&tmp, &tmp, 3.0f);
                        tmp.w = 5627.9248f;
                        self->unk_98 = self->unk_24->f10;
                        damage_info_fill(&a, self, 0x10000, challenge_mode_active() != 0 ? challenge_mode_damage_by_level_us[level_current_us] : 1.0f, &tmp);
                        hit = 1;
                    }
                    a.i.unk_19 = 1;
                    a.i.unk_1A = self->unk_AA;
                    a.i.unk_18 = 0;
                    damage_queue(collision_sphere_hits_us[j], &a);
                }
            }
        }
        if (hit != 0) {
            if (collision_hit_moby_us[0] != hero_us.body_moby || hero_us.invulnerable_frames == 0) {
                moby_play_sound_us(2, 0, self);
            }
        }
        if ((v->unk_06 == 0 && self->pos.y < 248.0f) || self->pos.z <= 22.0f) {
            self->state = 4;
            if (v->sound_slot != -1) {
                struct SoundSlot *e = (struct SoundSlot *)(sound_slots_base_us + (v->sound_slot << 7));
                if (e->owner == self && e->state != 0) sound_stop_us(v->sound_slot);
            }
            v->sound_slot = -1;
            self->unk_98 = self->unk_24->f10;
        }
        break;
    case 3:
        prev = self->pos;
        v->v.z -= v->gravity;
        vec_add_ab(&self->pos, &self->pos, &v->v);
        self->angle = angle_add_us(self->angle, v->angle);
        if (v->unk_06 == 1) self->unk_F8 = DEG_TO_RAD(135.0f);
        if (self->pos.x < 2.0f || self->pos.x > 1021.0f || self->pos.y < 2.0f || self->pos.y > 1021.0f
            || self->pos.z < 2.0f || self->pos.z > 1021.0f) {
            self->state = 5;
        }
        if (sound_slot_active_for_moby(self, v->sound_slot) == 0) v->sound_slot = moby_play_sound_us(1, 4, self);
        if (timer_tick_short_us(&v->collision_delay) != 0
            && (coll_line_us(&prev, &self->pos, 2, self, 0) != 0
                || coll_sphere_push(&self->pos, 2, self, v->radius) != 0)) {
            vu0_v4 *contact;
            f32 f;
            struct Particle *rr;
            if (v->variant != 0) {
                if (collision_hit_moby_us[0] != 0 && collision_hit_moby_us[0]->oclass == 0x18C2) {
                    self->pos.z += 0.2f;
                } else {
                    vec_reflect(&v->v, &v->v, &collision_output_us[4]);
                    v->angle = vec_length_us(&v->v);
                    if (v->v.z > 0.0f) v->v.z = 0.0f;
                }
            } else {
                vec_reflect(&v->v, &v->v, &collision_output_us[4]);
                v->v.z *= 0.300000012f;
                v->v.y *= 1.14999998f;
                v->v.x = 0.0f;
                v->angle = vec_length_us(&v->v) * 0.600000024f;
                if (v->v.y < -0.100000001f) v->v.y = -0.150000006f;
                if (v->angle > 1.10000002f) v->angle = 1.10000002f;
            }
            contact = &collision_output_us[2];
            a.v[0] = *contact;
            vec_jitter_us(&a.v[0], 0.2f);
            *(vu0_q *)&pos2 = 0;
            pos2.z = rand_range_us(0.05f, 0.5f) * NTSC_FRAME_TIME;
            a.v[1] = pos2;
            f = rand_range_us(0.7f, 1.0f) * 210000.0f;
            rr = particle_spawn_flame(&a.v[0], &a.v[1], (rand_int_us(35, 60)), 0x128090A0,
                                   rand_below_us(2) != 0 ? 1 : -1, 0x32, 0, f, f, 0.0f, 0);
            if (rr != 0) {
                rr->texture = particle_type_textures_florana_us[23][0];
                rr->blend = 0x44;
            }
            if (v->variant != 0) self->pos.z = contact->z + 0.98f;
        }
        blob_shadow_add(self, v->unk_06 == 0 ? 0.7f : 1.1f);
        hit = 0;
        n = ball_damage_us(&self->pos, 0, self, 0, v->unk_06 == 0 ? 0.8f : 1.1f);
        if (n != 0) {
            s32 j;
            for (j = 0; j < n; j++) {
                if (collision_sphere_hits_us[j]->oclass != 0x18C2) {
                    if (collision_sphere_hits_us[j]->oclass == 0) {
                        if (hero_us.air_frames != 0 && hero_us.ground_clearance > 0.5f) {
                            tmp = v->v;
                            vec_scale_us(&tmp, &tmp, 3.0f);
                            tmp.w = 5627.9248f;
                            self->unk_98 = self->unk_24->f10;
                            damage_info_fill(&a, self, 1, challenge_mode_active() != 0 ? challenge_mode_damage_by_level_us[level_current_us] : 1.0f, &tmp);
                        } else if (hero_us.state != 0x91 && hero_us.health != 0) {
                            if (hero_us.invulnerable_frames == 0) {
                                self->unk_98 = 0;
                                damage_info_fill_unpushed(&a, self, 8,
                                                  challenge_mode_active() != 0 ? challenge_mode_damage_by_level_us[D_001D545C_sda] : 1.0f);
                                hit = 1;
                            } else {
                                hero_us.invulnerable_frames = 0;
                                self->unk_98 = 0;
                                damage_info_fill_unpushed(&a, self, 8, 0.0f);
                                hit = 1;
                            }
                        }
                    } else {
                        tmp = v->v;
                        vec_scale_us(&tmp, &tmp, 3.0f);
                        tmp.w = 5627.9248f;
                        self->unk_98 = self->unk_24->f10;
                        damage_info_fill(&a, self, 0x10000, challenge_mode_active() != 0 ? challenge_mode_damage_by_level_us[level_current_us] : 1.0f, &tmp);
                        hit = 1;
                    }
                    a.i.unk_19 = 1;
                    a.i.unk_1A = self->unk_AA;
                    a.i.unk_18 = 0;
                    damage_queue(collision_sphere_hits_us[j], &a);
                }
            }
        }
        if (hit != 0) {
            if ((s32)collision_hit_moby_us[0] != (s32)hero_us.body_moby || hero_us.invulnerable_frames == 0) {
                moby_play_sound_us(2, 0, self);
            }
        }
        if ((v->unk_06 == 0 && self->pos.y < 248.0f) || (d = raycast_down_height_us(&self->pos, 0, 0, 0.5f), self->pos.z + 20.0f < d)
            || self->pos.z <= 22.0f) {
            self->state = 4;
            if (v->sound_slot != -1) {
                struct SoundSlot *e = (struct SoundSlot *)(sound_slots_base_us + (v->sound_slot << 7));
                if (e->owner == self && e->state != 0) sound_stop_us(v->sound_slot);
            }
            v->sound_slot = -1;
            self->unk_98 = self->unk_24->f10;
        }
        break;
    case 4:
        prev = self->pos;
        v->v.z -= v->gravity;
        vec_add_ab(&self->pos, &self->pos, &v->v);
        self->angle = angle_add_us(self->angle, v->angle);
        if (v->unk_06 == 1) self->unk_F8 = DEG_TO_RAD(135.0f);
        mode = self->pos.z <= 22.0f ? 0xB20 : 0;
        if (timer_tick_short_us(&v->collision_delay) != 0
            && (coll_line_us(&prev, &self->pos, mode, self, 0) != 0
                || coll_sphere_push(&self->pos, mode, self, v->radius) != 0)) {
            f32 f;
            struct Particle *rr;
            vec_reflect(&v->v, &v->v, &collision_output_us[4]);
            v->v.x *= 0.899999976f;
            v->v.y *= 0.899999976f;
            a.v[0] = collision_output_us[2];
            vec_jitter_us(&a.v[0], 0.2f);
            *(vu0_q *)&pos2 = 0;
            pos2.z = rand_range_us(0.05f, 0.5f) * NTSC_FRAME_TIME;
            a.v[1] = pos2;
            f = rand_range_us(0.3f, 1.0f) * 210000.0f;
            rr = particle_spawn_flame(&a.v[0], &a.v[1], (rand_int_us(35, 60)), 0x128090A0,
                                   rand_below_us(2) == 0 ? -1 : 1, 0x10, 0, f, f, 0.0f, 0);
            if (rr != 0) {
                rr->texture = particle_type_textures_florana_us[23][0];
                rr->blend = 0x44;
            }
            moby_play_sound_us(0, 0, self);
        }
        if (v->splashed == 0) {
            if (self->pos.z < 21.0f) {
                rr = fx_ring_spawn_level(&self->pos, 9, v->unk_06 == 1 ? 2.5f : 2.0f, 1.1f);
                if (rr != 0) moby_set_colour(rr, 0x7F, 0x30, 0x1F);
                for (k = 0; k < 20; k++) {
                    f32 ang = rand_angle_us();
                    f32 dd = rand_range_us(0.0f, 0.0500000045f);
                    struct Particle *r;
                    a.v[0].x = fast_cos_us(ang) * dd;
                    a.v[0].y = fast_sin_us(ang) * dd;
                    a.v[0].z = rand_range_us(0.0500000045f, 0.13333334f);
                    r = particle_spawn_falling_us(&self->pos, &a.v[0], rand_below_us(2), rand_int_us(90, 120));
                    if (r != 0) r->texture = particle_type_textures_florana_us[91][0];
                }
                v->splashed = 1;
            }
        }
        if (timer_tick_us(&v->remove_timer) != 0 || self->pos.z < 17.0f || self->pos.x < 2.0f || self->pos.x > 1021.0f
            || self->pos.y < 2.0f || self->pos.y > 1021.0f || self->pos.z < 2.0f || self->pos.z > 1021.0f) {
            self->state = 5;
        }
        break;
    case 5:
        moby_remove_us(self);
        break;
    }
}
/* localdecomp:end func_L02_0039F148 */

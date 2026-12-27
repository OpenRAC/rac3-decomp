#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_33.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "structs/particle.h"

#include "vu0.h"
#include "structs/vidcomic_2_records.h"
#include "structs/sound.h"
#include "structs/gameplay_types.h"
#include "structs/moby.h"
extern f32 rand_range_us(f32, f32);
extern void vec_rotate_axis_us(void *, void *, void *, f32);
extern s32 rand_int_us(s32, s32);
extern s32 rand_below_us(s32);
extern struct Hero hero_us;
extern f32 D_L33_001DD7F8_0034CC38;

/* localdecomp:start func_L33_0034CC38 */
#include "vu0.h"


typedef struct {
    u8 pad0[0x60];
    f32 velocity_x;
    u8 pad64[4];
    f32 z_speed;
    u8 pad6C[0x14];
    vu0_v4 position;
    s32 trigger_cuboid;
    s32 patrol_cuboid;
    s32 alt_wake_cuboid;
    s32 starts_hidden;
    u8 padA0[4];
    s32 first_shot;
    s32 timer;
    f32 turn_speed;
    s32 charge_time;
    u8 padB4[4];
    f32 range_x;
    f32 range_z;
    u8 padC0[4];
    s32 sound;
} SpitterVars;


extern s32 vidcomic_is_facing_hero(void *, f32, f32, f32);
extern s32 vidcomic_snap_to_ground(void *, void *, s32, f32);
extern void vidcomic_turn_to_hero(f32, f32, f32, f32, f32, f32);
extern void moby_turn_to_side(f32, f32, f32, f32, f32, f32, f32);
extern void vidcomic_steer_towards_x(void *, void *, f32, f32, f32, f32, f32);
extern s32 sphere_move_collide(void *, void *, void *, void *, f32, f32, f32, f32, f32, f32, s32, s32, s32, s32);
extern void particle_emitter_update(void *, void *);
extern void cuboid_xz_bounds(void *, f32 *, f32 *, f32 *, f32 *);
extern s32 moby_jump_anim_update(u8 *, f32 *, f32, f32, f32, f32, f32, f32, f32);
extern void *vidcomic_glob_spawn_us(void *, void *, void *, s32, f32, f32, f32, f32, f32, s32);
void vidcomic_glob_set_split(u8 *, f32, f32, s32, s32, s32, f32, f32, f32);
void vidcomic_spitter_init_us(u8 *);
void vidcomic_spitter_set_state(u8 *, s32);
void vidcomic_spitter_take_hits(u8 *);
extern s32 moby_state_entered(void *);
extern s32 anim_frame_reached_us(void *, f32);
extern s32 moby_is_triggered(void *);
extern void moby_sounds_stop(void *, s32);
extern void crate_debris_spawn_us(void *, s32, void *, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32);
extern struct Particle *particle_spawn_spinning_sprite(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32);
extern f32 angle_sub_us(f32, f32);
extern f32 angle_wrap_us(f32);
extern f32 fast_cos_us(f32);
extern f32 fast_sin_us(f32);
extern f32 vec_distance_us(void *, void *);
extern s32 timer_tick_us(void *);
extern void vec_scale_us(void *, void *, f32);
extern s32 point_in_cuboid_us(void *, s32, s32);
extern void rand_direction_us(void *, f32, f32);
extern f32 lerp_us(f32, f32, f32);
extern s32 moby_play_sound_us(s32, s32, void *);
extern void sound_stop_us(s32);
extern void moby_point_position_us(void *, s32, void *);
extern void moby_remove_us(void *);


extern f32 hero_position_us[];
extern u8 sound_slots_base_us[];
extern u8 *cuboid_table_base_us;

extern SpitterSpriteTable D_L33_0021F618;
extern u8 D_L33_001D66B0_0034CC38[8];


extern VidcomicSpitterUpdateView D_L33_001E1820_0034CC38 __attribute__((section(".sdata")));
extern struct Hero D_L33_001E1850_0034CC38 __attribute__((section(".sdata")));

extern f32 D_L33_001DD5C0_0034CC38;
__asm__(".extern D_L33_001DD5C0_0034CC38, 4");
extern f32 vidcomic_spitter_yaw_facing_pos_x_us;
__asm__(".extern D_L33_001DD5C4, 4");
extern f32 D_L33_001DD5D0_0034CC38;
__asm__(".extern D_L33_001DD5D0_0034CC38, 4");
extern f32 D_L33_001DD5D4_0034CC38;
__asm__(".extern D_L33_001DD5D4_0034CC38, 4");
extern f32 vidcomic_spitter_death_hold_frame_us;
__asm__(".extern D_L33_001DD5E4, 4");
extern f32 vidcomic_spitter_death_rise_frame_us;
__asm__(".extern D_L33_001DD5E8, 4");
extern f32 D_L33_001DD5F0_0034CC38;
__asm__(".extern D_L33_001DD5F0_0034CC38, 4");
extern f32 D_L33_001DD5F4_0034CC38;
__asm__(".extern D_L33_001DD5F4_0034CC38, 4");
extern f32 D_L33_001DD5F8_0034CC38;
__asm__(".extern D_L33_001DD5F8_0034CC38, 4");
extern f32 D_L33_001DD60C_0034CC38;
__asm__(".extern D_L33_001DD60C_0034CC38, 4");
extern f32 D_L33_001DD610_0034CC38;
__asm__(".extern D_L33_001DD610_0034CC38, 4");
extern f32 D_L33_001DD614_0034CC38;
__asm__(".extern D_L33_001DD614_0034CC38, 4");
extern f32 D_L33_001DD618_0034CC38;
__asm__(".extern D_L33_001DD618_0034CC38, 4");
extern f32 vidcomic_spitter_hit_hold_frame_us;
__asm__(".extern D_L33_001DD62C, 4");
extern f32 D_L33_001DD630_0034CC38;
__asm__(".extern D_L33_001DD630_0034CC38, 4");
extern f32 D_L33_001DD638_0034CC38;
__asm__(".extern D_L33_001DD638_0034CC38, 4");
extern f32 vidcomic_spitter_hit_fall_gravity_us;
__asm__(".extern D_L33_001DD63C, 4");
extern f32 vidcomic_spitter_hit_rise_gravity_us;
__asm__(".extern D_L33_001DD640, 4");
extern f32 vidcomic_spitter_patrol_step_us;
__asm__(".extern D_L33_001DD64C, 4");
extern f32 vidcomic_spitter_walk_accel_us;
__asm__(".extern D_L33_001DD654, 4");
extern f32 vidcomic_spitter_walk_anim_speed_scale_us;
__asm__(".extern D_L33_001DD658, 4");
extern f32 vidcomic_spitter_body_radius_us;
__asm__(".extern D_L33_001DD65C, 4");
extern f32 vidcomic_spitter_walk_speed_us;
__asm__(".extern D_L33_001DD660, 4");
extern f32 vidcomic_spitter_walk_friction_us;
__asm__(".extern D_L33_001DD664, 4");
extern f32 vidcomic_spitter_hidden_damping_us;
__asm__(".extern D_L33_001DD670, 4");
extern s32 D_L33_001DD7A0_0034CC38;
__asm__(".extern D_L33_001DD7A0_0034CC38, 4");
extern s32 D_L33_001DD7A4_0034CC38;
__asm__(".extern D_L33_001DD7A4_0034CC38, 4");
extern f32 D_L33_001DD7A8_0034CC38;
__asm__(".extern D_L33_001DD7A8_0034CC38, 4");
extern f32 D_L33_001DD7AC_0034CC38;
__asm__(".extern D_L33_001DD7AC_0034CC38, 4");
extern f32 D_L33_001DD7B0_0034CC38;
__asm__(".extern D_L33_001DD7B0_0034CC38, 4");
extern f32 D_L33_001DD7BC_0034CC38;
__asm__(".extern D_L33_001DD7BC_0034CC38, 4");
extern f32 D_L33_001DD7C0_0034CC38;
__asm__(".extern D_L33_001DD7C0_0034CC38, 4");
extern s32 vidcomic_spitter_spray_interval_us;
__asm__(".extern D_L33_001DD7C4, 4");
extern f32 D_L33_001DD7C8_0034CC38;
__asm__(".extern D_L33_001DD7C8_0034CC38, 4");
extern f32 D_L33_001DD7CC_0034CC38;
__asm__(".extern D_L33_001DD7CC_0034CC38, 4");
extern f32 D_L33_001DD7D0_0034CC38;
__asm__(".extern D_L33_001DD7D0_0034CC38, 4");
extern f32 D_L33_001DD7D4_0034CC38;
__asm__(".extern D_L33_001DD7D4_0034CC38, 4");
extern f32 vidcomic_spitter_split_speed_scale_us;
__asm__(".extern D_L33_001DD7D8, 4");
extern f32 D_L33_001DD7DC_0034CC38;
__asm__(".extern D_L33_001DD7DC_0034CC38, 4");
extern s32 D_L33_001DD7E0_0034CC38;
__asm__(".extern D_L33_001DD7E0_0034CC38, 4");
extern s32 D_L33_001DD7E4_0034CC38;
__asm__(".extern D_L33_001DD7E4_0034CC38, 4");
extern f32 vidcomic_spitter_split_radius_us;
__asm__(".extern D_L33_001DD7E8, 4");
extern f32 vidcomic_spitter_split_size_us;
__asm__(".extern D_L33_001DD7EC, 4");
extern f32 vidcomic_spitter_split_spread_us;
__asm__(".extern D_L33_001DD7F0, 4");
extern f32 vidcomic_spitter_spray_speed_us;
__asm__(".extern D_L33_001DD7F4, 4");
__asm__(".extern D_L33_001DD7F8_0034CC38, 4");
extern f32 D_L33_001DD7FC_0034CC38;
__asm__(".extern D_L33_001DD7FC_0034CC38, 4");
extern f32 vidcomic_spitter_death_drop_speed_us;
__asm__(".extern D_L33_001DD800, 4");

/* Update for the vid-comic spitter, an enemy that walks side to side, charges up and sprays globs
   (class 0x174B) along its facing direction. States: 0 set-up, 1 dying, 2 falling, 3 charging, 4
   recovering, 5 spraying, 6 hit, 7 idle, 8 walking to a point, 9 walking to the hero, 10 waiting
   to be activated. */
void vidcomic_spitter_update_us(struct Moby *p) {
    SpitterVars *s = *(SpitterVars **)&p->pvar;
    f32 rateB = D_L33_001DD7AC_0034CC38 * s->turn_speed / D_L33_001DD7B0_0034CC38;
    f32 rateA = vidcomic_spitter_walk_anim_speed_scale_us * fabs_asm(s->velocity_x) / vidcomic_spitter_walk_speed_us;
    s32 facing = vidcomic_is_facing_hero(p, D_L33_001DD5C0_0034CC38, vidcomic_spitter_yaw_facing_pos_x_us, D_L33_001DD60C_0034CC38) != 0;
    s32 left;
    s32 inZ;
    s32 inX;
    s32 seen;
    s32 ground;
    struct SoundSlot *e;
    u8 *r;
    s32 v;
    s32 w;
    s32 i;
    struct Particle *o;
    f32 side;
    f32 spd;
    f32 a;
    f32 b;
    vu0_v4 v10;
    vu0_v4 v20;
    vu0_v4 v30;
    vu0_v4 v40;
    vu0_v4 v50;
    f32 x;
    f32 x2;
    f32 e2;
    f32 r2;
    f32 m2;
    f32 z;
    f32 lo;
    f32 hi;

    a = fabs_asm(angle_sub_us(D_L33_001DD5C0_0034CC38, p->rotation.z));
    left = 1;
    if (!(a < fabs_asm(angle_sub_us(vidcomic_spitter_yaw_facing_pos_x_us, p->rotation.z)))) {
        left = 0;
    }
    inZ = 0;
    if (hero_us.pos.z < s->range_z + p->position.z) {
        if (p->position.z - s->range_z < hero_us.pos.z) {
            inZ = 1;
        }
    }
    inX = fabs_asm(hero_us.pos.x - p->position.x) < s->range_x;
    seen = 0;
    if (s->trigger_cuboid == -1 || point_in_cuboid_us(&hero_us.pos.x, s->trigger_cuboid, 0) != 0) {
        seen = 1;
    }
    ground = vidcomic_snap_to_ground(p, &p->position, 0, vidcomic_spitter_body_radius_us) != 0;

    switch (p->state) {
    case 1:
        D_L33_001E1820_0034CC38.unk_08 = 0.0f < s->z_speed ? D_L33_001DD5F8_0034CC38 : D_L33_001DD5F4_0034CC38;
        if (moby_state_entered(p)) {
            *(vu0_q *)&s->position = *(vu0_q *)&p->matrix[0];
            s->position.w = p->position.z + 2.4f;
            sphere_move_collide(p, &p->position, &s->velocity_x, &D_L33_001E1820_0034CC38, vidcomic_spitter_body_radius_us, vidcomic_spitter_body_radius_us,
                              D_L33_001DD610_0034CC38, 0.0f, 0.0f, D_L33_001DD5F0_0034CC38, 1, 1, 1, 1);
        }
        v10 = p->position;
        z = v10.z;
        if (z < s->position.w) {
            z = s->position.w - 0.08f;
        }
        v10.z = z;
        vec_scale_us(&v20, &p->matrix[1], -1.0f);
        vec_rotate_axis_us(&s->position, &s->position, &v20, D_L33_001DD7FC_0034CC38);
        vec_scale_us(&v30, &s->position, D_L33_001DD7F8_0034CC38 * 0.01666666753590107f);
        vidcomic_spitter_splatter_us(p, &v10, &v30);
        s->position.w = v10.z;
        sphere_move_collide(p, &p->position, &s->velocity_x, &D_L33_001E1820_0034CC38, vidcomic_spitter_body_radius_us, vidcomic_spitter_body_radius_us,
                          D_L33_001DD610_0034CC38, 0.0f, 0.0f, D_L33_001DD5F0_0034CC38, 1, 1, 1, 1);
        moby_jump_anim_update((u8 *)p, &p->position.x, vidcomic_spitter_body_radius_us, s->z_speed, D_L33_001DD5F8_0034CC38, vidcomic_spitter_death_rise_frame_us,
                          vidcomic_spitter_death_hold_frame_us, D_L33_001DD5F4_0034CC38, -1.0f);
        if (!(p->anim_flags & 2)) {
            break;
        }
        for (i = 0; i < 30; i++) {
            rand_direction_us(&v50, vidcomic_spitter_death_drop_speed_us * 0.5f * 0.01666666753590107f, vidcomic_spitter_death_drop_speed_us * 0.01666666753590107f);
            v50.y = -fabs_asm(v50.y);
            v50.z += vidcomic_spitter_death_drop_speed_us * 0.4f * 0.01666666753590107f;
            rand_direction_us(&v40, 0.0f, 0.0133333345875144f);
            vec_add_ab(&v40, &v40, &p->position);
            o = particle_spawn_spinning_sprite(&v40, &v50, 0x1E, rand_int_us(-3, 3), 0x7F05A182, 0x1005A182, 0,
                                  252000.02f, 42000.0f, 20.0f);
            if (o != 0) {
                o->blend = rand_below_us(2) ? 0x48 : 0x44;
                o->texture = rand_below_us(2) ? *D_L33_0021F618.unk_1A4 : *D_L33_0021F618.unk_88;
            }
        }
        crate_debris_spawn_us(p, 0xFF, D_L33_001D66B0_0034CC38, 2.5f, 5.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23,
                          1.0f, 1.0f, 0, 3);
        moby_play_sound_us(9, 0, p);
        moby_remove_us(p);
        return;
    case 2:
        sphere_move_collide(p, &p->position, &s->velocity_x, &D_L33_001E1820_0034CC38, vidcomic_spitter_body_radius_us, vidcomic_spitter_body_radius_us,
                          D_L33_001DD610_0034CC38, ground ? 0.0f : vidcomic_spitter_walk_speed_us, 0.0f, vidcomic_spitter_walk_friction_us, 1, 1, 1, 0);
        if (!ground) {
            break;
        }
        if (facing && inX && inZ) {
            vidcomic_spitter_set_state((u8 *)p, 3);
        } else if (seen && inZ) {
            vidcomic_spitter_set_state((u8 *)p, 9);
        } else {
            vidcomic_spitter_set_state((u8 *)p, 7);
        }
        break;
    case 3:
        if (moby_state_entered(p)) {
            if (s->charge_time > 0) {
                s->timer = s->charge_time;
            } else {
                s->timer = D_L33_001DD7A0_0034CC38;
            }
            moby_play_sound_us(8, 0, p);
        }
        particle_emitter_update(((u8 *)&D_L33_001E1850_0034CC38.facing_dir), p);
        if (!ground) {
            vidcomic_spitter_set_state((u8 *)p, 2);
        }
        if (timer_tick_us(&s->timer)) {
            vidcomic_spitter_set_state((u8 *)p, 5);
        }
        break;
    case 4:
        if (!ground) {
            vidcomic_spitter_set_state((u8 *)p, 2);
        }
        if (facing && inX && inZ) {
            vidcomic_spitter_set_state((u8 *)p, 3);
        } else if (p->anim_flags & 2) {
            if (seen && inZ) {
                vidcomic_spitter_set_state((u8 *)p, 9);
            } else {
                vidcomic_spitter_set_state((u8 *)p, 7);
            }
        }
        break;
    case 5:
        if (moby_state_entered(p)) {
            s->timer = -1;
            s->first_shot = 1;
            s->turn_speed = 0.0f;
        }
        if (anim_frame_reached_us(p, D_L33_001DD614_0034CC38)) {
            p->anim_speed = 0.0f;
            s->timer = D_L33_001DD7A4_0034CC38;
        }
        if (s->timer >= 0) {
            if (timer_tick_us(&s->timer)) {
                p->anim_speed = 1.0f;
                v = s->sound;
                if (v != -1 && (e = sound_slots_base_us + v * 128, e->owner == (u8 *)p) && e->state != 0) {
                    sound_stop_us(v);
                }
                s->sound = -1;
            } else if (s->timer % vidcomic_spitter_spray_interval_us == 0) {
                w = s->sound;
                if (w == -1 || (e = sound_slots_base_us + w * 128, e->owner != (u8 *)p) || e->state == 0) {
                    s->sound = moby_play_sound_us(0, 4, p);
                }
                moby_point_position_us(p, 1, &v10);
                if (fabs_asm(angle_sub_us(D_L33_001DD5C0_0034CC38, p->rotation.z)) <
                    fabs_asm(angle_sub_us(vidcomic_spitter_yaw_facing_pos_x_us, p->rotation.z))) {
                    a = 3.1415927f;
                    v20.x = fast_cos_us(a) * vidcomic_spitter_spray_speed_us;
                    v20.z = fast_sin_us(a) * vidcomic_spitter_spray_speed_us;
                    v20.y = 0.0f;
                } else {
                    a = 0.0f;
                    v20.x = fast_cos_us(a) * vidcomic_spitter_spray_speed_us;
                    v20.z = fast_sin_us(a) * vidcomic_spitter_spray_speed_us;
                    v20.y = 0.0f;
                }
                a = lerp_us(D_L33_001DD7C0_0034CC38, D_L33_001DD7BC_0034CC38, (f32)s->timer / (f32)D_L33_001DD7A4_0034CC38);
                b = lerp_us(D_L33_001DD7D0_0034CC38, D_L33_001DD7D4_0034CC38, (f32)s->timer / (f32)D_L33_001DD7A4_0034CC38);
                r = vidcomic_glob_spawn_us(&v10, &v20, p, 0, a, 0.0f, D_L33_001DD7C8_0034CC38, b, D_L33_001DD7CC_0034CC38, s->first_shot);
                s->first_shot = 0;
                if (r != 0) {
                    vidcomic_glob_set_split(r, vidcomic_spitter_split_speed_scale_us, D_L33_001DD7DC_0034CC38, D_L33_001DD7E0_0034CC38, D_L33_001DD7E4_0034CC38, 0x174B,
                                      vidcomic_spitter_split_radius_us, vidcomic_spitter_split_size_us, vidcomic_spitter_split_spread_us);
                }
            }
        }
        ((void (*)(void *, void *, f32, f32, f32, f32, f32, f32))vidcomic_turn_to_hero)(
            p, &s->turn_speed, D_L33_001DD5C0_0034CC38, vidcomic_spitter_yaw_facing_pos_x_us, D_L33_001DD7B0_0034CC38, D_L33_001DD7A8_0034CC38, D_L33_001DD7A8_0034CC38, D_L33_001DD60C_0034CC38);
        if (!ground) {
            vidcomic_spitter_set_state((u8 *)p, 2);
        }
        if (!(p->anim_flags & 2)) {
            break;
        }
        if (facing && inX && inZ) {
            vidcomic_spitter_set_state((u8 *)p, 3);
        } else if (seen && !facing && inZ) {
            vidcomic_spitter_set_state((u8 *)p, 9);
        } else {
            vidcomic_spitter_set_state((u8 *)p, 4);
        }
        break;
    case 6:
        D_L33_001E1820_0034CC38.unk_08 = 0.0f < s->z_speed ? vidcomic_spitter_hit_rise_gravity_us : vidcomic_spitter_hit_fall_gravity_us;
        if (moby_state_entered(p)) {
            sphere_move_collide(p, &p->position, &s->velocity_x, &D_L33_001E1820_0034CC38, vidcomic_spitter_body_radius_us, vidcomic_spitter_body_radius_us,
                              D_L33_001DD610_0034CC38, 0.0f, 0.0f, D_L33_001DD638_0034CC38, 1, 1, 1, 1);
        }
        sphere_move_collide(p, &p->position, &s->velocity_x, &D_L33_001E1820_0034CC38, vidcomic_spitter_body_radius_us, vidcomic_spitter_body_radius_us,
                          D_L33_001DD610_0034CC38, 0.0f, 0.0f, D_L33_001DD638_0034CC38, 1, 1, 1, 1);
        moby_jump_anim_update((u8 *)p, &p->position.x, vidcomic_spitter_body_radius_us, s->z_speed, vidcomic_spitter_hit_rise_gravity_us, D_L33_001DD630_0034CC38,
                          vidcomic_spitter_hit_hold_frame_us, vidcomic_spitter_hit_fall_gravity_us, -1.0f);
        if (!(p->anim_flags & 2)) {
            break;
        }
        D_L33_001E1820_0034CC38.unk_08 = D_L33_001DD618_0034CC38;
        if (ground) {
            if (facing && inX && inZ) {
                vidcomic_spitter_set_state((u8 *)p, 3);
            } else if (seen && inZ) {
                vidcomic_spitter_set_state((u8 *)p, 9);
            } else {
                vidcomic_spitter_set_state((u8 *)p, 7);
            }
        } else {
            vidcomic_spitter_set_state((u8 *)p, 2);
        }
        break;
    case 7:
        if (!ground) {
            vidcomic_spitter_set_state((u8 *)p, 2);
        } else if (facing && inX && inZ) {
            vidcomic_spitter_set_state((u8 *)p, 3);
        } else if (seen && inZ) {
            vidcomic_spitter_set_state((u8 *)p, 9);
        } else if (p->anim_flags & 2) {
            vidcomic_spitter_set_state((u8 *)p, 8);
        }
        break;
    case 8:
        side = s->position.x < p->position.x ? D_L33_001DD5C0_0034CC38 : vidcomic_spitter_yaw_facing_pos_x_us;
        if (moby_state_entered(p)) {
            s->turn_speed = 0.0f;
            s->position = p->position;
            w = s->patrol_cuboid;
            if (w == -1) {
                x = s->position.x;
                if (left) {
                    s->position.x = x + vidcomic_spitter_patrol_step_us;
                } else {
                    s->position.x = x - vidcomic_spitter_patrol_step_us;
                }
            } else {
                cuboid_xz_bounds(cuboid_table_base_us + w * 128, &lo, &hi, 0, 0);
                x2 = s->position.x;
                if (left) {
                    e2 = hi;
                    s->position.x = x2 + lerp_us(p->position.x, e2, rand_range_us(0.4f, 0.8f));
                } else {
                    e2 = lo;
                    s->position.x = x2 + lerp_us(e2, p->position.x, rand_range_us(0.4f, 0.8f));
                }
            }
        }
        if (!((s32 (*)(void *, void *, f32, f32, f32, f32, f32, f32, f32))moby_turn_to_side)(
                p, &s->turn_speed, s->position.x, D_L33_001DD5C0_0034CC38, vidcomic_spitter_yaw_facing_pos_x_us, D_L33_001DD7B0_0034CC38, D_L33_001DD7A8_0034CC38,
                D_L33_001DD7A8_0034CC38, D_L33_001DD60C_0034CC38)) {
            f32 c = fast_cos_us(angle_wrap_us(angle_sub_us(
                s->position.x < p->position.x ? D_L33_001DD5C0_0034CC38 : vidcomic_spitter_yaw_facing_pos_x_us, p->rotation.z)));
            if (c < 0.0f) {
                c = 0.0f;
            }
            spd = vidcomic_spitter_walk_speed_us * fabs_asm(c);
        } else {
            spd = vidcomic_spitter_walk_speed_us;
        }
        vidcomic_steer_towards_x(p, &s->velocity_x, s->position.x, 0.0f, spd, vidcomic_spitter_walk_accel_us, vidcomic_spitter_walk_accel_us);
        sphere_move_collide(p, &p->position, &s->velocity_x, &D_L33_001E1820_0034CC38, vidcomic_spitter_body_radius_us, vidcomic_spitter_body_radius_us,
                          D_L33_001DD610_0034CC38, spd, 0.0f, vidcomic_spitter_walk_friction_us, 1, 1, 1, 0);
        r2 = fabs_asm(angle_sub_us(p->rotation.z, side));
        m2 = lerp_us(rateA, rateB, r2 / fabs_asm(angle_sub_us(D_L33_001DD5C0_0034CC38, vidcomic_spitter_yaw_facing_pos_x_us)));
        p->anim_speed = m2;
        if (m2 < D_L33_001DD5D0_0034CC38) {
            p->anim_speed = D_L33_001DD5D0_0034CC38;
        }
        if (!ground) {
            vidcomic_spitter_set_state((u8 *)p, 2);
        } else if (facing && inX && inZ) {
            vidcomic_spitter_set_state((u8 *)p, 3);
        } else if (seen && inZ) {
            vidcomic_spitter_set_state((u8 *)p, 9);
        } else if (vec_distance_us(&s->position, &p->position) < D_L33_001DD5D4_0034CC38) {
            vidcomic_spitter_set_state((u8 *)p, 7);
        }
        break;
    case 0:
        vidcomic_spitter_init_us((u8 *)p);
        vidcomic_spitter_set_state((u8 *)p, 10);
        break;
    case 9:
        side = hero_us.pos.x < p->position.x ? D_L33_001DD5C0_0034CC38 : vidcomic_spitter_yaw_facing_pos_x_us;
        if (moby_state_entered(p)) {
            s->turn_speed = 0.0f;
        }
        if (!((s32 (*)(void *, void *, f32, f32, f32, f32, f32, f32))vidcomic_turn_to_hero)(
                p, &s->turn_speed, D_L33_001DD5C0_0034CC38, vidcomic_spitter_yaw_facing_pos_x_us, D_L33_001DD7B0_0034CC38, D_L33_001DD7A8_0034CC38, D_L33_001DD7A8_0034CC38,
                D_L33_001DD60C_0034CC38)) {
            f32 c = fast_cos_us(angle_wrap_us(angle_sub_us(
                hero_us.pos.x < p->position.x ? D_L33_001DD5C0_0034CC38 : vidcomic_spitter_yaw_facing_pos_x_us,
                p->rotation.z)));
            if (c < 0.0f) {
                c = 0.0f;
            }
            spd = vidcomic_spitter_walk_speed_us * fabs_asm(c);
        } else {
            spd = vidcomic_spitter_walk_speed_us;
        }
        vidcomic_steer_towards_x(p, &s->velocity_x, hero_us.pos.x, 0.0f, spd, vidcomic_spitter_walk_accel_us, vidcomic_spitter_walk_accel_us);
        sphere_move_collide(p, &p->position, &s->velocity_x, &D_L33_001E1820_0034CC38, vidcomic_spitter_body_radius_us, vidcomic_spitter_body_radius_us,
                          D_L33_001DD610_0034CC38, spd, 0.0f, vidcomic_spitter_walk_friction_us, 1, 1, 1, 0);
        r2 = fabs_asm(angle_sub_us(p->rotation.z, side));
        m2 = lerp_us(rateA, rateB, r2 / fabs_asm(angle_sub_us(D_L33_001DD5C0_0034CC38, vidcomic_spitter_yaw_facing_pos_x_us)));
        p->anim_speed = m2;
        if (m2 < D_L33_001DD5D0_0034CC38) {
            p->anim_speed = D_L33_001DD5D0_0034CC38;
        }
        if (!ground) {
            vidcomic_spitter_set_state((u8 *)p, 2);
        } else if (facing && inX && inZ) {
            vidcomic_spitter_set_state((u8 *)p, 3);
        } else if (!seen || (inX && !inZ)) {
            vidcomic_spitter_set_state((u8 *)p, 7);
        }
        break;
    case 10:
        if (moby_state_entered(p) && s->starts_hidden != 0) {
            p->collision = 0;
            p->mode_flags = (p->mode_flags | 0x41) & ~0x1000;
            moby_sounds_stop(p, 1);
        }
        if (s->starts_hidden == 0) {
            sphere_move_collide(p, &p->position, &s->velocity_x, &D_L33_001E1820_0034CC38, vidcomic_spitter_body_radius_us, vidcomic_spitter_body_radius_us, 1.0f,
                              0.0f, vidcomic_spitter_hidden_damping_us, 0.0f, 1, 1, 0, 0);
        }
        if ((s->alt_wake_cuboid == -1 && point_in_cuboid_us(hero_position_us, s->trigger_cuboid, 0)) ||
            point_in_cuboid_us(hero_position_us, s->alt_wake_cuboid, 0)) {
            if (s->starts_hidden != 0) {
                if (!moby_is_triggered(p)) {
                    break;
                }
                if (s->starts_hidden != 0) {
                    SpitterClassRef *q;
                    p->mode_flags &= 0xFFBE;
                    q = *(SpitterClassRef **)&p->pclass;
                    p->mode_flags |= q->unk_44 & 0x1000;
                    p->collision = q->collision;
                }
            }
            vidcomic_spitter_set_state((u8 *)p, 7);
        }
        break;
    }
    vidcomic_spitter_take_hits((u8 *)p);
}
/* localdecomp:end func_L33_0034CC38 */

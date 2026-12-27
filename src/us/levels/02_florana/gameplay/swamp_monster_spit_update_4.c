#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_02.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "vu0.h"
#include "structs/florana_records.h"
#include "structs/sound.h"
#include "structs/globals_weapons.h"
#include "structs/moby.h"

/* localdecomp:start func_L02_0039BB50 */
typedef struct {
    /* 0x00 */ u8 unk_00[0x18];
    /* 0x18 */ u8 unk_18;
    /* 0x19 */ u8 unk_19;
    /* 0x1A */ u16 unk_1A;
    /* 0x1C */ u8 unk_1C[0x14];
} __attribute__((aligned(16))) M_39BB50;
typedef struct {
    /* 0x00 */ u8 unk_00[0x9C];
    /* 0x9C */ s32 unk_9C;
} LungingHeadTrapVars;
typedef struct {
    s32 zone;
    s32 unk_04;
    f32 unk_08;
    u8 unk_0C;
    u8 unk_0D;
    u8 unk_0E;
    u8 unk_0F;
    vu0_v4 pos;
    s32 slot;
    s32 unk_24;
} S_39BB50;
typedef struct {
    u8 unk_00[0x10];
    vu0_v4 pos;
    u8 state;
    u8 unk_21[0x68 - 0x21];
    S_39BB50 *st;
    u8 unk_6C[0xAA - 0x6C];
    u16 unk_AA;
    u8 unk_AC[0xB8 - 0xAC];
    s32 unk_B8;
    u8 unk_BC[0xF8 - 0xBC];
    f32 angle;
} O_39BB50;
typedef struct {
    /* 0x00 */ vu0_v4 a, b, c;
} VV_39BB50;
typedef union {
    M_39BB50 m;
    VV_39BB50 v;
} SoundSlot;

extern struct Hero hero_us;
extern u8 sound_slots_base_us[];
extern f32 challenge_mode_damage_by_level_us[];
extern struct Moby *collision_sphere_hits_us[];
extern struct ParticleTypeTextures particle_type_textures_florana_us;
extern vu0_v4 camera_transform_florana_us;
extern s32 D_001D545C_sda_0039BB50;
__asm__(".extern D_001D545C_sda_0039BB50, 4");
extern f32 D_001DDC38_sda;
__asm__(".extern D_001DDC38_sda, 4");

extern void lunging_head_trap_init(void *);
extern s32 challenge_mode_active(void);
extern void damage_info_fill_unpushed(void *, void *, s32, f32);
extern void damage_info_fill(void *, void *, s32, f32, void *);
extern void damage_queue(void *, void *);
extern s32 timer_tick_us(void *);
extern s32 moby_play_sound_us(s32, s32, void *);
extern void sound_stop_us(s32);
extern f32 lerp_us(f32, f32, f32);
extern f32 cosine_ease_us(f32, f32, f32);
extern void vec_rotate_by_matrix_us(void *, void *, void *);
extern void hero_change_state_florana_us(s32, s32);
extern f32 vec3_dot_us(void *, void *);
extern f32 angle_add_us(f32, f32);
extern s32 ball_damage_us(void *, s32, f32, s32, s32);
extern s32 point_in_shape_group(void *, s32);
extern s32 hero_play_sound(s32, s32);
extern s32 rumble_start_id(s32, s32);
extern f32 vec_distance_xy_us(void *, void *);
extern f32 rand_range_us(f32, f32);
extern f32 rand_range_signed_us(f32, f32);
extern f32 angle_wrap(f32);
extern void quaternion_from_axis_angle_us(void *, void *, f32);
extern void quat_rotate_vec_us(void *, void *, void *);
extern void vec_scale_us(void *, void *, f32);
extern s32 rand_below_us(s32);
extern s32 rand_int_us(s32, s32);
extern u8 *particle_spawn_flame(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
extern void vec_jitter_us(void *, f32);
extern void particle_spawn_glare_us(void *, void *, s32, f32);
extern s32 sound_slot_active_for_moby(void *, s32);

/* Updates a hero-damaging moby: damages the hero while it is held, steps its timed states with
 * sounds, beam and flame particles, and hits mobs in range with damage_queue, shaking the hero's
 * body when it connects. */
void lunging_head_trap_update_us(O_39BB50 *o) {
    SoundSlot u0;
    SoundSlot u1;
    S_39BB50 *st;

    lunging_head_trap_init(o);
    st = o->st;
    if ((void *)hero_us.ground_moby == o && hero_us.ground_frames >= 2) {
        damage_info_fill_unpushed(&u0.m, o, 0x10001, challenge_mode_active() != 0 ? challenge_mode_damage_by_level_us[D_001D545C_sda_0039BB50] : 1.0f);
        u0.m.unk_19 = 1;
        u0.m.unk_1A = o->unk_AA;
        u0.m.unk_18 = 0;
        damage_queue(hero_us.body_moby, &u0.m);
    }
    switch (o->state) {
    case 2:
        if (timer_tick_us(&st->unk_04)) {
            o->state = 3;
            st->unk_04 = 30;
        }
        break;
    case 3:
        if (timer_tick_us(&st->unk_04)) {
            o->state = 4;
            st->unk_0C = 0;
            st->unk_04 = 20;
            st->unk_08 = 0.05f;
            st->slot = moby_play_sound_us(0, 4, o);
        }
        break;
    case 4:
        if (timer_tick_us(&st->unk_04)) {
            o->state = 5;
            st->unk_04 = 90;
            st->unk_08 = 0.011111111f;
        } else {
            *(vu0_q *)&u0.v.b = 0;
            u0.v.b.x = lerp_us(4.6f, 0.0f, (f32)st->unk_04 * st->unk_08);
            u0.v.a = u0.v.b;
            vec_rotate_by_matrix_us(&u0.v.a, &u0.v.a, (u8 *)o + 0xC0);
            vec_add_ab(&o->pos, &st->pos, &u0.v.a);
            if (st->unk_24 != 0 && st->unk_0C != 0) {
                hero_change_state_florana_us(0x31, 1);
                ((LungingHeadTrapVars *)hero_us.body_moby)->unk_9C = -1;
                if (0.0f < vec3_dot_us((u8 *)o + 0xF0, &hero_us.rot.x)) {
                    hero_us.rot.z = angle_add_us(o->angle, 1.5707964f);
                } else {
                    hero_us.rot.z = angle_add_us(o->angle, -1.5707964f);
                }
                hero_us.hero_glow = 0.2f;
                hero_us.unk_22D8 = 1.3f;
                hero_us.unk_22D0 = 1.3f;
                hero_us.unk_2888 = 1;
            }
        }
        if (st->unk_24 != 0) {
            s32 found;
            s32 n;
            s32 i;
            void *mp;
            f32 w;
            *(vu0_q *)&u0.v.a = 0;
            u0.v.a.x = 7.5f;
            u0.v.a.z = 1.5f;
            found = 0;
            vec_rotate_by_matrix_us(&u0.v.a, &u0.v.a, (u8 *)o + 0xC0);
            vec_add_ab(&u0.v.b, &st->pos, &u0.v.a);
            if (st->unk_0C == 0 && st->unk_04 < 3 && st->zone != -1) {
                n = ball_damage_us(&u0.v.b, 0, D_001DDC38_sda, o->unk_B8, 0);
                if (n != 0) {
                    *(vu0_q *)&u0.v.c = 0;
                    u0.v.c.x = -1.0f;
                    u0.v.c.y = 1.0f;
                    u0.v.c.w = 5627.925f;
                    for (i = 0; i < n; i++) {
                        if (collision_sphere_hits_us[i]->oclass == 0x18BD) {
                            continue;
                        }
                        if (point_in_shape_group(&collision_sphere_hits_us[i]->position, st->zone) == 0) {
                            continue;
                        }
                        if (collision_sphere_hits_us[i]->oclass == 0) {
                            st->unk_0C = 1;
                        }
                        mp = &u1.m;
                        w = challenge_mode_active() != 0 ? challenge_mode_damage_by_level_us[D_001D545C_sda_0039BB50] : 1.0f;
                        damage_info_fill(mp, o, 0x10001, w, &u0.v.c);
                        u1.m.unk_1A = o->unk_AA;
                        u1.m.unk_18 = 0;
                        u1.m.unk_19 = 1;
                        found = 1;
                        damage_queue(collision_sphere_hits_us[i], &u1.m);
                    }
                }
            }
            if (found) {
                moby_play_sound_us(3, 0, o);
                if (st->unk_0C != 0) {
                    hero_play_sound(0x14, 0);
                    rumble_start_id(0x12, 0);
                    hero_us.unk_20E = 0x2D;
                }
            }
        }
        if (o->state == 5) {
            s32 cnt;
            s32 i;
            *(vu0_q *)&u0.v.a = 0;
            u0.v.a.x = 3.2f;
            u0.v.a.z = 1.5f;
            cnt = 0x4B;
            vec_rotate_by_matrix_us(&u0.v.a, &u0.v.a, (u8 *)o + 0xC0);
            vec_add_ba(&u0.v.a, &o->pos, &u0.v.a);
            if (20.0f < vec_distance_xy_us(&o->pos, &camera_transform_florana_us)) {
                cnt = 0x19;
            }
            for (i = 0; i < cnt; i++) {
                f32 spd;
                f32 ang;
                u8 *r;
                s32 k;
                spd = rand_range_us(0.25f, 1.5f) * 210000.0f;
                ang = rand_range_signed_us(0.0f, 0.06981317f);
                quaternion_from_axis_angle_us(&u1, (u8 *)o + 0xC0, angle_wrap((f32)i * 0.41887903f + ang));
                quat_rotate_vec_us(&u0.v.c, (u8 *)o + 0xE0, &u1);
                vec_add_ab(&u0.v.b, &u0.v.a, &u0.v.c);
                vec_scale_us(&u0.v.c, &u0.v.c, rand_range_us(3.0f, 5.0f) * 0.016666668f);
                k = rand_below_us(3) - 1;
                r = particle_spawn_flame(&u0.v.b, &u0.v.c, rand_int_us(40, 70), 0x7F7F7F, k, 0x40, 0, spd, spd, 0.0f, 0);
                if (r != 0) {
                    u8 pv = *particle_type_textures_florana_us.id;
                    r[3] = 0x44;
                    r[2] = pv;
                }
                if (rand_below_us(3) == 0) {
                    vec_scale_us(&u0.v.c, &u0.v.c, 4.0f);
                    vec_jitter_us(&u0.v.c, 0.033333335f);
                    particle_spawn_glare_us(&u0.v.b, &u0.v.c, rand_int_us(10, 20), 0.0f);
                }
            }
            if (sound_slot_active_for_moby(o, st->slot) != 0) {
                s32 h = st->slot;
                if (h != -1) {
                    struct SoundSlot *slot = (struct SoundSlot *)(sound_slots_base_us + (h << 7));
                    if (slot->owner == o && slot->state != 0) {
                        sound_stop_us(h);
                    }
                }
                st->slot = -1;
            }
            moby_play_sound_us(1, 0, o);
        }
        break;
    case 5:
        if (timer_tick_us(&st->unk_04)) {
            if (st->unk_0F != 0) {
                o->state = 3;
                st->unk_04 = 30;
            } else {
                o->state = 1;
            }
            if (sound_slot_active_for_moby(o, st->slot) != 0) {
                s32 h = st->slot;
                if (h != -1) {
                    struct SoundSlot *slot = (struct SoundSlot *)(sound_slots_base_us + (h << 7));
                    if (slot->owner == o && slot->state != 0) {
                        sound_stop_us(h);
                    }
                }
                st->slot = -1;
            }
        } else {
            if (sound_slot_active_for_moby(o, st->slot) == 0) {
                st->slot = moby_play_sound_us(2, 4, o);
            }
            *(vu0_q *)&u0.v.b = 0;
            u0.v.b.x = cosine_ease_us(0.0f, 4.6f, (f32)st->unk_04 * st->unk_08);
            u0.v.a = u0.v.b;
            vec_rotate_by_matrix_us(&u0.v.a, &u0.v.a, (u8 *)o + 0xC0);
            vec_add_ab(&o->pos, &st->pos, &u0.v.a);
        }
        if (st->unk_24 != 0 && st->unk_0C != 0) {
            if (st->unk_04 < 60) {
                if (st->unk_04 >= 41) {
                    f32 t;
                    hero_change_state_florana_us(0x74, 1);
                    ((LungingHeadTrapVars *)hero_us.body_moby)->unk_9C = -1;
                    t = 1.0f / (f32)(st->unk_04 - 40);
                    hero_us.unk_22D8 = 1.3f - t * 0.3f;
                    hero_us.hero_glow = t * 0.8f + 0.2f;
                    hero_us.unk_22D0 = 1.3f - t * 0.3f;
                    hero_us.unk_2888 = 1;
                } else {
                    hero_change_state_florana_us(0, 1);
                    ((LungingHeadTrapVars *)hero_us.body_moby)->unk_9C = 0;
                    hero_us.unk_2888 = 0;
                    st->unk_0C = 0;
                }
            } else {
                hero_change_state_florana_us(0x31, 1);
                ((LungingHeadTrapVars *)hero_us.body_moby)->unk_9C = -1;
                if (0.0f < vec3_dot_us((u8 *)o + 0xF0, &hero_us.rot.x)) {
                    hero_us.rot.z = angle_add_us(o->angle, 1.5707964f);
                } else {
                    hero_us.rot.z = angle_add_us(o->angle, -1.5707964f);
                }
                hero_us.hero_glow = 0.2f;
                hero_us.unk_22D8 = 1.3f;
                hero_us.unk_22D0 = 1.3f;
                hero_us.unk_2888 = 1;
            }
        }
        break;
    case 1:
        if (st->unk_0F != 0) {
            if (st->unk_0E == 0) {
                st->unk_04 = 0;
            } else if (st->unk_0E == 1) {
                st->unk_04 = 30;
            } else {
                st->unk_04 = 60;
            }
            o->state = 2;
            st->unk_0F = 0;
        }
        break;
    }
}
/* localdecomp:end func_L02_0039BB50 */

#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_05.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_05.h"
#include "names/levels/shared.h"
#include "names/variants/levels/05_daxx/weapons/lobbed_l05_shot_update.h"
#include "pvars/daxx.h"
#include "structs/daxx_records.h"
#include "structs/moby.h"
#include "structs/sound.h"
#include "structs/moby_types.h"

/* localdecomp:start func_L05_003619F0 */
#include "vu0.h"
__asm__(".extern D_L05_001DD9C4, 4");
__asm__(".extern D_L05_001DD9C8, 4");
__asm__(".extern D_L05_001DD9D0, 4");
__asm__(".extern D_L05_001DD9E0, 4");
__asm__(".extern D_L05_001DD9E4, 4");
__asm__(".extern D_L05_001DD9E8, 4");
__asm__(".extern D_L05_001DD9EC, 4");
__asm__(".extern D_L05_001DD9F0, 1");
__asm__(".extern D_L05_001DD9F4, 4");
__asm__(".extern D_L05_001DD9F8, 4");
__asm__(".extern D_L05_001DD9FC, 4");
__asm__(".extern D_L05_001DDA00, 4");
__asm__(".extern D_L05_001DDA04, 4");
__asm__(".extern D_L05_001DDA08, 4");
__asm__(".extern D_L05_001DDA0C, 4");
__asm__(".extern D_L05_001DDA10, 4");
__asm__(".extern D_L05_001DDA14, 4");
__asm__(".extern D_L05_001DDA18, 4");
__asm__(".extern D_L05_001DDA1C, 4");
__asm__(".extern D_L05_001DDA20, 4");
__asm__(".extern D_L05_001DDA24, 4");
extern f32 lobbed_shot_roll_speed;
extern f32 lobbed_shot_marker_spin_speed;
extern f32 lobbed_shot_blast_radius;
extern f32 lobbed_shot_burst_height;
extern s32 lobbed_shot_flash_life;
extern s32 lobbed_shot_ember_count;
extern s32 lobbed_shot_sprite_count;
extern u8 lobbed_shot_particle_alpha;
extern s32 lobbed_shot_particle_color;
extern f32 lobbed_shot_flash_size;
extern f32 lobbed_shot_flash_growth;
extern f32 lobbed_shot_ember_drag;
extern f32 lobbed_shot_ember_gravity;
extern f32 lobbed_shot_sprite_gravity;
extern f32 lobbed_shot_ember_speed;
extern f32 lobbed_shot_sprite_speed;
extern s32 lobbed_shot_particle_life;
extern f32 lobbed_shot_ember_size;
extern f32 lobbed_shot_sprite_size;
extern f32 lobbed_shot_scatter_radius;
extern f32 lobbed_shot_min_pitch_turns;
extern u8 *coll_hit_moby __attribute__((section(".data")));
extern u8 triple_beam_aim_offset_from[8];

extern void moby_set_state(s32, s32, s32);
extern s32 class_sound_play(s32, s32, void *, s32);
extern void moby_remove(void *);
extern void vec_jitter(void *, f32);
extern void moby_set_triggered(void *, s32);
extern void vec_cubic(void *, void *, void *, void *, void *, f32);
extern f32 angle_add(f32, f32);
extern f32 fast_atan2(f32, f32);
extern f32 vec_distance_xy(void *, void *);
extern f32 vec_length(void *);
extern void vec_set_length(void *, void *, f32);
extern f32 rand_range(f32, f32);
extern s32 rand_int(s32, s32);
extern s32 rand_below(s32);
extern f32 rand_angle(void);
extern void dir_from_angles(void *, f32, f32, f32);
extern void particle_spawn_smoke_puff(void *, void *, s32, s32, s32, s32, s32, s32);
extern void moby_list_coll_on(void);
extern void moby_list_coll_off(void);
extern s32 coll_line(void *, void *, s32, s32, s32);
extern void draw_callback_add(void *, void *);
extern void lobbed_shot_marker_draw(struct Moby *);
extern u8 *particle_spawn_ember(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
extern u8 *particle_spawn_sprite(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
extern void ball_damage_pushed(void *, void *, s32, f32, f32, f32, s32, s32, s32);

typedef struct {
    s32 owner;
    u8 *target;
    s16 timer;
    s16 pad_a;
    f32 t_per_frame;
    vu0_v4 end_point;
    vu0_v4 start_point;
    vu0_v4 unk_30;
    vu0_v4 unk_40;
    f32 spin;
    s32 burst_at_end;
    f32 damage;
} LobbedShotVars;

/* Update of the lobbed shot (class 0x169C): it flies along a cubic curve to its end point,
   trailing smoke and testing for collisions. On a hit, or on arrival when it has a target or the
   burst flag, it explodes into embers and sprites, damages what is around it and is removed. */
void lobbed_l05_shot_update(struct Moby *moby) {
    vu0_v4 point;
    vu0_v4 delta;
    vu0_v4 trail_point;
    vu0_v4 drift_axis; /* never written: retail reads its stack slot (sp+0x30) uninitialised too */
    vu0_v4 smoke_velocity;
    vu0_v4 random_dir;
    struct LobbedShotVars *shot;
    struct Moby *struck;
    s32 owner;
    s32 hit;
    s32 i;
    s32 j;

    shot = moby->pvar;
    switch (moby->state) {
    case 0:
        moby_set_state((s32)moby, 1, -1);
        class_sound_play(0, 4, moby, 0x169C);
        break;
    case 1:
        if (moby->position.z < 0.0f) {
            /* BUG: no return here: the removed shot goes on for the rest of the frame. */
            moby_remove(moby);
        }
        if (--shot->timer <= 0 && (shot->target != 0 || shot->burst_at_end == 1)) {
            point = shot->end_point;
            vec_jitter(&point, 0.045f);
            if (shot->target != 0) {
                moby_set_triggered(shot->target, 1);
            }
            moby_set_state((s32)moby, 2, -1);
            break;
        }
        point = moby->position;
        vec_cubic(&moby->position, &shot->end_point, &shot->unk_20, &shot->unk_30, &shot->bow,
                          (f32)shot->timer * shot->t_per_frame);
        vec_sub_ba(&delta, &moby->position, &point);
        shot->spin = angle_add(shot->spin, lobbed_shot_marker_spin_speed * 0.017453292f * 0.020000001f);
        moby->rotation.x = angle_add(moby->rotation.x, lobbed_shot_roll_speed * 0.017453292f * 0.020000001f);
        moby->rotation.z = fast_atan2(delta.x, delta.y);
        moby->rotation.y = -fast_atan2(vec_distance_xy(&point, &moby->position), delta.z);
        *(vu0_q *)&random_dir = 0;
        random_dir.x = rand_range(-1.0f, 1.0f);
        random_dir.y = rand_range(-1.0f, 1.0f);
        random_dir.z = rand_range(-1.0f, 1.0f);
        smoke_velocity = random_dir;
        vec_set_length(&smoke_velocity, &smoke_velocity, rand_range(0.1f, 0.2f) * 0.020000001f);
        /* BUG: drift_axis is never set, so the trail goes in a direction that was left on the
           stack. */
        vec_set_length(&trail_point, &drift_axis, -rand_range(0.002f, 0.020000001f));
        vec_add_ba(&smoke_velocity, &smoke_velocity, &trail_point);
        vec_set_length(&trail_point, &drift_axis, rand_range(0.0f, 1.0f) * vec_length(&delta));
        vec_add_ab(&trail_point, &trail_point, &moby->position);
        particle_spawn_smoke_puff(&trail_point, &smoke_velocity, 0x6F00AFFF, 0x100000FF, (rand_int(0x1C, 0x28) * 5 + 2) / 6, 0x28, rand_int(0x28, 0x46), 1);
        owner = shot->owner;
        moby_list_coll_on();
        hit = coll_line(&point, &moby->position, 0, owner, 0);
        if (hit != 0) {
            struck = coll_hit_moby;
            if (struck != 0 && struck->oclass == 0x186D && struck->state != 2 && struck->state != 5) {
                struck->state = 4;
            }
        }
        moby_list_coll_off();
        if (hit != 0) {
            if (shot->target != 0 && coll_hit_moby == shot->target) {
                moby_set_triggered(coll_hit_moby, 1);
            }
            moby_set_state((s32)moby, 2, -1);
        } else if (shot->target != 0 || shot->burst_at_end == 1) {
            draw_callback_add(lobbed_shot_marker_draw, moby);
        }
        break;
    case 2:
        /* State 2 is the explosion. */
        class_sound_play(1, 0, moby, 0x169C);
        point = moby->position;
        point.z += lobbed_shot_burst_height;
        particle_spawn_ember(&point, triple_beam_aim_offset_from, (lobbed_shot_flash_life * 5 + 2) / 6, lobbed_shot_particle_alpha, lobbed_shot_particle_color, 0,
                          lobbed_shot_flash_size * 210000.0f, lobbed_shot_flash_size * lobbed_shot_flash_growth, 0.0f,
                          lobbed_shot_ember_gravity * 0.00040000002f, 0.0f);
        for (i = 0; i < lobbed_shot_ember_count; i++) {
            delta = point;
            vec_jitter(&delta, lobbed_shot_scatter_radius);
            dir_from_angles(&trail_point, lobbed_shot_ember_speed * 0.020000001f, rand_angle(), rand_range(lobbed_shot_min_pitch_turns * 3.1415927f, 3.1415927f));
            particle_spawn_ember(&delta, &trail_point, (lobbed_shot_particle_life * 5 + 2) / 6, lobbed_shot_particle_alpha, lobbed_shot_particle_color, rand_below(2) ? -1 : 1,
                              lobbed_shot_ember_size * 210000.0f, 0.0f, lobbed_shot_ember_drag, lobbed_shot_ember_gravity * 0.00040000002f, 0.0f);
        }
        for (j = 0; j < lobbed_shot_sprite_count; j++) {
            delta = point;
            vec_jitter(&delta, lobbed_shot_scatter_radius);
            dir_from_angles(&trail_point, lobbed_shot_sprite_speed * 0.020000001f, rand_angle(), rand_range(lobbed_shot_min_pitch_turns * 3.1415927f, 3.1415927f));
            particle_spawn_sprite(&delta, &trail_point, (lobbed_shot_particle_life * 5 + 2) / 6, lobbed_shot_particle_color, rand_below(2) ? -1 : 1, lobbed_shot_particle_alpha, 0, lobbed_shot_sprite_size * 210000.0f,
                              lobbed_shot_sprite_size * 0.5f * 210000.0f, lobbed_shot_sprite_gravity * 0.00040000002f, 0);
        }
        ball_damage_pushed(moby, &moby->position, 0x08000001, lobbed_shot_blast_radius, shot->damage, 1.0f, 0, 1, 0);
        moby_remove(moby);
        break;
    }
}
/* localdecomp:end func_L05_003619F0 */

/* localdecomp:start func_L05_00362148 */
#include "vu0.h"
__asm__(".extern D_L05_001DD9C0, 4");
__asm__(".extern D_L05_001DD9D4, 4");
extern f32 lobbed_shot_scale;
extern f32 lobbed_shot_curve_pull;
extern struct Moby *moby_spawn(s32, s32);
extern void moby_update_bounds(struct Moby *);
extern void vec_scale(void *, void *, f32);

/* Spawns a lobbed shot from start to end that takes flight_frames frames, shaping the two
   control points of its curve from the horizontal and vertical offsets. Returns the new moby, or
   0. */
struct Moby *lobbed_shot_spawn(struct Moby *owner, vu0_v4 *start, vu0_v4 *end, s32 target, s32 flight_frames, u8 burst_at_end, f32 damage) {
    struct Moby *moby;
    struct LobbedShotSpawnVars *pvars;
    vu0_v4 offset;
    moby = moby_spawn(0x169C, 0x80);
    if (moby != 0) {
        pvars = moby->pvar;
        moby->update_dist = 0xFF;
        moby->state = 0;
        moby->draw_dist = 0xFF;
        moby->in_view = 1;
        pvars->target = target;
        pvars->owner = (s32)owner;
        moby->position = *start;
        *(vu0_q *)&moby->rotation = *(vu0_q *)&owner->rotation;
        moby->scale = lobbed_shot_scale;
        pvars->unk_0C = 1.0f / (f32)flight_frames;
        pvars->burst_at_end = burst_at_end;
        pvars->damage = damage;
        pvars->flight_frames = flight_frames;
        pvars->unk_50 = 0;
        pvars->unk_20 = *start;
        *(vu0_q *)&pvars->unk_10 = *(vu0_q *)end;
        vec_sub_ba(&offset, &pvars->unk_10, &pvars->unk_20);
        offset.z = 0;
        vec_scale(&offset, &offset, lobbed_shot_curve_pull);
        vec_add_ba(&pvars->unk_30[16], &pvars->unk_20, &offset);
        vec_set_length(&offset, &offset, -1.0f);
        offset.z = pvars->unk_10.z - pvars->unk_20.z;
        vec_add_ab(&pvars->unk_30[0], &pvars->unk_10, &offset);
        moby_update_bounds(moby);
    }
    return moby;
}
/* localdecomp:end func_L05_00362148 */

/* localdecomp:start func_L05_003622D0 */
typedef struct {
    vu0_v4 m[4];
    s32 c[4];
    f32 unk_50, unk_54, unk_58, unk_5C, unk_60, unk_64, unk_68, unk_6C;
    long unk_70, tex0, unk_80, unk_88;
} CutscenePlaybackState;
__asm__(".extern D_L05_001DD9CC, 4");
__asm__(".extern D_L05_001DD9D8, 4");
__asm__(".extern D_L05_001DD9DC, 4");
extern f32 lobbed_shot_marker_half_size;
extern s32 lobbed_shot_marker_color_from;
extern s32 lobbed_shot_marker_color_to;
extern void mat4_identity(void *);
extern long fx_tex0(s32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern s32 colour_lerp(s32, s32, f32);
extern void fx_quad_draw(void *, void *, s32);

/* Draw callback of the lobbed shot: draws a spinning square around its end point, whose size is
   fixed and whose color blends as the shot gets closer. */
void lobbed_shot_marker_draw(struct Moby *moby) {
    CutscenePlaybackState quad;
    vu0_v4 matrix[4];
    struct LobbedShotVars *pvars;
    s32 i;
    f32 progress;
    f32 sin_spin;
    f32 cos_spin;
    f32 blend;
    f32 x;
    f32 y;

    pvars = moby->pvar;
    progress = 1.0f - (f32)pvars->timer * pvars->t_per_frame;
    mat4_identity(matrix);
    quad.tex0 = fx_tex0(0x27);
    quad.unk_80 = 0xFF9000000260L;
    quad.unk_88 = 0x8000000048L;
    quad.unk_70 = 0;
    sin_spin = fast_cos(pvars->spin);
    cos_spin = fast_sin(pvars->spin);
    for (i = 0; i < 4; i++) {
        blend = progress * 1.5f;
        quad.unk_50 = 0.0f;
        quad.unk_54 = 0.0f;
        quad.unk_58 = 0.0f;
        quad.unk_5C = 1.0f;
        quad.unk_60 = 1.0f;
        quad.unk_64 = 0.0f;
        quad.unk_68 = 1.0f;
        quad.unk_6C = 1.0f;
        if (blend > 1.0f) {
            blend = 1.0f;
        }
        quad.c[i] = colour_lerp(lobbed_shot_marker_color_from, lobbed_shot_marker_color_to, blend);
        x = -1.0f;
        quad.m[i] = pvars->end_point;
        if ((i & 1) == 0) {
            x = 1.0f;
        }
        y = (i >= 2) ? -1.0f : 1.0f;
        quad.m[i].x += (x * sin_spin - y * cos_spin) * lobbed_shot_marker_half_size;
        quad.m[i].y += (y * sin_spin + x * cos_spin) * lobbed_shot_marker_half_size;
    }
    fx_quad_draw(&quad, matrix, 0);
}
/* localdecomp:end func_L05_003622D0 */

/* localdecomp:start func_L05_003624B0 */
__asm__(".extern D_L05_001DDA28, 4");
__asm__(".extern D_L05_001DDA2C, 4");
__asm__(".extern D_L05_001DDA30, 4");
__asm__(".extern D_L05_001DDA34, 4");
extern f32 tether_link_length;
extern f32 tether_link_gravity;
extern f32 tether_link_stiffness_first;
extern f32 tether_link_stiffness_second;
void moby_links_init(struct Moby *);
extern f32 angle_sub(f32, f32);


/* Update of a moby placed between the two mobys linked in its pvars. Depending on the flag at
   pvars +0x10 it either rides on the second linked moby's source (or is pulled toward a fixed
   distance from both, sagging), turning toward the other one, or it copies the placement of
   whichever linked moby has class 0x16C7. */
void tether_link_update(struct Moby *moby) {
    vu0_v4 offset_a;
    vu0_v4 offset_b;
    vu0_v4 step;
    struct DaxxRopeLinkVars *pvars;
    struct DaxxRopeLinkLinked *linked;
    f32 horizontal;
    f32 angle;

    moby_links_init(moby);
    pvars = moby->pvar;
    if (moby->state != 1) {
        return;
    }
    if (pvars->unk_10 == 0) {
        linked = pvars->linked_8;
        if ((*(u8 **)&linked->bsphere[104])[0x10] == 1) {
            vec_set_length(&offset_a, &linked->matrix, tether_link_length);
            vec_add_ba(&moby->position, (u8 *)pvars->linked_8 + 0x10, &offset_a);
            horizontal = vec_distance_xy(&moby->position, (u8 *)pvars->linked_C + 0x10);
            angle = fast_atan2(horizontal, ((struct Moby *)pvars->linked_C)->position.z - moby->position.z);
            moby->rotation.y = angle_add(moby->rotation.y, angle_sub(-angle, moby->rotation.y) * 0.1f);
            angle = fast_atan2(((struct Moby *)pvars->linked_C)->position.x - moby->position.x,
                                ((struct Moby *)pvars->linked_C)->position.y - moby->position.y);
            moby->rotation.z = angle_add(moby->rotation.z, angle_sub(angle, moby->rotation.z) * 0.1f);
        } else {
            vec_sub_ba(&offset_a, (u8 *)pvars->linked_C + 0x10, &moby->position);
            vec_set_length(&offset_a, &offset_a, (vec_length(&offset_a) - tether_link_length) * tether_link_stiffness_second);
            vec_sub_ba(&offset_b, (u8 *)pvars->linked_8 + 0x10, &moby->position);
            vec_set_length(&offset_b, &offset_b, (vec_length(&offset_b) - tether_link_length) * tether_link_stiffness_first);
            vec_add_ba(&step, &offset_a, &offset_b);
            step.z -= tether_link_gravity * 0.00040000002f;
            vec_add_ab(&moby->position, &moby->position, &step);
            horizontal = vec_distance_xy(&moby->position, (u8 *)pvars->linked_C + 0x10);
            angle = fast_atan2(horizontal, ((struct Moby *)pvars->linked_C)->position.z - moby->position.z);
            moby->rotation.y = angle_add(moby->rotation.y, angle_sub(-angle, moby->rotation.y) * 0.1f);
            angle = fast_atan2(((struct Moby *)pvars->linked_C)->position.x - moby->position.x,
                                ((struct Moby *)pvars->linked_C)->position.y - moby->position.y);
            moby->rotation.z = angle_add(moby->rotation.z, angle_sub(angle, moby->rotation.z) * 0.1f);
        }
    } else {
        linked = pvars->linked_C;
        if (linked->oclass == 0x16C7) {
            vec_set_length(&offset_a, &linked->unk_D0, tether_link_length);
            vec_add_ba(&moby->position, (u8 *)pvars->linked_C + 0x10, &offset_a);
            moby->rotation = ((struct Moby *)pvars->linked_C)->rotation;
            moby->rotation.y = angle_add(moby->rotation.y, 1.5707964f);
        }
        if (((struct TetherLinkLinked8 *)pvars->linked_8)->oclass == 0x16C7) {
            *(vu0_q *)&moby->position = ((DaxxRopeLinkVarsLinked8 *)pvars->linked_8)->unk_10;
            *(vu0_q *)&moby->rotation = ((DaxxRopeLinkVarsLinked8 *)pvars->linked_8)->unk_F0;
            moby->rotation.z = angle_add(moby->rotation.z, 1.5707964f);
        }
    }
}
/* localdecomp:end func_L05_003624B0 */

/* localdecomp:start func_L05_003627A0 */
extern u8 *moby_array;
extern u8 *moby_array_sda;
__asm__(".extern D_L05_001DFB9C, 16");
__asm__(".extern D_001DFB9C_sda, 4");

/* On the first frame, turns the two moby indices in the pvars into moby pointers at +8 and +0xC
   (0 for index -1) and moves to state 1. */
void moby_links_init(struct Moby *moby) {
    struct DaxxRopeLinkVars *pvars;
    s32 index;

    if (moby->state == 0) {
        pvars = moby->pvar;
        index = pvars->unk_00;
        pvars->linked_8 = 0;
        pvars->linked_C = 0;
        if (index != -1) {
            pvars->linked_8 = moby_array + (index << 8);
        }
        index = pvars->unk_04;
        if (index != -1) {
            pvars->linked_C = moby_array_sda + (index << 8);
        }
        moby_set_state((s32) moby, 1, -1);
    }
}
/* localdecomp:end func_L05_003627A0 */

/* localdecomp:start func_L05_00362810 */
typedef struct P_362810 {
    f32 goal_z;
    s32 z_speed;
    f32 rise_height;
    s32 sound_slot;
} P_362810;


struct S_362968;
void moby_rise_init(struct Moby *a0);
s32 moby_play_sound(void *, s32, void *);
void sound_stop(s32);
void approach_eased(f32 *, void *, f32, f32, f32, f32);

extern u8 sound_slots_base[];
__asm__(".extern D_001A30B0, 16");
extern f32 D_001DDA38_sda;
extern f32 D_001DDA3C_sda;
__asm__(".extern D_001DDA38_sda, 4");
__asm__(".extern D_001DDA3C_sda, 4");

/* Update of a rising moby: in state 2 it accelerates its height toward the goal while holding a
   looping sound, then stops the sound and moves to state 3. */
void moby_rise_update(struct Moby *moby) {
    P_362810 *pvars;
    struct SoundSlot *slot;
    s32 sound;
    s32 state;
    f32 acceleration;
    f32 max_speed;

    moby_rise_init(moby);
    pvars = moby->pvar;
    state = moby->state;
    if (state != 2) {
        if (state < 3) {
            if (state == 1) {
                moby_set_state((s32) moby, 2, -1);
            }
        }
    } else {
        if (moby->position.z < pvars->goal_z) {
            if (pvars->sound_slot == -1) {
                pvars->sound_slot = moby_play_sound(0, 4, moby);
            } else {
                slot = (struct SoundSlot *)(sound_slots_base + (pvars->sound_slot << 7));
                if (slot->owner != moby || slot->state == 0) {
                    pvars->sound_slot = moby_play_sound(0, 4, moby);
                }
            }
            acceleration = D_001DDA38_sda * 1.44f;
            max_speed = D_001DDA3C_sda * 1.2f;
            approach_eased(&moby->position.z, &pvars->z_speed, pvars->goal_z, acceleration, acceleration, max_speed);
        } else {
            sound = pvars->sound_slot;
            if (sound != -1) {
                slot = (struct SoundSlot *)(sound_slots_base + (sound << 7));
                if (slot->owner == moby && slot->state != 0) {
                    sound_stop(sound);
                }
            }
            pvars->sound_slot = -1;
            moby_set_state((s32) moby, 3, -1);
        }
    }
}
/* localdecomp:end func_L05_00362810 */

/* localdecomp:start func_L05_00362968 */
typedef struct MobyRiseVars {
    f32 goal_z;
    s32 z_speed;
    f32 rise_height;
    s32 sound_slot;
} MobyRiseVars;

typedef struct S_362968 {
    char pad0[0x18];
    f32 z;
    char pad1[0x20 - 0x1C];
    u8 state;
    char pad2[0x68 - 0x21];
    MobyRiseVars *pvars;
} S_362968;

s32 moby_set_state_00362968(void *, s32, s32);

/* First-frame setup of the rising moby: the goal height is the current height plus the rise in
   its pvars, with no speed and no sound yet; moves to state 1. */
void moby_rise_init(struct Moby *moby) {
    MobyRiseVars *pvars;
    f32 goal;
    f32 rise;

    pvars = moby->pvar;
    if (moby->state == 0) {
        rise = pvars->rise_height;
        pvars->sound_slot = -1;
        goal = moby->position.z + rise;
        pvars->z_speed = 0;
        pvars->goal_z = goal;
        moby_set_state_00362968(moby, 1, -1);
    }
}
/* localdecomp:end func_L05_00362968 */

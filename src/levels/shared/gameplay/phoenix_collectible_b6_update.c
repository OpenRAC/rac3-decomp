#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_03.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_03.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l03_001dfa80.h"
#include "names/variants/levels/shared/gameplay/phoenix_collectible_b6_update.h"
#include "pvars/shared_gameplay.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/shared_gameplay_records.h"
#include "vu0.h"
#include "structs/globals_gameplay.h"
#include "structs/gameplay_types.h"
#include "structs/cuboid.h"
#include "structs/stream.h"
#include "structs/globals_system.h"

/* localdecomp:start func_L03_003C5460 */
extern struct Hero hero;
extern u8 mirror_mode_enabled;
extern s32 phoenix_collectible_pickup_active;
extern StreamState sound_stream_state;
extern void moby_update_bounds(void *);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern f32 angle_add(f32, f32);
extern f32 angle_sub(f32, f32);
extern void fade_to_black(s32);
extern void hero_restore_character(s32);
extern void hero_teleport(void *, void *, s32, s32);
extern void moby_play_sound(s32, s32, void *);
extern void camera_scripted_set(s32, void *, void *, s32, s32, s32);
extern void camera_scripted_set_position(s32, void *);
extern void camera_scripted_set_angles(s32, void *);
extern void moby_anim_blend(void *, s32, s32, s32);
extern void hero_anim_set(s32, s32, f32);
extern void stream_voice_request(s32, s32);
extern void stream_voice_play_preloaded(void);
/* Starts picking up the collectible: stands the hero 2.5 units in front of its home point facing
   it, sets up a scripted camera to one side, moves the moby to the hero, starts its sequence 1
   and the hero's animation 0x66, and switches the moby to state 2 with a 50-frame timer. */
void phoenix_collectible_b6_pickup_start(struct Moby *moby) {
    struct PhoenixCollectibleB6Vars *pvars = moby->pvar;
    f32 hero_spot[4];
    f32 hero_angles[4];
    f32 camera_pos[4];
    f32 camera_angles[4];
    struct Hero *ratchet;
    moby->collision = 0;
    moby_update_bounds(moby);
    hero_spot[0] = fast_cos(pvars->position.w) * 2.5f;
    hero_spot[1] = fast_sin(pvars->position.w) * 2.5f;
    hero_spot[2] = 0.0f;
    vec_add_ab(hero_spot, hero_spot, &pvars->position);
    qzero(hero_angles);
    hero_angles[2] = angle_add(pvars->position.w, 3.1415927f);
    fade_to_black(8);
    ratchet = &hero;
    if (ratchet->body_kind == 3) {
        hero_restore_character(0);
    }
    hero_teleport(hero_spot, hero_angles, 0x74, 0);
    moby_play_sound(0, 0, moby);
    camera_pos[0] = fast_cos(pvars->position.w) * 1.25f;
    camera_pos[1] = fast_sin(pvars->position.w) * 1.25f;
    camera_pos[2] = 0.0f;
    camera_pos[0] = camera_pos[0] + fast_cos(angle_add(pvars->position.w, 1.5707964f)) * 4.0f;
    camera_pos[1] = camera_pos[1] + fast_sin(angle_add(pvars->position.w, 1.5707964f)) * 4.0f;
    vec_add_ab(camera_pos, camera_pos, &pvars->position);
    camera_pos[2] = camera_pos[2] + 1.0f;
    qzero(camera_angles);
    camera_angles[2] = angle_sub(pvars->position.w, 1.3962633609771729f);
    camera_scripted_set(0, camera_pos, camera_angles, 1, 0, 0);
    camera_scripted_set_position(0, camera_pos);
    camera_scripted_set_angles(0, camera_angles);
    moby->position = ratchet->pos;
    moby->rotation = ratchet->rot;
    if (moby->cur_seq != 1) {
        moby_anim_blend(moby, 1, 0, 0);
    }
    hero_anim_set(0x66, 0, 0.0f);
    if (mirror_mode_enabled != 0) {
        moby->mode_flags |= 0x8000;
    }
    ratchet->no_hold = 1;
    phoenix_collectible_pickup_active = 1;
    moby->state = 2;
    pvars->timer = 0x32;
    if (sound_stream_state.channels[1].handle == 0) {
        if (sound_stream_state.voice_request == -1 && sound_stream_state.channels[2].handle == 0) {
            stream_voice_request(0xEB8, 0);
        }
    }
    if (sound_stream_state.channels[1].state == 0 && sound_stream_state.channels[2].state == 3 && sound_stream_state.channels[2].track < 0x1B58) {
        stream_voice_play_preloaded();
    }
}
/* localdecomp:end func_L03_003C5460 */

/* localdecomp:start func_L03_003C5760 */
typedef struct {
    /* 0x00 */ s32 pad[0x14 / 4];
    /* 0x14 */ s32 cuboid_index;
    /* 0x18 */ s32 cuboid_index2;
} PhoenixCollectibleB6CameraPvars;
extern Cuboid *cuboids;
extern f32 moby_anim_frame_number(void *);
extern void vec3_lerp(f32 *, f32 *, f32 *, f32);
/* Moves the scripted camera during the pickup, driven by the moby's animation frame out of 170:
   it blends between the two cuboids named in pvars +0x14 and +0x18, or, when either is -1,
   swings in an arc of radius 5 round the hero. */
void phoenix_collectible_b6_camera_move(struct Moby *moby) {
    PhoenixCollectibleB6CameraPvars *pvars = moby->pvar;
    f32 camera_pos[4];
    f32 camera_angles[4];
    f32 start_angles[4];
    f32 end_angles[4];
    f32 progress;
    f32 frame;
    if (moby->prev_seq == 1) {
        frame = moby_anim_frame_number(moby);
    } else {
        frame = 170.0f;
    }
    progress = frame / 170.0f;
    if (pvars->cuboid_index == -1 || pvars->cuboid_index2 == -1) {
        struct Hero *h = &hero;
        f32 yaw = angle_add(progress * DEG_TO_RAD(30.0f) - DEG_TO_RAD(25.0f), h->rot.z);
        camera_pos[0] = fast_cos(yaw) * 5.0f;
        camera_pos[1] = fast_sin(yaw) * 5.0f;
        camera_pos[2] = 0.0f;
        vec_add_ba(camera_pos, camera_pos, &h->pos);
        camera_pos[2] = camera_pos[2] + 1.0f;
        qzero(camera_angles);
        camera_angles[2] = angle_add(yaw, 3.14159f);
        camera_angles[1] = progress * -0.17f;
    } else {
        vec3_lerp(camera_pos, (f32 *)((u8 *)cuboids + (pvars->cuboid_index << 7) + 0x30), (f32 *)((u8 *)cuboids + (pvars->cuboid_index2 << 7) + 0x30), progress);
        *(vu0_q *)start_angles = *(vu0_q *)&cuboids[pvars->cuboid_index].angles;
        *(vu0_q *)end_angles = *(vu0_q *)&cuboids[pvars->cuboid_index2].angles;
        camera_angles[2] = angle_add(angle_sub(end_angles[2], start_angles[2]) * progress, start_angles[2]);
        camera_angles[1] = angle_add(angle_sub(end_angles[1], start_angles[1]) * progress, start_angles[1]);
        camera_angles[0] = angle_add(angle_sub(end_angles[0], start_angles[0]) * progress, start_angles[0]);
    }
    camera_scripted_set_position(0, camera_pos);
    camera_scripted_set_angles(0, camera_angles);
}
/* localdecomp:end func_L03_003C5760 */

/* localdecomp:start func_L03_003C5968 */
extern s32 level_current;
extern f32 phoenix_collectible_b6_pickup_radius;
__asm__(".extern D_L03_001DEDB0, 4");
extern s32 D_L03_001DF6B8;
__asm__(".extern D_L03_001DF6B8, 16");
extern f32 coll_hit_point_z[];
extern u8 story_flag_b6[];
extern u8 hero_position[];
extern u16 help_slots[];
extern s32 coll_line(void *, void *, s32, void *, s32);
extern f32 rand_angle(void);
extern void moby_set_state(void *, s32, s32);
extern f32 vec_distance(void *, void *);
extern void phoenix_collectible_b6_glow_draw(void *);
extern void moby_bob(void *, void *, void *, f32, f32, f32);
extern s32 rand_below(s32);
extern s32 timer_tick(void *);
extern void camera_end_current(s32, s32);
extern void phoenix_collectible_b6_sparkle_burst(void *, s32);
extern void message_show(s32, s32, s32);
extern void objectives_refresh_all(void);
extern s32 autosave_request(s32, s32);
extern void help_show(s32, s32);
extern void moby_sounds_stop(void *, s32);
extern void moby_remove(void *);

/* Updates one of a set of spinning, bobbing collectibles that are also put on show on the
   Starship Phoenix (level 3), probably trophies; `story_flag_b6` records that this one was taken. In
   a level it starts the pickup (`phoenix_collectible_b6_pickup_start`) when the hero is near, then holds itself to
   the hero, shows message 0x12AD and deletes itself; on the Phoenix it only appears once taken. */
void phoenix_collectible_b6_update(struct Moby *moby) {
    struct PhoenixCollectibleB6Vars *pvars = moby->pvar;
    vu0_q probe[2];
    s32 i;
    u16 flags;

    if (pvars == 0) {
        return;
    }
    if (level_current != 3) {
        if (moby->state == 0) {
            if (story_flag_b6[0] != 0) {
                moby_remove(moby);
                return;
            }
            pvars->position = moby->position;
            pvars->position.w = moby->rotation.z;
            probe[0] = *(vu0_q *)&moby->position;
            probe[1] = probe[0];
            ((f32 *)&probe[1])[2] = ((f32 *)&probe[1])[2] + 1.0f;
            ((f32 *)&probe[0])[2] = ((f32 *)&probe[0])[2] - 1.0f;
            if (coll_line(&probe[1], &probe[0], 2, moby, 0) != 0) {
                moby->position.z = coll_hit_point_z[0] + 0.5f;
            }
            moby->rotation.x = rand_angle();
            moby->rotation.y = rand_angle();
            moby->rotation.z = rand_angle();
            moby->rotation.w = rand_angle();
            pvars->position_z = moby->position.z;
            moby_set_state(moby, 1, -1);
        } else if (moby->state == 1) {
            if (vec_distance(hero_position, &moby->position) <= phoenix_collectible_b6_pickup_radius) {
                phoenix_collectible_b6_pickup_start(moby);
            }
        }
        if (moby->state == 1) {
            moby->rotation.x = angle_add(moby->rotation.x, 0.041887905f);
            moby->rotation.y = angle_add(moby->rotation.y, 0.013962635f);
            moby->rotation.z = angle_add(moby->rotation.z, 0.0069813174f);
            moby->rotation.w = angle_add(moby->rotation.w, 0.03141593f);
            phoenix_collectible_b6_glow_draw(moby);
            moby_bob(moby, pvars, pvars->offset, 0.25f, 0.02792527f, pvars->position_z);
            moby->state_time = 0;
        } else if (moby->state == 2) {
            struct StreamState *a = (struct StreamState *)&sound_stream_state;
            struct Hero *h1;
            struct Hero *h2;
            if (a->unk_76 == 0) {
                if (a->unk_9E == 3 && a->sound_id < 0x1B58) {
                    stream_voice_play_preloaded();
                }
            }
            D_L03_001DF6B8 = 1;
            h1 = &hero;
            h1->invulnerable_frames = 3;
            phoenix_collectible_b6_camera_move(moby);
            moby->position = h1->pos;
            moby->rotation = h1->rot;
            if (moby->prev_seq == 1) {
                if (rand_below(10) == 0) {
                    phoenix_collectible_b6_glow_draw(moby);
                }
                if (moby->anim_flags & 2) {
                    if (moby->cur_seq != 0) {
                        moby_anim_blend(moby, 0, 0, 0);
                    }
                    moby->in_view = 0;
                    moby->mode_flags |= 1;
                    for (i = 3; i >= 0; i--) {
                        phoenix_collectible_b6_glow_draw(moby);
                    }
                }
            }
            h2 = &hero;
            if (h2->anim_flags & 2) {
                hero_anim_set(0, 0, 25.0f);
            }
            if (moby->prev_seq == 0) {
                if (timer_tick(&pvars->timer) != 0) {
                    phoenix_collectible_pickup_active = 0;
                    hero_teleport(&h2->pos, &h2->rot, 0, 0);
                    camera_end_current(0, 0);
                    moby_play_sound(0, 0, moby);
                    phoenix_collectible_b6_sparkle_burst(&moby->position, 10);
                    message_show(0x12AD, 0x1A1, 0);
                    story_flag_b6[0] = 1;
                    objectives_refresh_all();
                    autosave_request(0, -1);
                    if (help_slots[(0x8000 + 0x4540) / 2] == 0) {
                        help_show(0x1070, 0xDF);
                    }
                    moby->collision = 0;
                    moby->mode_flags = (moby->mode_flags | 0x41) & 0xEFFF;
                    moby_sounds_stop(moby, 1);
                    moby_remove(moby);
                }
            }
        }
    } else {
        if (moby->state == 0) {
        moby->state = 1;
        if (story_flag_b6[0] == 0) {
            moby->mode_flags = (moby->mode_flags | 0x41) & 0xEFFF;
            moby->collision = 0;
            moby_sounds_stop(moby, 1);
        } else {
            struct MobyClass *o;
            moby->rotation.y = angle_add(moby->rotation.y, 1.5707964f);
            moby->position.z = moby->position.z + 0.35f;
            flags = moby->mode_flags & 0xFFBE;
            o = moby->pclass;
            moby->mode_flags = flags;
            moby->mode_flags = flags | (o->mode_flags & 0x1000);
            moby->collision = o->collision;
        }
        }
    }
}
/* localdecomp:end func_L03_003C5968 */

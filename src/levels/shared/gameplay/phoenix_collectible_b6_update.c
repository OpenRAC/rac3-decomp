#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_03.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_03.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l03_001dfa80.h"
#include "names/variants/levels/shared/gameplay/phoenix_collectible_b6_update.h"
#include "vu0.h"

/* localdecomp:start func_L03_003C5460 */
typedef int u128_t __attribute__((mode(TI)));
typedef struct { u8 pad[0x24]; s32 i24; u8 pad28[0x6C - 0x28]; s32 i6C; u8 pad70[6]; s16 h76; u8 pad78[0x94 - 0x78]; s32 i94; s16 h98; u8 pad9A[4]; s16 h9E; } PhoenixCollectibleSoundState;
extern u8 hero[];
extern u8 mirror_mode_enabled;
extern s32 phoenix_collectible_pickup_active;
extern PhoenixCollectibleSoundState sound_stream_state;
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
void phoenix_collectible_b6_pickup_start(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    f32 hero_spot[4];
    f32 hero_angles[4];
    f32 camera_pos[4];
    f32 camera_angles[4];
    u8 *ratchet;
    *(s32 *)(moby + 0x98) = 0;
    moby_update_bounds(moby);
    hero_spot[0] = fast_cos(*(f32 *)(pvars + 0x2C)) * 2.5f;
    hero_spot[1] = fast_sin(*(f32 *)(pvars + 0x2C)) * 2.5f;
    hero_spot[2] = 0.0f;
    vec_add_ab(hero_spot, hero_spot, pvars + 0x20);
    qzero(hero_angles);
    hero_angles[2] = angle_add(*(f32 *)(pvars + 0x2C), 3.1415927f);
    fade_to_black(8);
    ratchet = hero;
    if (ratchet[0x25E4] == 3) {
        hero_restore_character(0);
    }
    hero_teleport(hero_spot, hero_angles, 0x74, 0);
    moby_play_sound(0, 0, moby);
    camera_pos[0] = fast_cos(*(f32 *)(pvars + 0x2C)) * 1.25f;
    camera_pos[1] = fast_sin(*(f32 *)(pvars + 0x2C)) * 1.25f;
    camera_pos[2] = 0.0f;
    camera_pos[0] = camera_pos[0] + fast_cos(angle_add(*(f32 *)(pvars + 0x2C), 1.5707964f)) * 4.0f;
    camera_pos[1] = camera_pos[1] + fast_sin(angle_add(*(f32 *)(pvars + 0x2C), 1.5707964f)) * 4.0f;
    vec_add_ab(camera_pos, camera_pos, pvars + 0x20);
    camera_pos[2] = camera_pos[2] + 1.0f;
    qzero(camera_angles);
    camera_angles[2] = angle_sub(*(f32 *)(pvars + 0x2C), 1.3962633609771729f);
    camera_scripted_set(0, camera_pos, camera_angles, 1, 0, 0);
    camera_scripted_set_position(0, camera_pos);
    camera_scripted_set_angles(0, camera_angles);
    *(u128_t *)(moby + 0x10) = *(u128_t *)(ratchet + 0x80);
    *(u128_t *)(moby + 0xF0) = *(u128_t *)(ratchet + 0x90);
    if (moby[0x43] != 1) {
        moby_anim_blend(moby, 1, 0, 0);
    }
    hero_anim_set(0x66, 0, 0.0f);
    if (mirror_mode_enabled != 0) {
        *(u16 *)(moby + 0x34) |= 0x8000;
    }
    ratchet[0x25F0] = 1;
    phoenix_collectible_pickup_active = 1;
    moby[0x20] = 2;
    *(s32 *)(pvars + 0x7C) = 0x32;
    if (sound_stream_state.i6C == 0) {
        if (sound_stream_state.i24 == -1 && sound_stream_state.i94 == 0) {
            stream_voice_request(0xEB8, 0);
        }
    }
    if (sound_stream_state.h76 == 0 && sound_stream_state.h9E == 3 && sound_stream_state.h98 < 0x1B58) {
        stream_voice_play_preloaded();
    }
}
/* localdecomp:end func_L03_003C5460 */

/* localdecomp:start func_L03_003C5760 */
typedef struct { s32 pad[0x14 / 4]; s32 i14; s32 i18; } PhoenixCollectibleB6CameraPvars;
typedef struct { u8 pad[0x42]; u8 f42; u8 pad43[0x25]; PhoenixCollectibleB6CameraPvars *p68; } PhoenixCollectibleB6CameraMoby;
typedef struct { u8 pad[0x70]; u128_t v70; } PhoenixCollectibleB6Cuboid;
extern PhoenixCollectibleB6Cuboid *cuboids;
extern f32 moby_anim_frame_number(void *);
extern void vec3_lerp(f32 *, f32 *, f32 *, f32);
extern void camera_scripted_set_position(s32, void *);
extern void camera_scripted_set_angles(s32, void *);
/* Moves the scripted camera during the pickup, driven by the moby's animation frame out of 170:
   it blends between the two cuboids named in pvars +0x14 and +0x18, or, when either is -1,
   swings in an arc of radius 5 round the hero. */
void phoenix_collectible_b6_camera_move(PhoenixCollectibleB6CameraMoby *moby) {
    PhoenixCollectibleB6CameraPvars *pvars = moby->p68;
    f32 camera_pos[4];
    f32 camera_angles[4];
    f32 start_angles[4];
    f32 end_angles[4];
    f32 progress;
    f32 frame;
    if (moby->f42 == 1) {
        frame = moby_anim_frame_number(moby);
    } else {
        frame = 170.0f;
    }
    progress = frame / 170.0f;
    if (pvars->i14 == -1 || pvars->i18 == -1) {
        u8 *h = hero;
        f32 yaw = angle_add(progress * 0.5235988f - 0.43633232f, *(f32 *)(h + 0x98));
        camera_pos[0] = fast_cos(yaw) * 5.0f;
        camera_pos[1] = fast_sin(yaw) * 5.0f;
        camera_pos[2] = 0.0f;
        vec_add_ba(camera_pos, camera_pos, h + 0x80);
        camera_pos[2] = camera_pos[2] + 1.0f;
        qzero(camera_angles);
        camera_angles[2] = angle_add(yaw, 3.14159f);
        camera_angles[1] = progress * -0.17f;
    } else {
        vec3_lerp(camera_pos, (f32 *)((u8 *)cuboids + (pvars->i14 << 7) + 0x30), (f32 *)((u8 *)cuboids + (pvars->i18 << 7) + 0x30), progress);
        *(u128_t *)start_angles = cuboids[pvars->i14].v70;
        *(u128_t *)end_angles = cuboids[pvars->i18].v70;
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
extern s32 phoenix_collectible_pickup_active;
extern s32 D_L03_001DF6B8;
__asm__(".extern D_L03_001DF6B8, 16");
extern f32 coll_hit_point_z[];
extern u8 story_flag_b6[];
extern u8 hero_position[];
extern u8 hero[];
extern u16 help_slots[];
extern s32 coll_line(void *, void *, s32, void *, s32);
extern f32 rand_angle(void);
extern void moby_set_state(void *, s32, s32);
extern f32 vec_distance(void *, void *);
extern f32 angle_add(f32, f32);
extern void phoenix_collectible_b6_glow_draw(void *);
extern void moby_bob(void *, void *, void *, f32, f32, f32);
extern void stream_voice_play_preloaded(void);
extern s32 rand_below(s32);
extern void moby_anim_blend(void *, s32, s32, s32);
extern void hero_anim_set(s32, s32, f32);
extern s32 timer_tick(void *);
extern void hero_teleport(void *, void *, s32, s32);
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
void phoenix_collectible_b6_update(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    u128_t probe[2];
    s32 i;
    u16 flags;

    if (pvars == 0) {
        return;
    }
    if (level_current != 3) {
        if (moby[0x20] == 0) {
            if (story_flag_b6[0] != 0) {
                moby_remove(moby);
                return;
            }
            *(u128_t *)(pvars + 0x20) = *(u128_t *)(moby + 0x10);
            *(f32 *)(pvars + 0x2C) = *(f32 *)(moby + 0xF8);
            probe[0] = *(u128_t *)(moby + 0x10);
            probe[1] = probe[0];
            ((f32 *)&probe[1])[2] = ((f32 *)&probe[1])[2] + 1.0f;
            ((f32 *)&probe[0])[2] = ((f32 *)&probe[0])[2] - 1.0f;
            if (coll_line(&probe[1], &probe[0], 2, moby, 0) != 0) {
                *(f32 *)(moby + 0x18) = coll_hit_point_z[0] + 0.5f;
            }
            *(f32 *)(moby + 0xF0) = rand_angle();
            *(f32 *)(moby + 0xF4) = rand_angle();
            *(f32 *)(moby + 0xF8) = rand_angle();
            *(f32 *)(moby + 0xFC) = rand_angle();
            *(f32 *)(pvars + 8) = *(f32 *)(moby + 0x18);
            moby_set_state(moby, 1, -1);
        } else if (moby[0x20] == 1) {
            if (vec_distance(hero_position, moby + 0x10) <= phoenix_collectible_b6_pickup_radius) {
                phoenix_collectible_b6_pickup_start(moby);
            }
        }
        if (moby[0x20] == 1) {
            *(f32 *)(moby + 0xF0) = angle_add(*(f32 *)(moby + 0xF0), 0.041887905f);
            *(f32 *)(moby + 0xF4) = angle_add(*(f32 *)(moby + 0xF4), 0.013962635f);
            *(f32 *)(moby + 0xF8) = angle_add(*(f32 *)(moby + 0xF8), 0.0069813174f);
            *(f32 *)(moby + 0xFC) = angle_add(*(f32 *)(moby + 0xFC), 0.03141593f);
            phoenix_collectible_b6_glow_draw(moby);
            moby_bob(moby, pvars, pvars + 4, 0.25f, 0.02792527f, *(f32 *)(pvars + 8));
            *(s16 *)(moby + 0x96) = 0;
        } else if (moby[0x20] == 2) {
            u8 *a = (u8 *)&sound_stream_state;
            u8 *h1;
            u8 *h2;
            if (*(s16 *)(a + 0x76) == 0) {
                if (*(s16 *)(a + 0x9E) == 3 && *(s16 *)(a + 0x98) < 0x1B58) {
                    stream_voice_play_preloaded();
                }
            }
            D_L03_001DF6B8 = 1;
            h1 = hero;
            *(s16 *)(h1 + 0x1DC) = 3;
            phoenix_collectible_b6_camera_move((PhoenixCollectibleB6CameraMoby *)moby);
            *(u128_t *)(moby + 0x10) = *(u128_t *)(h1 + 0x80);
            *(u128_t *)(moby + 0xF0) = *(u128_t *)(h1 + 0x90);
            if (moby[0x42] == 1) {
                if (rand_below(10) == 0) {
                    phoenix_collectible_b6_glow_draw(moby);
                }
                if (moby[0x60] & 2) {
                    if (moby[0x43] != 0) {
                        moby_anim_blend(moby, 0, 0, 0);
                    }
                    moby[0x31] = 0;
                    *(u16 *)(moby + 0x34) |= 1;
                    for (i = 3; i >= 0; i--) {
                        phoenix_collectible_b6_glow_draw(moby);
                    }
                }
            }
            h2 = hero;
            if (*(s32 *)(h2 + 0xC08) & 2) {
                hero_anim_set(0, 0, 25.0f);
            }
            if (moby[0x42] == 0) {
                if (timer_tick(pvars + 0x7C) != 0) {
                    phoenix_collectible_pickup_active = 0;
                    hero_teleport(h2 + 0x80, h2 + 0x90, 0, 0);
                    camera_end_current(0, 0);
                    moby_play_sound(0, 0, moby);
                    phoenix_collectible_b6_sparkle_burst(moby + 0x10, 10);
                    message_show(0x12AD, 0x1A1, 0);
                    story_flag_b6[0] = 1;
                    objectives_refresh_all();
                    autosave_request(0, -1);
                    if (help_slots[(0x8000 + 0x4540) / 2] == 0) {
                        help_show(0x1070, 0xDF);
                    }
                    *(s32 *)(moby + 0x98) = 0;
                    *(u16 *)(moby + 0x34) = (*(u16 *)(moby + 0x34) | 0x41) & 0xEFFF;
                    moby_sounds_stop(moby, 1);
                    moby_remove(moby);
                }
            }
        }
    } else {
        if (moby[0x20] == 0) {
        moby[0x20] = 1;
        if (story_flag_b6[0] == 0) {
            *(u16 *)(moby + 0x34) = (*(u16 *)(moby + 0x34) | 0x41) & 0xEFFF;
            *(s32 *)(moby + 0x98) = 0;
            moby_sounds_stop(moby, 1);
        } else {
            u8 *o;
            *(f32 *)(moby + 0xF4) = angle_add(*(f32 *)(moby + 0xF4), 1.5707964f);
            *(f32 *)(moby + 0x18) = *(f32 *)(moby + 0x18) + 0.35f;
            flags = *(u16 *)(moby + 0x34) & 0xFFBE;
            o = *(u8 **)(moby + 0x24);
            *(u16 *)(moby + 0x34) = flags;
            *(u16 *)(moby + 0x34) = flags | (*(u16 *)(o + 0x44) & 0x1000);
            *(s32 *)(moby + 0x98) = *(s32 *)(o + 0x10);
        }
        }
    }
}
/* localdecomp:end func_L03_003C5968 */

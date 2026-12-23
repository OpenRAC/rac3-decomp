#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_05.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_05.h"
#include "names/levels/shared.h"
#include "vu0.h"

/* localdecomp:start func_L05_003DD790 */
typedef struct { u8 pad[0x24]; s32 i24; u8 pad28[0x6C - 0x28]; s32 i6C; u8 pad70[0x94 - 0x70]; s32 i94; } SoundStreamStateView;
typedef int u128_t_3DD790 __attribute__((mode(TI)));
extern u8 hero[];
extern u8 mirror_mode_enabled;
extern s32 hero_scene_running;
extern SoundStreamStateView sound_stream_state;
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern f32 angle_add(f32, f32);
extern f32 angle_sub(f32, f32);
extern void fade_to_black(s32);
extern void hero_restore_character(s32);
extern void hero_teleport(void *, void *, s32, s32);
extern void camera_scripted_set(s32, void *, void *, s32, s32, s32);
extern void camera_scripted_set_position(s32, void *);
extern void camera_scripted_set_angles(s32, void *);
extern void moby_anim_blend(void *, s32, s32, s32);
extern void hero_anim_set(s32, s32, f32);
extern void stream_voice_request(s32, s32);
extern void moby_set_state(void *, s32, s32);

/* Starts a scripted scene: fades to black, teleports the hero to a spot in front of the point in
   the pvars, aims a scripted camera at it, moves this moby to the hero and plays its animation
   and the hero's, then sets state 2. */
void moby_hero_scene_start(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    f32 hero_destination[4];
    f32 hero_angles[4];
    f32 camera_position[4];
    f32 camera_angles[4];
    u8 *hero_data;

    *(f32 *)(moby + 0x2C) = *(f32 *)(*(u8 **)(moby + 0x24) + 0x24);
    hero_destination[0] = fast_cos(*(f32 *)(pvars + 0x10)) * 2.5f;
    hero_destination[1] = fast_sin(*(f32 *)(pvars + 0x10)) * 2.5f;
    hero_destination[2] = 0.0f;
    vec_add_ab(hero_destination, hero_destination, pvars);
    qzero(hero_angles);
    hero_angles[2] = angle_add(*(f32 *)(pvars + 0x10), 3.1415927f);
    fade_to_black(8);
    hero_data = hero;
    if (hero_data[0x25E4] == 3) {
        hero_restore_character(0);
    }
    hero_teleport(hero_destination, hero_angles, 0x74, 0);
    camera_position[0] = fast_cos(*(f32 *)(pvars + 0x10)) * 1.25f;
    camera_position[1] = fast_sin(*(f32 *)(pvars + 0x10)) * 1.25f;
    camera_position[2] = 0.0f;
    camera_position[0] = camera_position[0] + fast_cos(angle_add(*(f32 *)(pvars + 0x10), 1.5707964f)) * 4.0f;
    camera_position[1] = camera_position[1] + fast_sin(angle_add(*(f32 *)(pvars + 0x10), 1.5707964f)) * 4.0f;
    vec_add_ab(camera_position, camera_position, pvars);
    camera_position[2] = camera_position[2] + 1.0f;
    qzero(camera_angles);
    camera_angles[2] = angle_sub(*(f32 *)(pvars + 0x10), 1.5707964f);
    camera_scripted_set(0, camera_position, camera_angles, 1, 0, 0);
    camera_scripted_set_position(0, camera_position);
    camera_scripted_set_angles(0, camera_angles);
    *(u128_t_3DD790 *)(moby + 0x10) = *(u128_t_3DD790 *)(hero_data + 0x80);
    *(u128_t_3DD790 *)(moby + 0xF0) = *(u128_t_3DD790 *)(hero_data + 0x90);
    if (moby[0x43] != 1) {
        moby_anim_blend(moby, 1, 2, 0);
    }
    hero_anim_set(0x66, 0, 0.0f);
    if (mirror_mode_enabled != 0) {
        *(u16 *)(moby + 0x34) |= 0x8000;
    }
    hero_data[0x25F0] = 1;
    hero_scene_running = 1;
    *(s16 *)(pvars + 0x14) = 0x32;
    if (sound_stream_state.i6C == 0) {
        if (sound_stream_state.i24 == -1 && sound_stream_state.i94 == 0) {
            stream_voice_request(0xEB8, 0);
        }
    }
    moby_set_state(moby, 2, -1);
}
/* localdecomp:end func_L05_003DD790 */

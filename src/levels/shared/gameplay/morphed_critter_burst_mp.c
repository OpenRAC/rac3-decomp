#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_00557890 */
#include "vu0.h"

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_00557890;

extern s32 moby_play_sound_mp(s32, s32, void *);
extern f32 rand_range_mp(f32, f32);
extern f32 rand_angle_mp(void);
extern f32 rand_range_signed_mp(f32, f32);
extern s32 rand_int_mp(s32, s32);
extern void dir_from_angles(void *, f32, f32, f32);
extern void particle_spawn_growing_mp(void *, void *, s32, s32, s32, f32);
extern f32 fast_atan2(f32, f32);
extern f32 angle_add(f32, f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern u8 *particle_spawn_fluttering_scrap(void *, void *, s32);
extern void flutter_burst_spawn(void *, s32, s32, s32, s32, f32, f32);
extern void *mp_debris_piece_spawn(void *, void *, void *);
extern void morphed_critter_list_remove(int);
extern void moby_remove(void *);
typedef struct { u8 pad[0x140]; f32 x; f32 y; } CritterBurstCameraView;
extern CritterBurstCameraView game_camera;

/* Bursts a morphed animal into particles and debris with a sound, takes it off the critter list
   and removes it. */
void morphed_critter_burst_mp(u8 *moby) {
    V_00557890 point;
    V_00557890 velocity;
    f32 speed;
    f32 ang;
    s32 i;

    moby_play_sound_mp(1, 0, moby);
    for (i = 0; i < 15; i++) {
        dir_from_angles(&velocity, rand_range_mp(0.0f, 0.37f), rand_angle_mp(), rand_angle_mp());
        velocity.z += rand_range_mp(0.35f, 0.6f);
        vec_add_ba(&velocity, &velocity, moby + 0x10);
        dir_from_angles(&point, rand_range_mp(0.0030000003f, 0.024000002f), rand_angle_mp(), rand_angle_mp());
        particle_spawn_growing_mp(&velocity, &point, 0x4F7F7F7F, 0x202020, rand_int_mp(0x19, 0x2F), 150000.0f);
    }
    for (i = 0; i < 20; i++) {
        f32 dir = fast_atan2(game_camera.x - *(f32 *)(moby + 0x10),
                            game_camera.y - *(f32 *)(moby + 0x14));
        rand_range_signed_mp(1.0f, 2.0f);
        point.x = *(f32 *)(moby + 0x10) + rand_range_signed_mp(0.0f, 0.15f);
        point.y = *(f32 *)(moby + 0x14) + rand_range_signed_mp(0.0f, 0.15f);
        point.z = *(f32 *)(moby + 0x18) + rand_range_signed_mp(0.0f, 0.15f);
        speed = rand_range_mp(3.0f, 7.0f);
        ang = angle_add(dir, rand_range_signed_mp(0.0f, 2.6179938f));
        speed *= 0.020000001f;
        velocity.x = fast_cos(ang) * speed;
        velocity.y = fast_sin(ang) * speed;
        velocity.z = 0.0f;
        velocity.z = rand_range_mp(5.0f, 10.0f) * 0.020000001f;
        particle_spawn_fluttering_scrap(&point, &velocity, 0x8E);
    }
    flutter_burst_spawn(moby, 0x4E, 0x4F, 10, 1, 1.5f, 1.2f);
    for (i = 0; i < 10; i++) {
        dir_from_angles(&velocity, rand_range_mp(0.0f, 0.35f), rand_angle_mp(), rand_angle_mp());
        velocity.z += 0.25f;
        vec_add_ba(&velocity, &velocity, moby + 0x10);
        dir_from_angles(&point, rand_range_mp(0.060000002f, 0.120000005f), rand_angle_mp(), 1.2217305f);
        point.z = rand_range_mp(3.0f, 5.0f) * 0.020000001f;
        mp_debris_piece_spawn(moby, &velocity, &point);
    }
    morphed_critter_list_remove((int)moby);
    moby_remove(moby);
}
/* localdecomp:end func_L39_00557890 */

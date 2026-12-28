#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/shared_camera_records.h"
#include "common.h"
#include "version.h"
#include "vu0.h"
#include "structs/hero.h"
#include "structs/moby.h"
extern void qwack_duck_end_us(void *);
extern f32 fast_atan2_us(f32, f32);
extern f32 rand_range_us(f32, f32);
extern s32 moby_play_sound_us(s32, s32, void *);
extern f32 angle_add_us(f32, f32);
extern s32 rand_int_us(s32, s32);

/* localdecomp:start func_L01_003D2870 */
#include "vu0.h"
extern s32 qwack_duck_v4_count_us;
extern vu0_v4 game_camera_us[];
/* Ends a duck: plays its sound, scatters smoke puffs, particles and feathers, takes it out of the
   duck list and removes it. */
void qwack_duck_end_us(void *arg) {
    extern f32 rand_range_us(f32, f32);
    extern f32 rand_angle_us(void);
    extern void dir_from_angles_us(void *, f32, f32, f32);
    extern s32 rand_int_us(s32, s32);
    extern void particle_spawn_growing_puff_us(void *, void *, s32, s32, s32, f32);
    extern f32 fast_atan2_us(f32, f32);
    extern f32 rand_range_signed_us(f32, f32);
    extern f32 angle_add_us(f32, f32);
    extern f32 fast_cos_us(f32);
    extern f32 fast_sin_us(f32);
    extern void particle_spawn_fluttering_scrap_us(void *, void *, s32);
    extern void flutter_pieces_spawn_from_moby_us(struct Moby *, s32, s32, s32, s32, f32, f32);
    extern void flutter_piece_spawn_us(void *, void *, void *);
    extern void duck_list_remove(void *);
    extern void moby_remove_us(struct QwackDuckEndRecord *);
    vu0_v4 v, pos;
    s32 i, j, k;
    f32 a, r, b;
    f32 a_0, r_1;
    struct QwackDuckEndRecord *obj = arg;
    if (obj) moby_play_sound_us(1, 0, obj);
    for (i = 0; i < 25 - qwack_duck_v4_count_us; i++) {
        r = rand_range_us(0.0f, 0.37f);
        a = rand_angle_us();
        b = rand_angle_us();
        dir_from_angles_us(&pos, r, a, b);
        pos.z += rand_range_us(0.35f, 0.6f);
        vec_add_ba(&pos, &pos, &obj->unk_10);
        r = rand_range_us(0.00250000018f, 0.0200000014f);
        a = rand_angle_us();
        b = rand_angle_us();
        dir_from_angles_us(&v, r, a, b);
        particle_spawn_growing_puff_us(&pos, &v, 0x4F7F7F7F, 0x202020, rand_int_us(30, 57), 150000.0f);
    }
    for (j = 0; j < 30 - qwack_duck_v4_count_us; j++) {
        a = fast_atan2_us(game_camera_us[20].x - obj->unk_10.x, game_camera_us[20].y - obj->unk_10.y);
        rand_range_signed_us(1.0f, 2.0f);
        v.x = obj->unk_10.x + rand_range_signed_us(0.0f, 0.15f);
        v.y = obj->unk_10.y + rand_range_signed_us(0.0f, 0.15f);
        v.z = obj->unk_10.z + rand_range_signed_us(0.0f, 0.15f);
        r = rand_range_us(3.0f, 7.0f);
        b = rand_range_signed_us(0.0f, DEG_TO_RAD(150.0f));
#ifdef VERSION_KR
        a = angle_add_us(a, b);
        {
            f32 part = fast_cos_us(a) * NTSC_FRAME_TIME;
            pos.x = part * r;
            part = fast_sin_us(a) * NTSC_FRAME_TIME;
            pos.y = part * r;
        }
#else
        r *= NTSC_FRAME_TIME;
        a = angle_add_us(a, b);
        pos.x = fast_cos_us(a) * r;
        pos.y = fast_sin_us(a) * r;
#endif
        pos.z = 0.0f;
        pos.z = rand_range_us(5.0f, 10.0f) * NTSC_FRAME_TIME;
        particle_spawn_fluttering_scrap_us(&v, &pos, 170);
    }
    flutter_pieces_spawn_from_moby_us((struct Moby *)obj, 78, 79, 10, 1, 1.5f, 1.2f);
    for (k = 9; k >= 0; k--) {
        r = rand_range_us(0.0f, 0.35f);
        a_0 = rand_angle_us();
        b = rand_angle_us();
        dir_from_angles_us(&pos, r, a_0, b);
        pos.z += 0.25f;
        vec_add_ba(&pos, &pos, &obj->unk_10);
        r_1 = rand_range_us(0.0500000045f, 0.100000009f);
        a = rand_angle_us();
        dir_from_angles_us(&v, r_1, a, DEG_TO_RAD(70.0f));
        v.z = rand_range_us(3.0f, 5.0f) * NTSC_FRAME_TIME;
        flutter_piece_spawn_us(obj, &pos, &v);
    }
    qwack_duck_v4_count_us--;
    duck_list_remove(obj);
    moby_remove_us(obj);
}
/* localdecomp:end func_L01_003D2870 */

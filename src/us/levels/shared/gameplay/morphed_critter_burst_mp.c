#include "common.h"
#include "version.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/shared_gameplay_records.h"
#include "structs/globals_network.h"

/* localdecomp:start func_L39_00556E10 */
#include "vu0.h"


extern s32 moby_play_sound_mp(s32, s32, void *);
extern f32 rand_range_mp_us(f32, f32);
extern f32 func_L39_005B25C8_00556E10(void);
extern f32 rand_range_signed_mp_us(f32, f32);
extern s32 rand_int_mp_us(s32, s32);
extern void dir_from_angles_us(void *, f32, f32, f32);
extern void particle_spawn_growing_mp_us(void *, void *, s32, s32, s32, f32);
extern f32 fast_atan2_us(f32, f32);
extern f32 angle_add_us(f32, f32);
extern f32 fast_cos_us(f32);
extern f32 fast_sin_us(f32);
extern void particle_spawn_fluttering_scrap_us(void *, void *, s32);
extern void flutter_pieces_spawn_from_moby_us(void *, s32, s32, s32, s32, f32, f32);
extern void moby_1ac_piece_spawn_us(void *, void *, void *);
extern void morphed_critter_list_remove(int);
extern void moby_remove_us(void *);
extern struct GameCameraMp game_camera_mp_us;

/* Destroys a moby with a burst: plays a sound, emits random particle groups and spark effects
 * around it (some aimed toward a global point), calls `morphed_critter_list_remove` and removes the moby. */
void morphed_critter_burst_mp_us(struct MorphedCritterBurstRecord *self) {
    vu0_v4 b;
    vu0_v4 a;
    f32 s;
    f32 ang;
    s32 i;

    moby_play_sound_mp(1, 0, self);
    for (i = 0; i < 15; i++) {
        dir_from_angles_us(&a, rand_range_mp_us(0.0f, 0.37f), func_L39_005B25C8_00556E10(), func_L39_005B25C8_00556E10());
        a.z += rand_range_mp_us(0.35f, 0.6f);
        vec_add_ba(&a, &a, &self->unk_10);
        dir_from_angles_us(&b, rand_range_mp_us(0.0025000002f, 0.020000001f), func_L39_005B25C8_00556E10(), func_L39_005B25C8_00556E10());
        particle_spawn_growing_mp_us(&a, &b, 0x4F7F7F7F, 0x202020, rand_int_mp_us(0x1E, 0x39), 150000.0f);
    }
    for (i = 0; i < 20; i++) {
        f32 dir = fast_atan2_us(game_camera_mp_us.x - self->unk_10.x,
                            game_camera_mp_us.y - self->unk_10.y);
        rand_range_signed_mp_us(1.0f, 2.0f);
        b.x = self->unk_10.x + rand_range_signed_mp_us(0.0f, 0.15f);
        b.y = self->unk_10.y + rand_range_signed_mp_us(0.0f, 0.15f);
        b.z = self->unk_10.z + rand_range_signed_mp_us(0.0f, 0.15f);
        s = rand_range_mp_us(3.0f, 7.0f);
        ang = angle_add_us(dir, rand_range_signed_mp_us(0.0f, DEG_TO_RAD(150.0f)));
#ifdef VERSION_KR
        {
            f32 part = fast_cos_us(ang) * NTSC_FRAME_TIME;
            a.x = part * s;
            part = fast_sin_us(ang) * NTSC_FRAME_TIME;
            part = part * s;
            a.y = part;
        }
#else
        s *= NTSC_FRAME_TIME;
        a.x = fast_cos_us(ang) * s;
        a.y = fast_sin_us(ang) * s;
#endif
        a.z = 0.0f;
        a.z = rand_range_mp_us(5.0f, 10.0f) * NTSC_FRAME_TIME;
        particle_spawn_fluttering_scrap_us(&b, &a, 0xAA);
    }
    flutter_pieces_spawn_from_moby_us(self, 0x4E, 0x4F, 10, 1, 1.5f, 1.2f);
    for (i = 0; i < 10; i++) {
        dir_from_angles_us(&a, rand_range_mp_us(0.0f, 0.35f), func_L39_005B25C8_00556E10(), func_L39_005B25C8_00556E10());
        a.z += 0.25f;
        vec_add_ba(&a, &a, &self->unk_10);
        dir_from_angles_us(&b, rand_range_mp_us(0.050000004f, 0.10000001f), func_L39_005B25C8_00556E10(), DEG_TO_RAD(70.0f));
        b.z = rand_range_mp_us(3.0f, 5.0f) * NTSC_FRAME_TIME;
        moby_1ac_piece_spawn_us(self, &a, &b);
    }
    morphed_critter_list_remove((int)self);
    moby_remove_us(self);
}
/* localdecomp:end func_L39_00556E10 */

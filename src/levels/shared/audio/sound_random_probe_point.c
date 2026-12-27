#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_005F0FA0 */
#include "vu0.h"

extern vu0_v4 view_camera_mp;
extern vu0_v4 coll_hit_point_mp;
extern s32 mp_sound_state[];
extern void rand_direction(void *, f32, f32);
extern s32 coll_line(void *, void *, s32, s32, s32);
extern void vec_scale(void *, void *, f32);

/* Picks a random point 0.5 to 6 units from origin (the listener if null); if something blocks
   the line to it, pulls the point back to three quarters of the way to the hit. */
void sound_random_probe_point(void *point_out, void *origin) {
    if (origin == 0) {
        origin = &view_camera_mp;
    }
    rand_direction(point_out, 0.5f, 6.0f);
    vec_add_ab(point_out, point_out, origin);
    if (coll_line(origin, point_out, 0x82, mp_sound_state[0x11], 0) != 0) {
        vec_sub_ba(point_out, &coll_hit_point_mp, origin);
        vec_scale(point_out, point_out, 0.75f);
        vec_add_ba(point_out, point_out, origin);
    }
}
/* localdecomp:end func_L39_005F0FA0 */

/* localdecomp:start func_L39_005F1058 */
extern void clamp_vector_length(void *, void *, f32);
extern f32 vec_distance_squared(void *, void *);

typedef struct {
    /* 0x00 */ u8 pad_00[0x1C];
    /* 0x1C */ s32 unk_1C;
} SoundRandomProbePointSound;


/* Tests whether a sound is occluded: traces from the given point towards the sound (pulled in
   toward the listener and capped at 64 units), ignoring the sound's own moby. Returns 0 if the
   two are more than 30 units apart or nothing is hit. */
s32 sound_occlusion_test(u8 *sound, void *from, void *listener) {
    vu0_v4 target;

    if (listener == 0) {
        listener = &view_camera_mp;
    }
    vec_sub_ba(&target, sound + 0x20, listener);
    vec_scale(&target, &target, 0.75f);
    clamp_vector_length(&target, &target, 64.0f);
    vec_add_ba(&target, &target, listener);
    if (900.0f < vec_distance_squared(from, &target)) {
        return 0;
    }
    return coll_line(from, &target, 0x82, ((SoundRandomProbePointSound *)sound)->unk_1C, 0);
}
/* localdecomp:end func_L39_005F1058 */

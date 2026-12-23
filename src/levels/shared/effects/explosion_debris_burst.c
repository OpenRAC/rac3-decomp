#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "vu0.h"

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3119F0;

extern V4_3119F0 camera_transform;
extern f32 vec_length(void *);
extern f32 rand_range(f32, f32);
extern f32 rand_angle(void);
extern s32 rand_int(s32, s32);
extern s32 func_0013D3E0(void);
extern void vec_set_length(void *, void *, f32);
extern void clamp_vector_length(void *, void *, f32);
extern void debris_piece_spawn(void *, void *, s32, s32, s32, s32);
extern void dir_from_angles(void *, f32, f32, f32);
extern void vec_rotate_by_matrix(void *, void *, void *);

/* localdecomp:start func_L01_003119F0 */
/* Throws debris from `pos`: one piece lobbed toward the camera and nine more in a random upward
   cone turned by the moby's matrix. */
void explosion_debris_burst(u8 *moby, f32 *pos) {
    V4_3119F0 to_camera;
    V4_3119F0 velocity;
    V4_3119F0 v;
    f32 distance;
    f32 pitch;
    f32 yaw;
    s32 i;
    s32 mode;

    vec_sub_ab(&to_camera, &camera_transform, pos);
    distance = vec_length(&to_camera);
    v = (V4_3119F0){0.0f, 0.0f, 0.0f, 0.0f};
    v.x = rand_range(-1.0f, 1.0f);
    v.y = rand_range(-1.0f, 1.0f);
    v.z = rand_range(-1.0f, 1.0f);
    velocity = v;
    to_camera.z = to_camera.z + distance * 0.5f;
    vec_set_length(&velocity, &velocity, distance / 5.0f * 0.0200000014f);
    vec_set_length(&to_camera, &to_camera, (distance + distance) * 0.0200000014f);
    vec_add_ab(&velocity, &velocity, &to_camera);
    clamp_vector_length(&velocity, &velocity, 0.200000018f);
    debris_piece_spawn(pos, &velocity, rand_int(50, 75), 0, 0, 0);
    for (i = 8; i >= 0; i--) {
        pitch = rand_range(0.2617994f, 1.3089969f);
        yaw = rand_angle();
        dir_from_angles(&v, rand_range(8.0f, 12.0f) * 0.0200000014f, yaw, pitch);
        v.z = v.z + 0.0600000024f;
        if (func_0013D3E0() % 3 == 0) {
            mode = 1;
        } else {
            mode = 0;
        }
        vec_rotate_by_matrix(&v, &v, moby + 0xC0);
        debris_piece_spawn(pos, &v, rand_int(50, 75), mode, 0, 0);
    }
}
/* localdecomp:end func_L01_003119F0 */

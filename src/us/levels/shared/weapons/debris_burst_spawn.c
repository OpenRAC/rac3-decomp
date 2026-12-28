#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "vu0.h"
extern void vec_set_length_us(void *dst, void *src, f32 scale);
extern void vec_set_length_us(void *, void *, f32);
extern void vec_set_length_us(void *out, void *in, f32 length);

/* localdecomp:start func_L01_00391648 */
#include "vu0.h"
extern vu0_v4 camera_transform_us;
/* Throws one large piece of debris from position toward the camera and seven small ones in random
   upward directions, turned by the blast's matrix. */
void debris_burst_spawn_us(u8 *obj, vu0_v4 *position) {
    extern f32 vec_length_us(void *);
    extern f32 rand_range_us(f32, f32);
    extern void vec_set_length_us(void *, void *, f32);
    extern void clamp_vector_length(void *, void *, f32);
    extern s32 rand_int_us(s32, s32);
    extern void debris_spawn_us(void *, void *, s32, s32, s32, u32, s32, s32, s32, s32, f32, f32);
    extern f32 rand_angle_us(void);
    extern void dir_from_angles_us(void *, f32, f32, f32);
    extern s32 random_next_us(void);
    extern void vec_rotate_by_matrix_us(void *, void *, void *);
    vu0_v4 direction, velocity, random;
    f32 distance;
    s32 i;
    s32 kind;
    f32 a, b;
    vu0_v4 *d = &direction;
    vec_sub_ab(&direction, &camera_transform_us, position);
    distance = vec_length_us(d);
    *(vu0_q *)&random = 0;
    random.x = rand_range_us(-1.0f, 1.0f);
    random.y = rand_range_us(-1.0f, 1.0f);
    random.z = rand_range_us(-1.0f, 1.0f);
    direction.z += distance * 0.5f;
    velocity = random;
    vec_set_length_us(&velocity, &velocity, distance / 5.0f * NTSC_FRAME_TIME);
    vec_set_length_us(d, d, distance * 2.0f * NTSC_FRAME_TIME);
    vec_add_ab(&velocity, &velocity, &direction);
    clamp_vector_length(&velocity, &velocity, 0.1666666716337204f);
    debris_spawn_us(position, &velocity, rand_int_us(60,90), 3, 0, 0x80808080, 0, 1, 50, 120, 1.6f, 14.6f);
    for (i = 6; i >= 0; --i) {
        a = rand_range_us(DEG_TO_RAD(900.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(75.0f));
        b = rand_angle_us();
        dir_from_angles_us(&random, rand_range_us(8.0f, 12.0f) * NTSC_FRAME_TIME, b, a);
        random.z += 0.05000000447034836f;
        if (random_next_us() % 3 == 0) {
            kind = 1;
        } else {
            kind = 0;
        }
        vec_rotate_by_matrix_us(&random, &random, obj + 0xC0);
        debris_spawn_us(position, &random, rand_int_us(60,90), kind, 0, 0x80808080, 0, 1, 50, 120, 1.6f, 14.6f);
    }
}
/* localdecomp:end func_L01_00391648 */

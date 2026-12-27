#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_24.h"
#include "pvars/insomniac_museum.h"
#include "structs/moby.h"

/* localdecomp:start func_L24_0034EBA8 */
#include "vu0.h"
extern f32 angle_add_us(f32, f32);
extern void dir_from_angles_us(void *, f32, f32, f32);
extern void vec_scale_us(f32 *, void *, f32);
extern void moby_point_position_us(void *, s32, void *);
extern void mat3_from_euler_vu0_us(void *, void *);
extern void matrix_transpose_rotation_us(void *, void *);
extern void vec4_transform_us(void *, void *, void *);
extern s32 homing_l24_missile_spawn_us(struct Moby *, void *, s32, f32, f32, f32, f32, f32, f32, f32);
__asm__(".extern D_L24_001DD4F0_0034EBA8, 4");
__asm__(".extern D_L24_001DD4D8_0034EBA8, 2");
extern f32 D_L24_001DD4F0_0034EBA8;
extern u16 D_L24_001DD4D8_0034EBA8;

/* Builds a rotation from the moby's stored angles, transforms its direction vector by it, takes the
 * position of the moby's point 2, and calls `homing_l24_missile_spawn_us` with them; when that succeeds it
 * stores a constant in a s16 field. */
void vehicle_fire_missile_us(struct Moby *obj) {
    struct Vehicle2Vars *s = obj->pvar;
    f32 out[4];
    f32 a[4];
    f32 c[4];
    f32 b[4];
    u8 m1[0x30];
    u8 m2[0x40];
    f32 w[4];

    *(vu0_q *)a = 0;
    qzero(b);
    b[2] = angle_add_us(s->angle, obj->rotation.z);
    b[1] = s->unk_148;
    dir_from_angles_us(a, 1.0f, angle_add_us(s->angle, obj->rotation.z), -s->unk_148);
    vec_scale_us(c, &s->unk_100, 3.0f);
    vec_add_ab(a, a, c);
    moby_point_position_us(obj, 2, out);
    mat3_from_euler_vu0_us(m1, b);
    matrix_transpose_rotation_us(m2, m1);
    vec4_transform_us(w, &s->unk_100, m2);
    if (homing_l24_missile_spawn_us(obj, out, (s32)s->target, b[2], b[1], s->target_height, b[2], b[1], w[0], D_L24_001DD4F0_0034EBA8) != 0) {
        s->vehicle_shell_fire_delay = D_L24_001DD4D8_0034EBA8;
    }
}
/* localdecomp:end func_L24_0034EBA8 */

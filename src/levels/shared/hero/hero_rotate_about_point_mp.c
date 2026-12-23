#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"

typedef int u128_t __attribute__((mode(TI)));
typedef union {
    u128_t q;
    f32 f[4];
} Vec4;
typedef struct { u8 pad[288]; u8 sub[4020 - 288]; f32 f; } S630;

typedef struct { u8 pad0[0xFB0]; f32 f0FB0; u8 pad1[0x2468 - 0xFB4]; f32 f2468; } HeroMoveSpeedView;

typedef struct {
    u8 pad0[0x474];
    s32 mode;
    s32 kind;
    u8 pad1[0x142F - 0x47C];
    u8 alternate;
    u8 pad2[0x1A07 - 0x1430];
    u8 special;
    u8 pad3[0x2468 - 0x1A08];
    f32 speed;
} HeroTurnView;

/* declared by functions of L39_00632888.c, which this file was cut from */
extern void matrix_from_angles(Vec4 *, Vec4 *);
extern void vec4_transform(Vec4 *out, void *a, void *b);
extern void mat4_multiply(Vec4 *, Vec4 *, Vec4 *);
extern void matrix_to_angles(Vec4 *, Vec4 *);

/* localdecomp:start func_L39_00633888 */
#include "vu0.h"
extern void vec4_transform(Vec4 *out, void *a, void *b);

/* Rotates the hero by the extra angles (x, y, z) while keeping the point at offset pivot from
   his origin fixed in place. */
void hero_rotate_about_point_mp(void *object, Vec4 *pivot, f32 x, f32 y, f32 z) {
    u8 *ratchet = object;
    Vec4 local_pivot;
    Vec4 old_offset;
    Vec4 new_offset;
    Vec4 shift;
    Vec4 matrix[4];
    Vec4 extra[4];
    Vec4 angles;

    local_pivot = *pivot;
    matrix_from_angles(matrix, (Vec4 *)(ratchet + 0xB0));
    vec4_transform(&old_offset, &local_pivot, matrix);
    angles.f[0] = x;
    angles.f[1] = y;
    angles.f[2] = z;
    matrix_from_angles(extra, &angles);
    mat4_multiply(matrix, matrix, extra);
    vec4_transform(&new_offset, &local_pivot, matrix);
    vec_sub_ba(&shift, &old_offset, &new_offset);
    vec_add_ab(ratchet + 0xA0, ratchet + 0xA0, &shift);
    matrix_to_angles(matrix, (Vec4 *)(ratchet + 0xB0));
}
/* localdecomp:end func_L39_00633888 */

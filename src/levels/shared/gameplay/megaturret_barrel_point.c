#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "vu0.h"


/* localdecomp:start func_L01_0032F800 */
typedef int s128_0032F800 __attribute__((mode(TI)));
typedef struct {
    u8 pad0[0x48];
    s32 w48;
} S_32F800m;
typedef struct {
    u8 pad0[0x68];
    S_32F800m *p68;
} MegaturretBarrelMoby;
extern u8 *joint_layer_get(s32 a0);
extern void vec3_cross(void *, void *, void *);
extern void vec_set_length(void *, void *, f32);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern void matrix_rotation_to_quaternion(void *, void *);
extern void moby_point_position(void *, s32, void *);

/* Rotates the upgraded turret's barrel joint so that it points along the given direction. */
void megaturret_barrel_point(MegaturretBarrelMoby *moby, s128_0032F800 *direction) {
    struct { s128_0032F800 a, b, c, d, e, f, g; } L;
    u8 *joint_layer;

    joint_layer = joint_layer_get(moby->p68->w48);
    L.a = L.d = *direction;
    L.e = 0;
    ((f32 *)&L.e)[2] = 1.0f;
    vec3_cross(&L.b, &L.a, &L.e);
    vec_set_length(&L.b, &L.b, 1.0f);
    vec3_cross(&L.c, &L.b, &L.a);
    matrix_rotation_to_quaternion(joint_layer + 0x10, &L.a);
    moby_point_position(moby, 0, &L.f);
    vec_rotate_by_matrix(&L.d, direction, (u8 *)moby + 0xC0);
    vec_add_ab(&L.g, &L.d, &L.f);
}
/* localdecomp:end func_L01_0032F800 */

/* localdecomp:start func_L01_0032F8E8 */
typedef int s128_0032F8E8 __attribute__((mode(TI)));

extern s32 hero_moby[];
extern s32 megaturret_lifetime;
__asm__(".extern D_L01_001DCEC8, 4");
extern u8 *moby_spawn(s32, s32);
extern void mat3_from_euler_vu0(void *, void *);
extern void gravity_up(void *, void *);
extern void vec_set_length(void *, void *, f32);
extern void vec3_cross(void *, void *, void *);
extern f32 vec3_dot(void *, void *);
extern f32 fast_sin(f32);
extern void vec_scale(void *, void *, f32);
extern f32 fast_cos(f32);
extern void front_mat3_from_quat(void *, void *);
extern void matrix_multiply(void *, void *, void *);
extern s32 joint_layer_alloc(s32, s32);
extern void moby_remove(void *);
extern s32 projectile_curve_acquire(u8 *, s32, f32, f32, f32);
extern void moby_update_bounds(void *);

/* Spawns the upgraded turret at a position with a starting velocity, oriented like the hero and
   holding 13 missiles. Returns the moby, or 0 if no moby or joint layer was free. */
u8 *megaturret_turret_spawn(u8 *owner, s128_0032F8E8 *pos, s128_0032F8E8 *velocity) {
    f32 world_up[4];
    f32 barrel_axis[4];
    f32 tilt_quat[4];
    f32 tilt_axis[4];
    f32 tilt_matrix[12];
    f32 half_angle;
    s32 idle_frames;
    u8 *vars;
    u8 *position;
    u8 *moby = moby_spawn(0x1367, 0xC0);
    if (moby != 0) {
        moby[0x30] = *(s16 *)(moby + 0x32) = 0xFF;
        *(u16 *)(moby + 0x34) |= 0x100;
        moby[0x20] = 0;
        position = moby + 0x10;
        vars = *(u8 **)(moby + 0x68);
        *(s128_0032F8E8 *)(moby + 0x10) = *pos;
        *(s128_0032F8E8 *)vars = *velocity;
        mat3_from_euler_vu0(moby + 0xC0, hero_moby[0] + 0xF0);
        gravity_up(position, world_up);
        vec_set_length(barrel_axis, moby + 0xE0, 1.0f);
        vec3_cross(tilt_axis, barrel_axis, world_up);
        half_angle = vec3_dot(barrel_axis, world_up) * 0.5f;
        vec_scale(tilt_quat, tilt_axis, fast_sin(half_angle));
        tilt_quat[3] = fast_cos(half_angle);
        front_mat3_from_quat(tilt_quat, tilt_matrix);
        matrix_multiply(moby + 0xC0, tilt_matrix, moby + 0xC0);
        idle_frames = (megaturret_lifetime * 5 + 2) / 6;
        *(s32 *)(vars + 0x60) = 0xD;
        *(s16 *)(vars + 0x4C) = 1;
        *(u8 **)(vars + 0x68) = owner;
        qzero(vars + 0x10);
        *(s32 *)(vars + 0x64) = 0;
        *(f32 *)(vars + 0x10) = 1.0f;
        *(s32 *)(vars + 0x50) = 0;
        *(s128_0032F8E8 *)(vars + 0x30) = *(s128_0032F8E8 *)(vars + 0x10);
        *(s32 *)(vars + 0x44) = 0;
        *(s16 *)(vars + 0x92) = 0;
        *(s128_0032F8E8 *)(vars + 0x20) = *(s128_0032F8E8 *)(vars + 0x10);
        *(f32 *)(vars + 0x58) = 0.031415928f;
        *(s32 *)(vars + 0x40) = idle_frames;
        *(s32 *)(vars + 0x48) = joint_layer_alloc((s32)moby, 0);
        if (*(s32 *)(vars + 0x48) == -1) {
            moby_remove(moby);
            return 0;
        }
        *(s8 *)(vars + 0x4F) = projectile_curve_acquire(moby, 0, 1.0f, 1.0f, 1.0f);
        *(s8 *)(vars + 0x4E) = -1;
        *(s32 *)(vars + 0x70) = 0;
        moby_update_bounds(moby);
    }
    return moby;
}
/* localdecomp:end func_L01_0032F8E8 */

/* localdecomp:start func_L01_0032FB18 */
extern s32 megaturret_list[];

/* Clears the list of deployed upgraded turrets and sets it to keep at most 5 of them active. */
void megaturret_list_init(void)
{
    int i;
    megaturret_list[138] = 5;
    megaturret_list[137] = 0;
    megaturret_list[136] = 0;
    for (i = 0; i < 64; ++i) {
        megaturret_list[i] = 0;
        megaturret_list[i + 64] = 0;
    }
    for (i = 7; i >= 0; --i)
        megaturret_list[i + 128] = 0;
}
/* localdecomp:end func_L01_0032FB18 */

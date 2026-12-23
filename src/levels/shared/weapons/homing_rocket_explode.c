#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_12.h"
#include "names/levels/shared.h"

typedef struct { u8 p0[0x20]; u8 b20; u8 p21[0x47]; void *w68; } M_3D5548;
typedef struct {
    void (*fn0)(void *);
} Iface;
typedef struct {
    char pad0[0x30];
    int timer;
    char pad34[0x3E - 0x34];
    unsigned char b62;
    char pad3F[0x40 - 0x3F];
    float f64;
} Vars;
typedef struct {
    char pad0[0x30];
    unsigned char b48;
    char pad31[0x32 - 0x31];
    short h50;
} Obj;

typedef int u128_t __attribute__((mode(TI)));

/* declared by functions of L12_003D4B18.c, which this file was cut from */
extern void moby_set_state(Obj *, int, int);

/* localdecomp:start func_L12_003D5A50 */
#include "vu0.h"

/* `homing_rocket_explode` log:
   - first draft: 100 diff (missing `vec_set_length` prototype), then 12 diff.
   - idx/array pointer taken before the 1.0f store; .extern 4 on the .lit flags (they go through $gp).
   - the three 0.0f stores through a float temporary in the order EC, DC, CC give retail's swc1 order.
   - else-branch stores 0x34 then 0x30; 26 deg constant 0.45378560f.
   - last 6 diff: the 0x2700($gp) load scheduled after the v+0x34 store; `homing_rocket_shake_enabled`/DEFC8 are
     tunables in the level's .lit (read-only), declared const: MATCH.
*/

typedef struct {
    u8 p0[0x20];
    f32 f20;
    s32 i24;
    s32 i28;
    s32 i2C;
    u8 p30[0x380 - 0x30];
    vu0_v4 v380;
    u8 p390[0x460 - 0x390];
} RocketShakeCamera;

extern s32 current_view_index;
__asm__(".extern D_001D52F0, 16");
extern RocketShakeCamera camera_transform_rilgar[];
extern const s32 homing_rocket_shake_enabled;
__asm__(".extern D_L12_001DEFB0, 4");
extern const s32 homing_rocket_flash_enabled;
__asm__(".extern D_L12_001DEFC8, 4");
extern void moby_play_sound(s32, s32, void *);
extern void particle_free(void *);
extern void gravity_direction(void *, void *, s32);
extern void vec_set_length(void *, void *, f32);
extern void vec3_cross(void *, void *, void *);
extern s32 sphere_frustum_classify(void *, f32);
extern f32 vec_distance_squared(void *, void *);
extern f32 vec3_dot(void *, void *);
extern f32 fast_asin(f32);
extern void homing_rocket_blast_particles(void *, void *);

/* Starts the rocket's explosion: hides it, sets state 4, plays a sound, frees the trail, turns
   it to face the camera and shakes the view or flags a screen flash when the blast is on screen
   and close. Then spawns the explosion particles. */
void homing_rocket_explode(u8 *moby, u8 *pvars) {
    vu0_v4 to_camera;
    vu0_v4 up;
    vu0_v4 sphere;
    vu0_v4 to_blast;
    RocketShakeCamera *camera;

    moby[0x31] = 0;
    moby[0x30] = 0xFF;
    *(u16 *)(moby + 0x34) |= 1;
    moby_set_state((Obj *)moby, 4, -1);
    moby_play_sound(1, 0, moby);
    if (*(void **)(pvars + 0x2C) != 0) {
        particle_free(*(void **)(pvars + 0x2C));
        *(void **)(pvars + 0x2C) = 0;
    }
    camera = &camera_transform_rilgar[current_view_index];
    *(f32 *)(moby + 0x1C) = 1.0f;
    vec_sub_ba(&to_camera, camera, moby + 0x10);
    vec_set_length(&to_camera, &to_camera, 1.0f);
    gravity_direction(moby + 0x10, &up, 1);
    *(u128_t *)(moby + 0xC0) = *(u128_t *)&to_camera;
    vec3_cross(moby + 0xD0, moby + 0xC0, &up);
    vec_set_length(moby + 0xD0, moby + 0xD0, 1.0f);
    vec3_cross(moby + 0xE0, moby + 0xD0, moby + 0xC0);
    {
        f32 z = 0.0f;
        *(f32 *)(moby + 0xEC) = z;
        *(f32 *)(moby + 0xDC) = z;
        *(f32 *)(moby + 0xCC) = z;
    }
    *(s32 *)(pvars + 0x24) = 42;
    *(u128_t *)&sphere = *(u128_t *)(moby + 0x10);
    sphere.w = 5.25f;
    if (sphere_frustum_classify(&sphere, 128.0f) == 1) {
        *(s32 *)(pvars + 0x34) = 8;
        if (homing_rocket_shake_enabled != 0) {
            if (vec_distance_squared(moby + 0x10, &camera_transform_rilgar[current_view_index]) < 2304.0f) {
                camera_transform_rilgar[0].i28 = 33;
                camera_transform_rilgar[0].f20 = 0.075f;
                camera_transform_rilgar[0].i2C = 0;
            }
        }
        if (homing_rocket_flash_enabled != 0) {
            f32 a;
            vec_sub_ab(&to_blast, moby + 0x10, &camera_transform_rilgar[current_view_index]);
            vec_set_length(&to_blast, &to_blast, 1.0f);
            a = fast_asin(vec3_dot(&to_blast, &camera_transform_rilgar[current_view_index].v380));
            *(s32 *)(pvars + 0x30) = 0;
            if (1.5707964f - a < 0.45378560f) {
                *(s32 *)(pvars + 0x30) = 1;
            }
        }
    } else {
        *(s32 *)(pvars + 0x34) = 0;
        *(s32 *)(pvars + 0x30) = 0;
    }
    homing_rocket_blast_particles(moby, &up);
}
/* localdecomp:end func_L12_003D5A50 */

#include "common.h"
#include "vu0.h"

/* declared by functions of L05_003AFC08.c, which this file was cut from */
extern f32 func_003824E0(f32, f32);

/* localdecomp:start func_L05_003B1A40 */
extern void func_0038D890(void *, void *, void *, f32);
extern void func_0038CF68(void *, void *, f32);
extern f32 func_0038D160(f32, f32);
extern f32 func_00382538(void);
extern s32 func_L05_0043F7E0(void *, void *, void *, void *, void *, void *, void *, f32);
typedef struct {
    vu0_v4 pos;
    u8 pad10[0x370];
    vu0_v4 forward;
    u8 pad390[0x98];
    f32 fov;
} G_003B1A40;
extern G_003B1A40 D_L05_001E2700_003B1A40;
extern u8 D_L05_001D9AE0[8];
extern f32 D_001DE7B0_sda[2];
__asm__(".extern D_001DE7B0_sda, 4");

/* Picks where the orbiting boss flies next: a random direction inside the camera's view is
   followed to the orbit circle, falling back to a random angle. Also rolls a new goal radius and
   height. */
void func_L05_003B1A40(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    vu0_v4 *view_forward = &D_L05_001E2700_003B1A40.forward;
    vu0_v4 direction;
    vu0_v4 camera_pos;
    vu0_v4 ray_end;
    f32 hit_times[2];
    vu0_v4 hit_points[2];
    s32 i;
    s32 best;
    f32 view_fraction;
    f32 variation;

    view_fraction = func_003824E0(-0.5f, 0.5f);
    func_0038D890(&direction, view_forward, D_L05_001D9AE0, view_fraction * D_L05_001E2700_003B1A40.fov);
    *(vu0_q *)&camera_pos = *(vu0_q *)&D_L05_001E2700_003B1A40.pos;
    direction.z = 0;
    func_0038CF68(&direction, &direction, 300.0f);
    vec_add_ab(&ray_end, &camera_pos, &direction);
    func_L05_0043F7E0(&hit_points[0], &hit_points[1], &hit_times[0], &hit_times[1], &camera_pos, &ray_end, D_001DE7B0_sda, *(f32 *)(pvars + 0x28C));
    best = -1;
    for (i = 0; i < 2; i++) {
        if (0.0f < hit_times[i]) {
            best = i;
        }
    }
    if (best == -1) {
        *(f32 *)(pvars + 0x27C) = func_00382538();
    } else {
        *(f32 *)(pvars + 0x27C) = func_0038D160(hit_points[best].x - D_001DE7B0_sda[0], hit_points[best].y - D_001DE7B0_sda[1]);
    }
    variation = 1.76f;
    *(f32 *)(pvars + 0x290) = func_003824E0(-variation, variation) + 22.0f;
    variation = 1.1f;
    *(f32 *)(pvars + 0x284) = func_003824E0(-variation, variation) + 5.5f;
}
/* localdecomp:end func_L05_003B1A40 */

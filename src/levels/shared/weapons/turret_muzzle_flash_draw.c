#include "common.h"
#include "names/levels/data_12.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_12.h"
#include "names/levels/shared.h"
#include "structs/moby.h"


/* localdecomp:start func_L12_003D8DB8 */
#include "vu0.h"

typedef struct {
    vu0_v4 q[4];
    s32 k[4];
    f32 e0[4];
    f32 f0[4];
    u8 pad[0x20];
} TurretMuzzleFlashQuad;

extern f32 turret_muzzle_flash_offset;
__asm__(".extern D_L12_001DF0E4, 4");
extern vu0_v4 view_camera_position;
extern s32 timer_tick(void *);
extern f32 rand_range(f32, f32);
extern void moby_joint_matrix(void *, s32, void *);
extern void vec_set_length(void *, void *, f32);
extern void vec3_cross(void *, void *, void *);
extern void fx_quad_setup(void *, s32, s32, s32);
extern void fx_quad_draw(void *, void *, s32);

/* Draw callback for the muzzle flash: while the timer at pvars +0x198 runs, draws a randomly
   sized textured quad at joint 3, turned towards the camera around the barrel axis. */
void turret_muzzle_flash_draw(struct Moby *moby) {
    vu0_v4 flash_matrix[4];
    vu0_v4 joint_matrix[4];
    vu0_v4 offset;
    TurretMuzzleFlashQuad quad;
    f32 width;
    f32 length;
    s32 i;

    if (timer_tick((u8 *)moby->pvar + 0x198) != 0) {
        return;
    }
    width = rand_range(0.75f, 0.95f);
    length = rand_range(2.0f, 2.5f);
    moby_joint_matrix(moby, 3, joint_matrix);
    vec_set_length(&offset, &joint_matrix[1], turret_muzzle_flash_offset);
    vec_add_ba(&joint_matrix[3], &joint_matrix[3], &offset);
    vec_set_length(&flash_matrix[0], &joint_matrix[1], -1.0f);
    vec_sub_ba(&flash_matrix[1], &view_camera_position, &joint_matrix[3]);
    vec3_cross(&flash_matrix[2], &flash_matrix[1], &flash_matrix[0]);
    vec_set_length(&flash_matrix[2], &flash_matrix[2], width);
    vec_set_length(&flash_matrix[0], &flash_matrix[0], length);
    flash_matrix[0].w = 0.0f;
    flash_matrix[1].w = 0.0f;
    flash_matrix[2].w = 0.0f;
    fx_quad_setup(&quad, 0x3F, 1, 0x80);
    quad.e0[0] = 0.0f;
    quad.e0[1] = 0.0f;
    quad.e0[2] = 0.0f;
    quad.e0[3] = 1.0f;
    quad.f0[0] = 1.0f;
    quad.f0[1] = 0.0f;
    quad.f0[2] = 1.0f;
    quad.f0[3] = 1.0f;
    for (i = 0; i < 4; i++) {
        qzero(&quad.q[i]);
        quad.q[i].x = (i < 2) ? 0.0f : 1.0f;
        quad.q[i].y = 0.0f;
        quad.q[i].z = (i & 1) ? 1.0f : -1.0f;
        quad.q[i].w = 1.0f;
        quad.k[i] = 0x7FFFFFFF;
    }
    flash_matrix[3] = joint_matrix[3];
    flash_matrix[3].w = 1.0f;
    fx_quad_draw(&quad, flash_matrix, 0);
    fx_quad_draw(&quad, flash_matrix, 0);
    fx_quad_draw(&quad, flash_matrix, 0);
    fx_quad_draw(&quad, flash_matrix, 0);
    fx_quad_draw(&quad, flash_matrix, 0);
    fx_quad_draw(&quad, flash_matrix, 0);
}
/* localdecomp:end func_L12_003D8DB8 */

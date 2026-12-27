#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001e29c0.h"
#include "structs/shared_weapons_records.h"

/* localdecomp:start func_L01_003743C8 */
#include "vu0.h"

typedef struct {
    vu0_v4 vertices[4];   /* 0x00 */
    u32 colors[4];        /* 0x40 */
    f32 values[8];        /* 0x50 */
    u8 pad70[0x20];
} RiftFlameQuad;

__asm__(".extern D_L01_001DDA44, 4");
extern s32 rift_fire_large_effects;
extern u8 camera_position[];
extern f32 rand_range(f32, f32);
extern void vec_set_length(f32, void *, void *);
extern void vec3_cross(void *, void *, void *);
extern void fx_quad_setup(void *, s32, s32, s32);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern void fx_quad_draw(void *, void *, s32);

/*
 * Draws one of the Rift Inducer's firing flames: a quad that starts at the point in the moby's
 * pvars, runs back along its aim direction and faces the camera, with a random width and length.
 */
void rift_fire_flame_draw(void *object) {
    vu0_v4 axes[4];
    RiftFlameQuad quad;
    vu0_v4 local_offset;
    struct RiftFireFlameRecord *obj = object;
    u8 *pvars = obj->pvars;
    f32 width, height;
    s32 i;

    if (rift_fire_large_effects) {
        width = rand_range(0.75f, 0.95f);
        height = rand_range(2.0f, 2.5f);
    } else {
        width = rand_range(0.275f, 0.475f);
        height = rand_range(1.0f, 1.3f);
    }
    vec_set_length(-1.0f, &axes[0], pvars + 0x40);
    vec_sub_ba(&axes[1], camera_position, &obj->unk_10);
    vec3_cross(&axes[2], &axes[1], &axes[0]);
    vec_set_length(width, &axes[2], &axes[2]);
    vec_set_length(height, &axes[0], &axes[0]);
    *(s32 *)&axes[0].w = 0;
    *(s32 *)&axes[1].w = 0;
    *(s32 *)&axes[2].w = 0;
    if (rift_fire_large_effects) {
        fx_quad_setup(&quad, 0x3F, 1, 0x80);
    } else {
        fx_quad_setup(&quad, 0x3E, 1, 0x80);
    }
    quad.values[0] = 0;
    quad.values[1] = 0;
    quad.values[2] = 0;
    quad.values[3] = 1;
    quad.values[4] = 1;
    quad.values[5] = 0;
    quad.values[6] = 1;
    quad.values[7] = 1;
    for (i = 0; i < 4; i++) {
        qzero(&quad.vertices[i]);
        if (i < 2) quad.vertices[i].x = 0;
        else quad.vertices[i].x = 1;
        quad.vertices[i].y = 0;
        if (i & 1) quad.vertices[i].z = 1;
        else quad.vertices[i].z = -1;
        quad.vertices[i].w = 1;
        quad.colors[i] = 0x7FFFFFFF;
    }
    {
        f32 offset = -1.0f;
        if (rift_fire_large_effects) offset = -2.0f;
        *(vu0_q *)&local_offset = 0;
        local_offset.y = offset;
    }
    vec_rotate_by_matrix(&axes[3], &local_offset, &obj->unk_C0);
    vec_add_ba(&axes[3], &axes[3], pvars + 0x10);
    axes[3].w = 1.0f;
    fx_quad_draw(&quad, axes, 0);
}
/* localdecomp:end func_L01_003743C8 */

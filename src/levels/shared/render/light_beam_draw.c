#include "common.h"
#include "names/levels/data_12.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_12.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "vu0.h"

/* localdecomp:start func_L12_003D73C0 */
typedef struct {
    vu0_v4 q[4];
    s32 k[4];
    f32 e0[4];
    f32 f0[4];
    u8 pad[0x20];
} LightBeamQuad;

extern s32 level_frame_counter_rilgar;
extern u8 light_beam_colors[][3] __attribute__((section(".sdata")));
__asm__(".extern D_L12_001DF010, 4");
extern vu0_v4 view_camera_position;

typedef struct {
    /* 0x00 */ u8 pad_00[0x44];
    /* 0x44 */ s32 colour_index;
} LightBeamDrawVars;


/* Draw callback for a vertical beam 500 units tall from the moby, facing the camera: a wide
   scrolling glow and a narrower-textured second layer, colored from the table at `light_beam_colors`
   by the index at pvars +0x44. */
void light_beam_draw(struct Moby *moby)
{
    extern void vec3_cross(void *, void *, void *);
    extern void vec_set_length(void *, void *, f32);
    extern void fx_quad_setup(void *, s32, s32, s32);
    extern void fx_quad_draw(void *, s32, s32);
    vu0_v4 top;
    vu0_v4 from_camera;
    vu0_v4 up;
    vu0_v4 side;
    LightBeamQuad quad;
    s32 colour_index;
    s32 green;
    s32 blue;
    s32 red;
    u32 colour;
    u32 colour2;
    f32 scroll;
    f32 *p;
    s32 i;
    s32 n;

    colour_index = ((LightBeamDrawVars *)moby->pvar)->colour_index;
    blue = light_beam_colors[colour_index][0];
    green = light_beam_colors[colour_index][1];
    red = light_beam_colors[colour_index][2];
    fx_quad_setup(&quad, 0x17, 0, 0x80);
    colour = 0x40000000 | (red << 16) | (green << 8) | blue;
    quad.k[3] = colour;
    quad.k[2] = colour;
    quad.k[1] = colour;
    quad.k[0] = colour;
    quad.e0[0] = 0.0f;
    quad.e0[1] = 0.0f;
    quad.e0[3] = 1.0f;
    quad.e0[2] = 0.0f;
    quad.f0[2] = 5.0f;
    quad.f0[1] = 0.0f;
    quad.f0[3] = 1.0f;
    quad.f0[0] = 5.0f;
    scroll = (f32)(level_frame_counter_rilgar % 10) / 10.0f;
    p = &quad.e0[0];
    for (i = 3; i >= 0; i--) {
        *p = *p - scroll;
        if (*p <= 7.0f) {
            *p = *p + 7.0f;
        }
        p += 2;
    }
    top = moby->position;
    top.z = top.z + 500.0f;
    vec_sub_ba(&from_camera, &moby->position, &view_camera_position);
    vec_sub_ab(&up, &top, &moby->position);
    vec3_cross(&side, &from_camera, &up);
    vec_set_length(&side, &side, 2.0f);
    vec_add_ba(&quad.q[0], &moby->position, &side);
    vec_sub_ab(&quad.q[1], &moby->position, &side);
    vec_add_ba(&quad.q[2], &top, &side);
    vec_sub_ab(&quad.q[3], &top, &side);
    fx_quad_draw(&quad, 0, 0);

    fx_quad_setup(&quad, 0xE, 1, 0x80);
    colour2 = 0x40000000 | (red << 16) | (green << 8) | (blue + 0x20 < 0x100 ? blue + 0x20 : 0xFF);
    quad.k[3] = colour2;
    quad.k[2] = colour2;
    quad.k[1] = colour2;
    quad.k[0] = colour2;
    quad.e0[0] = 0.0f;
    quad.e0[1] = 0.0f;
    quad.e0[2] = 0.0f;
    quad.e0[3] = 1.0f;
    quad.f0[0] = 1.0f;
    quad.f0[1] = 0.0f;
    quad.f0[2] = 1.0f;
    quad.f0[3] = 1.0f;
    vec_set_length(&side, &side, 6.0f);
    vec_add_ba(&quad.q[0], &moby->position, &side);
    vec_sub_ab(&quad.q[1], &moby->position, &side);
    vec_add_ba(&quad.q[2], &top, &side);
    vec_sub_ab(&quad.q[3], &top, &side);
    fx_quad_draw(&quad, 0, 0);
}
/* localdecomp:end func_L12_003D73C0 */

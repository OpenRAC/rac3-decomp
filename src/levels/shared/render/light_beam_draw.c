#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L12_003D73C0 */
typedef struct {
    vu0_v4 q[4];
    s32 k[4];
    f32 e0[4];
    f32 f0[4];
    u8 pad[0x20];
} S_003D73C0;

extern s32 D_L12_001DF840;
extern u8 D_L12_001DF010[][3] __attribute__((section(".sdata")));
__asm__(".extern D_L12_001DF010, 4");
extern vu0_v4 D_L12_001E2700;

/* Draw callback for a vertical beam 500 units tall from the moby, facing the camera: a wide
   scrolling glow and a narrower-textured second layer, colored from the table at D_L12_001DF010
   by the index at pvars +0x44. */
void func_L12_003D73C0(u8 *moby)
{
    extern void func_0038CE90(void *, void *, void *);
    extern void func_0038CF68(void *, void *, f32);
    extern void func_003D93B0(void *, s32, s32, s32);
    extern void func_003D2DA0(void *, s32, s32);
    vu0_v4 top;
    vu0_v4 from_camera;
    vu0_v4 up;
    vu0_v4 side;
    S_003D73C0 quad;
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

    colour_index = *(s32 *)(*(u8 **)(moby + 0x68) + 0x44);
    blue = D_L12_001DF010[colour_index][0];
    green = D_L12_001DF010[colour_index][1];
    red = D_L12_001DF010[colour_index][2];
    func_003D93B0(&quad, 0x17, 0, 0x80);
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
    scroll = (f32)(D_L12_001DF840 % 10) / 10.0f;
    p = &quad.e0[0];
    for (i = 3; i >= 0; i--) {
        *p = *p - scroll;
        if (*p <= 7.0f) {
            *p = *p + 7.0f;
        }
        p += 2;
    }
    top = *(vu0_v4 *)(moby + 0x10);
    top.z = top.z + 500.0f;
    vec_sub_ba(&from_camera, moby + 0x10, &D_L12_001E2700);
    vec_sub_ab(&up, &top, moby + 0x10);
    func_0038CE90(&side, &from_camera, &up);
    func_0038CF68(&side, &side, 2.0f);
    vec_add_ba(&quad.q[0], moby + 0x10, &side);
    vec_sub_ab(&quad.q[1], moby + 0x10, &side);
    vec_add_ba(&quad.q[2], &top, &side);
    vec_sub_ab(&quad.q[3], &top, &side);
    func_003D2DA0(&quad, 0, 0);

    func_003D93B0(&quad, 0xE, 1, 0x80);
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
    func_0038CF68(&side, &side, 6.0f);
    vec_add_ba(&quad.q[0], moby + 0x10, &side);
    vec_sub_ab(&quad.q[1], moby + 0x10, &side);
    vec_add_ba(&quad.q[2], &top, &side);
    vec_sub_ab(&quad.q[3], &top, &side);
    func_003D2DA0(&quad, 0, 0);
}
/* localdecomp:end func_L12_003D73C0 */

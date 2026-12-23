#include "common.h"

/* localdecomp:start func_L01_00420E80 */
#include "vu0.h"

typedef int u128_t __attribute__((mode(TI)));

extern f32 func_0038D0B0(f32);
extern f32 func_0038D098(f32);
extern s32 D_L01_001E1068;
__asm__(".extern D_L01_001E1068, 16");
extern u8 D_L01_001DA170[];
extern s32 D_001D4BD0;
extern s32 D_001D4BD4;
extern s32 D_L01_001DFD0C;
__asm__(".extern D_001D4BD0, 16");
__asm__(".extern D_001D4BD4, 16");
__asm__(".extern D_L01_001DFD0C, 16");

/* Draws a rotated textured quad centered on (x, y): w and h are half sizes, angle is in radians
   and q holds the four corner colors. With flag set the quad only spans one side of the center
   along the width. */
void func_L01_00420E80(s32 texture_width, s32 texture_height, long tex0, s32 one_sided, s32 *colors, f32 x, f32 y, f32 w, f32 h, f32 angle) {
    vu0_v4 height_axis, width_axis, center, p2, p3, p1, p4, z;
    u8 *packet, *vertices;
    s32 u_fixed, v_fixed;

    center.x = x;
    center.y = y;
    height_axis.x = h * func_0038D0B0(angle);
    height_axis.y = h * func_0038D098(angle);
    width_axis.x = -w * func_0038D098(angle);
    width_axis.y = w * func_0038D0B0(angle);
    if (one_sided != 0) {
        *(vu0_q *)&z = 0;
        vec_add_ab(&p1, &center, &height_axis);
        vec_add_ab(&p1, &p1, &z);
        vec_sub_ab(&p2, &center, &height_axis);
        vec_add_ab(&p2, &p2, &z);
        vec_sub_ab(&p3, &center, &height_axis);
        vec_sub_ab(&p3, &p3, &width_axis);
        vec_add_ab(&p4, &center, &height_axis);
        vec_sub_ab(&p4, &p4, &width_axis);
    } else {
        vec_add_ab(&p4, &center, &height_axis);
        vec_sub_ab(&p4, &p4, &width_axis);
        vec_add_ab(&p1, &center, &height_axis);
        vec_add_ab(&p1, &p1, &width_axis);
        vec_sub_ab(&p3, &center, &height_axis);
        vec_sub_ab(&p3, &p3, &width_axis);
        vec_sub_ab(&p2, &center, &height_axis);
        vec_add_ab(&p2, &p2, &width_axis);
    }
    *(s32 *)(D_L01_001E1068 + 0) = 0x10000008;
    *(s32 *)(D_L01_001E1068 + 4) = 0;
    *(s32 *)(D_L01_001E1068 + 8) = 0;
    *(s32 *)(D_L01_001E1068 + 0xC) = 0x50000008;
    packet = (u8 *)D_L01_001E1068 + 0x10;
    D_L01_001E1068 = (s32)packet;
    *(u128_t *)packet = *(u128_t *)D_L01_001DA170;
    vertices = (u8 *)D_L01_001E1068 + 0x10;
    D_L01_001E1068 = (s32)vertices;
    u_fixed = texture_width << 4;
    v_fixed = texture_height << 20;
    *(long *)(vertices + 0x00) = tex0;
    *(long *)(vertices + 0x08) = 0x15C;
    *(long *)(vertices + 0x10) = colors[0];
    *(long *)(vertices + 0x18) = 0;
    *(long *)(vertices + 0x20) = ((s32)p2.x + D_001D4BD0 - 8) | ((long)((s32)p2.y + D_001D4BD4 - 8) << 16) | ((long)D_L01_001DFD0C << 32);
    *(long *)(vertices + 0x28) = colors[1];
    *(long *)(vertices + 0x30) = u_fixed;
    *(long *)(vertices + 0x38) = ((s32)p3.x + D_001D4BD0 - 8) | ((long)((s32)p3.y + D_001D4BD4 - 8) << 16) | ((long)D_L01_001DFD0C << 32);
    *(long *)(vertices + 0x40) = colors[2];
    *(long *)(vertices + 0x48) = v_fixed;
    *(long *)(vertices + 0x50) = ((s32)p1.x + D_001D4BD0 - 8) | ((long)((s32)p1.y + D_001D4BD4 - 8) << 16) | ((long)D_L01_001DFD0C << 32);
    *(long *)(vertices + 0x58) = colors[3];
    *(long *)(vertices + 0x60) = v_fixed + u_fixed;
    *(long *)(vertices + 0x68) = ((s32)p4.x + D_001D4BD0 - 8) | ((long)((s32)p4.y + D_001D4BD4 - 8) << 16) | ((long)D_L01_001DFD0C << 32);
    D_L01_001E1068 = D_L01_001E1068 + 0x70;
}
/* localdecomp:end func_L01_00420E80 */

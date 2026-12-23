#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/camera/draw_camera_facing_quad.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
extern void fx_billboard_draw(void *, s32, f32, f32);
/* --- end of declarations from other files --- */

/* declarations of 3C5608.c's earlier functions */
extern void vec_set_length(s32 a, s32 b, f32 x);
extern void vec_scale(f32 *, void *, f32);
extern void vec_set_length(s32, s32, f32);
extern void vec3_cross(f32 *, f32 *, s32);

/* localdecomp:start func_003C5810 */
#include "vu0.h"
typedef int Q_003C5810 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_003C5810;
typedef struct { V_003C5810 corners[4]; s32 color[4]; f32 uv[8]; long regs[4]; } CameraFacingQuadPacket;
extern V_003C5810 camera_eye_position;
__asm__(".extern D_001D9180, 4");
extern V_003C5810 camera_quad_corners[] __attribute__((section(".sdata")));
extern long fx_tex0(s32);
extern void vec4_transform();
extern void fx_quad_draw();

/* Draws an additively blended square of texture 11 facing the camera, centered distance units
   from pos toward it; color tints all four corners and scale sets the size. */
void fx_billboard_draw(void *pos_ptr, s32 color, f32 scale, f32 distance) {
    CameraFacingQuadPacket packet;
    V_003C5810 axis, to_camera, right, up, pos, offset;
    V_003C5810 *corner = camera_quad_corners;
    V_003C5810 *vertex;
    s32 i;

    *(Q_003C5810 *)&axis = 0;
    axis.z = 1.0f;
    axis.w = 1.0f;
    packet.regs[1] = fx_tex0(11);
    packet.regs[3] = 0x8000000048L;
    packet.regs[2] = 0xFF9000000260L;
    packet.regs[0] = 5;
    *(Q_003C5810 *)&pos = *(Q_003C5810 *)pos_ptr;
    packet.uv[0] = 0;
    packet.uv[1] = 0;
    packet.uv[2] = 0;
    packet.uv[3] = 1.0f;
    packet.uv[4] = 1.0f;
    packet.uv[5] = 0;
    packet.uv[6] = 1.0f;
    packet.uv[7] = 1.0f;
    vec_sub_ab(&to_camera, &camera_eye_position, &pos);
    vec_set_length((s32)&to_camera, (s32)&to_camera, 1.0f);
    vec3_cross(&right.x, &to_camera.x, (s32)&axis);
    vec_set_length((s32)&right, (s32)&right, 1.0f);
    vec3_cross(&up.x, &right.x, (s32)&to_camera);
    vec_scale(&offset.x, &to_camera, distance);
    vec_add_ab(&pos, &pos, &offset);
    packet.color[0] = packet.color[1] = packet.color[2] = packet.color[3] = color;
    vertex = packet.corners;
    for (i = 3; i >= 0; i--) {
        vec_scale(&vertex->x, corner, scale);
        corner++;
        vec4_transform(vertex, vertex, &to_camera);
        vertex++;
    }
    fx_quad_draw(&packet, 0, 0);
}
/* localdecomp:end func_003C5810 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003C59D8);

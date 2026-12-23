#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/effects/fx_billboard_draw.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
extern void fx_billboard_draw(void *, s32, f32, f32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_003C5458 */
/* the copy of func_003C5810 */
#include "vu0.h"
typedef int Q_003C5458 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_003C5458;
typedef struct { V_003C5458 corners[4]; s32 color[4]; f32 uv[8]; long regs[4]; } BillboardQuadPacket;
extern V_003C5458 front_published_camera;
__asm__(".extern D_001D9180, 4");
extern V_003C5458 fx_billboard_corners[] __attribute__((section(".sdata")));
extern long fx_tex0(s32);
extern void vec4_transform();
extern void fx_quad_draw();

extern void vec_scale(f32 *, void *, f32) __asm__("func_0038CE20");
extern void vec3_cross(f32 *, f32 *, s32) __asm__("func_0038CE90");
extern void vec_set_length(s32, s32, f32) __asm__("func_0038CF68");
/* Draws a camera-facing quad at pos with effect texture 11 in the given color, scaled by scale
   and pulled distance units towards the camera. */
void fx_billboard_draw(void *position, s32 color, f32 scale, f32 distance) {
    BillboardQuadPacket packet;
    V_003C5458 world_up, to_camera, right, up, pos, offset;
    V_003C5458 *corner = fx_billboard_corners;
    V_003C5458 *out_corner;
    s32 i;

    *(Q_003C5458 *)&world_up = 0;
    world_up.z = 1.0f;
    world_up.w = 1.0f;
    packet.regs[1] = fx_tex0(11);
    packet.regs[3] = 0x8000000048L;
    packet.regs[2] = 0xFF9000000260L;
    packet.regs[0] = 5;
    *(Q_003C5458 *)&pos = *(Q_003C5458 *)position;
    packet.uv[0] = 0;
    packet.uv[1] = 0;
    packet.uv[2] = 0;
    packet.uv[3] = 1.0f;
    packet.uv[4] = 1.0f;
    packet.uv[5] = 0;
    packet.uv[6] = 1.0f;
    packet.uv[7] = 1.0f;
    vec_sub_ab(&to_camera, &front_published_camera, &pos);
    vec_set_length((s32)&to_camera, (s32)&to_camera, 1.0f);
    vec3_cross(&right.x, &to_camera.x, (s32)&world_up);
    vec_set_length((s32)&right, (s32)&right, 1.0f);
    vec3_cross(&up.x, &right.x, (s32)&to_camera);
    vec_scale(&offset.x, &to_camera, distance);
    vec_add_ab(&pos, &pos, &offset);
    packet.color[0] = packet.color[1] = packet.color[2] = packet.color[3] = color;
    out_corner = packet.corners;
    for (i = 3; i >= 0; i--) {
        vec_scale(&out_corner->x, corner, scale);
        corner++;
        vec4_transform(out_corner, out_corner, &to_camera);
        out_corner++;
    }
    fx_quad_draw(&packet, 0, 0);
}
/* localdecomp:end func_003C5458 */

LINKER_REMNANT("asm/remnants", func_003C5620);

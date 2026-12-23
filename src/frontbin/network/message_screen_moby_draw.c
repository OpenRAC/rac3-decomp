#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/network/message_screen_moby_draw.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
extern void message_screen_moby_draw();
/* --- end of declarations from other files --- */


typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_3BBD98;
typedef int Q_3BBD98 __attribute__((mode(TI)));
typedef struct {
    V_3BBD98 l0;
    V_3BBD98 v[4];
    u32 col[4];
    u8 pk[0x20];
    unsigned long g[4];
    V_3BBD98 a0, b0, c0, d0, e0, f0, o100, c110, v120, v130, v140;
} L_3BBD98;
/* PAL candidate for func_003C1490 (frontbin). The US draft called func_003A26D0;
   in PAL that callee is `draw_ship_glass` (src/frontbin/3A53E8.c). */
/* localdecomp:start func_003C12A8 */
/* the copy of func_003C1660 */
#include "vu0.h"
extern void vec_set_length(s32, s32, f32);
extern u8 front_published_camera[];
typedef struct { f32 x,y,z,w; } __attribute__((aligned(16))) V_003C12A8;
typedef int Q_003C12A8 __attribute__((mode(TI)));
typedef struct {
    V_003C12A8 l0;
    V_003C12A8 v[4];
    u32 col[4];
    u8 pk[0x20];
    unsigned long g[4];
    V_003C12A8 a0,b0,c0,d0,e0,f0,o100,c110,v120,v130,v140;
} MessageScreenQuadScratch;
extern u8 message_screen_state[];
typedef struct { u8 pad[0x54]; u8 *moby; } G_003C12A8;
extern G_003C12A8 moby_display_holder;
extern V_003C12A8 D_001D8FD0_003C12A8[] __attribute__((section(".sdata")));
extern u8 D_001D9010_003C12A8[] __attribute__((section(".sdata")));
__asm__(".extern D_001D8FD0_003C12A8, 4");
__asm__(".extern D_001D9010_003C12A8, 4");
/* While the message screen is leaving (+0x51 of `message_screen_state`), draws a gray textured quad at the
   moby, turned to face the camera, with the texture from the screen's level data. Then draws the
   moby held by `moby_display_holder` through func_003C1490. */
void message_screen_moby_draw(u8 *moby)
{
    extern void screen_image_tex0_get(s32, void *);
    extern void copy_qwords(void *, void *, s32);
    extern void packet_set_gs_register(s32, unsigned long);
    extern void vec_set_length(s32, s32, f32);
    extern void vec3_cross(void *, void *, void *);
    extern void vec_scale(f32 *, void *, f32) __asm__("func_0038CE20");
    extern void vec4_transform();
    extern void fx_quad_draw();
    extern void func_003C1490(u8 *);
    MessageScreenQuadScratch draw;
    s32 i;
    u8 *screen = message_screen_state;
    if (screen[0x51] != 0) {
        screen_image_tex0_get(*(s32 *)screen, screen + 8);
        draw.l0 = *(V_003C12A8 *)(moby + 0x10);
        draw.g[1] = *(unsigned long *)(screen + 8);
        draw.g[2] = 0xFF9000000260UL;
        draw.g[3] = (0x8000UL << 24) | 0x44;
        draw.g[0] = 0;
        copy_qwords(draw.pk, D_001D9010_003C12A8, 0x20);
        packet_set_gs_register(0x47, 0x5360B);
        vec_sub_ba(&draw.v120, &front_published_camera[0], &draw.l0);
        vec_set_length((s32)&draw.v120, (s32)&draw.v120, 1.0f);
        draw.v130.x = 0;
        draw.v130.y = 0;
        draw.v130.z = -1.0f;
        draw.v130.w = 0;
        vec3_cross(&draw.v140, &draw.v130, &draw.v120);
        draw.b0 = draw.v120;
        draw.c0 = draw.v140;
        draw.a0 = draw.v130;
        draw.e0 = draw.v140;
        draw.f0 = draw.v120;
        vec_scale((f32 *)&draw.o100, &draw.a0, -1.0f);
        draw.c110 = draw.l0;
        for (i = 0; i < 4; i++) {
            draw.col[i] = 0x80808080;
            vec_scale((f32 *)&draw.v[i], &D_001D8FD0_003C12A8[i], 25.0f);
            vec4_transform(&draw.v[i], &draw.v[i], &draw.e0);
        }
        fx_quad_draw(draw.v, 0, 0);
        packet_set_gs_register(0x47, 0x5360B);
    }
    func_003C1490(moby_display_holder.moby);
}
/* localdecomp:end func_003C12A8 */

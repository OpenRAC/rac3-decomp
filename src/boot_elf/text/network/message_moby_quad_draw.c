#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/network/message_moby_quad_draw.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
extern void vec_scale(f32 *, void *, f32);
void message_screen_moby_draw();
/* --- end of declarations from other files --- */

/* localdecomp:start func_003C1660 */
#include "vu0.h"
extern void vec_set_length(s32, s32, f32);
extern u8 camera_eye_position[];
typedef struct { f32 x,y,z,w; } __attribute__((aligned(16))) V_003C1660;
typedef int Q_003C1660 __attribute__((mode(TI)));
typedef struct {
    V_003C1660 l0;
    V_003C1660 v[4];
    u32 col[4];
    u8 pk[0x20];
    unsigned long g[4];
    V_003C1660 a0,b0,c0,d0,e0,f0,o100,c110,v120,v130,v140;
} MessageQuadDraw;
extern u8 scene_caption_state_003C1660[];
typedef struct { u8 pad[0x54]; u8 *moby; } MessageMobyHolder;
extern MessageMobyHolder moby_display_holder_003C1660;
extern V_003C1660 D_001D8FD0_003C1660[] __attribute__((section(".sdata")));
extern u8 D_001D9010_003C1660[] __attribute__((section(".sdata")));
__asm__(".extern D_001D8FD0_003C1660, 4");
__asm__(".extern D_001D9010_003C1660, 4");
/* While the `scene_caption_state` record is active (+0x51), draws a gray textured quad at the moby, turned
   to face the camera position in `camera_eye_position`. Then runs func_003C1848 on the moby held by
   `moby_display_holder`. */
void message_screen_moby_draw(u8 *moby)
{
    extern void screen_image_tex0_get(s32, void *);
    extern void copy_qwords(void *, void *, s32);
    extern void packet_set_gs_register(s32, unsigned long);
    extern void vec_set_length(s32, s32, f32);
    extern void vec3_cross(void *, void *, void *);
    extern void vec_scale(f32 *, void *, f32);
    extern void vec4_transform_003C1558();
    extern void fx_quad_draw();
    extern void func_003C1848(u8 *);
    MessageQuadDraw draw;
    s32 i;
    u8 *record = scene_caption_state_003C1660;
    if (record[0x51] != 0) {
        screen_image_tex0_get(*(s32 *)record, record + 8);
        draw.l0 = *(V_003C1660 *)(moby + 0x10);
        draw.g[1] = *(unsigned long *)(record + 8);
        draw.g[2] = 0xFF9000000260UL;
        draw.g[3] = (0x8000UL << 24) | 0x44;
        draw.g[0] = 0;
        copy_qwords(draw.pk, D_001D9010_003C1660, 0x20);
        packet_set_gs_register(0x47, 0x5360B);
        vec_sub_ba(&draw.v120, &camera_eye_position[0], &draw.l0);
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
            vec_scale((f32 *)&draw.v[i], &D_001D8FD0_003C1660[i], 25.0f);
            vec4_transform_003C1558(&draw.v[i], &draw.v[i], &draw.e0);
        }
        fx_quad_draw(draw.v, 0, 0);
        packet_set_gs_register(0x47, 0x5360B);
    }
    func_003C1848(moby_display_holder_003C1660.moby);
}
/* localdecomp:end func_003C1660 */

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
extern u8 scene_caption_state_003C1558[];
extern u8 moby_display_holder_003C1558[];
extern V_3BBD98 camera_eye_position_003C1558;
extern u8 D_1D8FD0_003C1558[8];
extern u8 D_1D9010_003C1558[8];
extern void screen_image_tex0_get(s32, void *);
extern void copy_qwords(void *, void *, s32);
extern void packet_set_gs_register(s32, unsigned long);
extern void vec_set_length_003C1558(void *, void *, f32);
extern void vec3_cross(void *, void *, void *);
extern void vec_scale_003C1558(void *, void *, f32);
extern void vec4_transform_003C1558(void *, void *, void *);
extern void fx_quad_draw();
extern void func_003C1848_003C1558(void *);
extern void emit_thruster_flame_pair(void *);
extern void draw_particles();

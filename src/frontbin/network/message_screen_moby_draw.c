#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/network/message_screen_moby_draw.h"
#include "structs/frontbin_records.h"
#include "structs/moby.h"
#include "structs/network_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void message_screen_moby_draw();
/* --- end of declarations from other files --- */


/* localdecomp:start func_003C12A8 */
/* the copy of `message_screen_moby_draw` */
#include "vu0.h"
#include "structs/cutscene.h"
extern void vec_set_length(s32, s32, f32);
extern u8 front_published_camera[];
extern u8 message_screen_state[];
extern CutscenePlayback cutscene_playback;
extern vu0_v4 D_001D8FD0_003C12A8[] __attribute__((section(".sdata")));
extern u8 D_001D9010_003C12A8[] __attribute__((section(".sdata")));
__asm__(".extern D_001D8FD0_003C12A8, 4");
__asm__(".extern D_001D9010_003C12A8, 4");
/* While the message screen is leaving (+0x51 of `message_screen_state`), draws a gray textured quad at the
   moby, turned to face the camera, with the texture from the screen's level data. Then draws the
   moby held by `cutscene_playback` through `results_ship_draw`. */
void message_screen_moby_draw(struct Moby *moby)
{
    extern void screen_image_tex0_get(s32, void *);
    extern void copy_qwords(void *, void *, s32);
    extern void packet_set_gs_register(s32, unsigned long);
    extern void vec_set_length(s32, s32, f32);
    extern void vec3_cross(void *, void *, void *);
    extern void vec_scale(f32 *, void *, f32) __asm__("func_0038CE20");
    extern void vec4_transform();
    extern void fx_quad_draw();
    extern void results_ship_draw(u8 *);
    MessageQuadDraw draw;
    s32 i;
    struct MessageScreenMobyRecord *screen = message_screen_state;
    if (screen->unk_51 != 0) {
        screen_image_tex0_get(screen->texture, &screen->tex0_out);
        draw.unk_00 = *(vu0_v4 *)&moby->position;
        draw.g[1] = screen->tex0_out;
        draw.g[2] = 0xFF9000000260UL;
        draw.g[3] = (0x8000UL << 24) | 0x44;
        draw.g[0] = 0;
        copy_qwords(draw.pk, D_001D9010_003C12A8, 0x20);
        packet_set_gs_register(0x47, 0x5360B);
        vec_sub_ba(&draw.unk_120, &front_published_camera[0], &draw.unk_00);
        vec_set_length((s32)&draw.unk_120, (s32)&draw.unk_120, 1.0f);
        draw.unk_130.x = 0;
        draw.unk_130.y = 0;
        draw.unk_130.z = -1.0f;
        draw.unk_130.w = 0;
        vec3_cross(&draw.unk_140, &draw.unk_130, &draw.unk_120);
        draw.b0 = draw.unk_120;
        draw.c0 = draw.unk_140;
        draw.a0 = draw.unk_130;
        draw.e0 = draw.unk_140;
        draw.f0 = draw.unk_120;
        vec_scale((f32 *)&draw.o100, &draw.a0, -1.0f);
        draw.unk_110 = draw.unk_00;
        for (i = 0; i < 4; i++) {
            draw.col[i] = 0x80808080;
            vec_scale((f32 *)&draw.v[i], &D_001D8FD0_003C12A8[i], 25.0f);
            vec4_transform(&draw.v[i], &draw.v[i], &draw.e0);
        }
        fx_quad_draw(draw.v, 0, 0);
        packet_set_gs_register(0x47, 0x5360B);
    }
    results_ship_draw(cutscene_playback.ship);
}
/* localdecomp:end func_003C12A8 */

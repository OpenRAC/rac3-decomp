#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/network/message_moby_quad_draw.h"
#include "structs/boot_elf_records.h"
#include "structs/moby.h"
#include "structs/network_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void vec_scale(f32 *, void *, f32);
void message_screen_moby_draw();
/* --- end of declarations from other files --- */

/* localdecomp:start func_003C1660 */
#include "vu0.h"
#include "structs/cutscene.h"
extern void vec_set_length(s32, s32, f32);
extern u8 camera_eye_position[];
extern u8 scene_caption_state[];
extern CutscenePlayback cutscene_playback;
extern vu0_v4 D_001D8FD0_003C1660[] __attribute__((section(".sdata")));
extern u8 D_001D9010_003C1660[] __attribute__((section(".sdata")));
__asm__(".extern D_001D8FD0_003C1660, 4");
__asm__(".extern D_001D9010_003C1660, 4");
/*
 * While the `scene_caption_state` record is active, draws a gray textured quad at the moby, turned
 * to face the camera position in `camera_eye_position`. Then runs `results_ship_draw` on the moby
 * held by `cutscene_playback`.
 */
void message_screen_moby_draw(struct Moby *moby)
{
    extern void screen_image_tex0_get(s32, void *);
    extern void copy_qwords(void *, void *, s32);
    extern void packet_set_gs_register(s32, unsigned long);
    extern void vec_set_length(s32, s32, f32);
    extern void vec3_cross(void *, void *, void *);
    extern void vec_scale(f32 *, void *, f32);
    extern void vec4_transform_003C1558();
    extern void fx_quad_draw();
    extern void results_ship_draw(u8 *);
    MessageQuadDraw draw;
    s32 i;
    struct SceneCaptionState *record = scene_caption_state;
    if (record->unk_51 != 0) {
        screen_image_tex0_get(record->image, &record->tex0_out);
        draw.unk_00 = *(vu0_v4 *)&moby->position;
        draw.g[1] = record->tex0_out;
        draw.g[2] = 0xFF9000000260UL;
        draw.g[3] = (0x8000UL << 24) | 0x44;
        draw.g[0] = 0;
        copy_qwords(draw.pk, D_001D9010_003C1660, 0x20);
        packet_set_gs_register(0x47, 0x5360B);
        vec_sub_ba(&draw.unk_120, &camera_eye_position[0], &draw.unk_00);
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
            vec_scale((f32 *)&draw.v[i], &D_001D8FD0_003C1660[i], 25.0f);
            vec4_transform_003C1558(&draw.v[i], &draw.v[i], &draw.e0);
        }
        fx_quad_draw(draw.v, 0, 0);
        packet_set_gs_register(0x47, 0x5360B);
    }
    results_ship_draw(cutscene_playback.ship);
}
/* localdecomp:end func_003C1660 */

extern void screen_image_tex0_get(s32, void *);
extern void copy_qwords(void *, void *, s32);
extern void packet_set_gs_register(s32, unsigned long);
extern void vec3_cross(void *, void *, void *);
extern void vec4_transform_003C1558(void *, void *, void *);
extern void fx_quad_draw();

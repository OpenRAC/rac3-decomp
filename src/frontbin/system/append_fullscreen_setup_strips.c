#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/system/append_fullscreen_setup_strips.h"
#include "vu0.h"
#include "structs/globals_system.h"
#include "structs/system_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void draw_shadows();
/* --- end of declarations from other files --- */

/* declarations of 3CB890.c's earlier functions (tools/port_from_us.py) */
void build_shadow_sphere_outline(s16 *);
void build_shadow_capsule_outline(s16 *);

/* localdecomp:start func_003D1030 */
extern struct FrontDisplaySettings front_display_settings;
extern u32 *front_dma_cursor_003D1030;
extern void packet_set_gs_register(s32, unsigned long);
/* Appends a GIF packet of 32-pixel-wide vertical strips covering the whole screen, with the GS
   test and alpha set up for the shadow pass. */
void append_fullscreen_setup_strips(void) {
    struct FrontDisplaySettings *screen = &front_display_settings;
    s32 width = screen->x;
    s32 height = screen->y;
    s32 strip_count = width / 32;
    s32 i;
    unsigned long *gs;
    s32 out;
    packet_set_gs_register(0x42, 0x64);
    front_dma_cursor_003D1030[0] = (strip_count + 5) | 0x10000000;
    front_dma_cursor_003D1030[1] = 0;
    front_dma_cursor_003D1030[2] = 0;
    front_dma_cursor_003D1030[3] = (strip_count + 5) | 0x50000000;
    front_dma_cursor_003D1030 += 4;
    gs = (unsigned long *)front_dma_cursor_003D1030;
    gs[0] = 0x1000000000000001UL;
    gs[1] = 0xE;
    gs[2] = 0x35001;
    gs[3] = 0x47;
    gs[4] = 0x2400000000008001UL;
    gs[5] = 0x10;
    gs[6] = 0x146;
    gs[7] = 0x80808080;
    gs[8] = (strip_count | 0x8000) | 0x2400000000000000UL;
    gs[9] = 0x44;
    i = 0;
    if (i < strip_count) {
        out = 10;
        do {
            gs[out++] = (0x8000 - width * 8 + i * 0x200) | ((unsigned long)(0x8000 - height * 8) << 16);
            gs[out++] = (0x8200 - width * 8 + i * 0x200) | ((unsigned long)(height * 8 + 0x7FF0) << 16);
            i++;
        } while (i < strip_count);
    }
    front_dma_cursor_003D1030 += strip_count * 4 + 20;
}
/* localdecomp:end func_003D1030 */

/* localdecomp:start func_003D11E0 */
extern struct FrontDisplaySettings front_display_settings_003D11E0;
extern u32 *front_dma_cursor_003D11E0;
/* Appends full-screen 32-pixel-wide strips in the color rgba, followed by a flush tag. */
void append_fullscreen_clear_strips(s32 rgba) {
    struct FrontDisplaySettings *screen = &front_display_settings_003D11E0;
    s32 width = screen->x;
    s32 height = screen->y;
    s32 strip_count = width / 32;
    s32 i;
    unsigned long *gs;
    s32 out;
    front_dma_cursor_003D11E0[0] = (strip_count + 5) | 0x10000000;
    front_dma_cursor_003D11E0[1] = 0;
    front_dma_cursor_003D11E0[2] = 0;
    front_dma_cursor_003D11E0[3] = (strip_count + 5) | 0x50000000;
    front_dma_cursor_003D11E0 += 4;
    gs = (unsigned long *)front_dma_cursor_003D11E0;
    gs[0] = 0x1000000000000001UL;
    gs[1] = 0xE;
    gs[2] = 0x35801;
    gs[3] = 0x47;
    gs[4] = 0x2400000000000001UL;
    gs[5] = 0x10;
    gs[6] = 0x146;
    gs[7] = rgba;
    gs[8] = (strip_count | 0x8000) | 0x2400000000000000UL;
    gs[9] = 0x44;
    i = 0;
    if (i < strip_count) {
        out = 10;
        do {
            gs[out++] = (0x8000 - width * 8 + i * 0x200) | ((unsigned long)(0x8000 - height * 8) << 16);
            gs[out++] = (0x8200 - width * 8 + i * 0x200) | ((unsigned long)(height * 8 + 0x7FF0) << 16);
            i++;
        } while (i < strip_count);
    }
    front_dma_cursor_003D11E0 += strip_count * 4 + 20;
    front_dma_cursor_003D11E0[0] = 0x10000000;
    front_dma_cursor_003D11E0[1] = 0;
    front_dma_cursor_003D11E0[2] = 0x13000000;
    front_dma_cursor_003D11E0[3] = 0;
    front_dma_cursor_003D11E0 += 4;
}
/* localdecomp:end func_003D11E0 */

extern ShadowDmaTag *front_dma_cursor[1];
extern s32 shadow_outline_point_count;
extern s32 D_001D9340;
extern volatile s32 D_001D9344;
extern f32 shadow_gs_offset_x;
extern f32 shadow_gs_offset_y;
extern u8 mirror_mode_enabled;
extern u8 D_1420B0[];
extern u8 shadow_setup_packet[];
extern struct FrontDisplaySettings front_display_settings_short;
extern s32 front_vram_layout[];
extern void shadow_set_light_direction(void *, f32);
extern void shadow_project_outline(f32 *, f32 *);
extern void shadow_volume_draw_sides(s32, s32);
/* localdecomp:start func_003D13B0 */
/* Small-data size metadata for the file's single-pass assembler. */
__asm__(".extern D_001D9340, 4");
extern s16 *shadow_shape_build(s16 *);
extern s32 shadow_volume_transform_clip(s32, s32);
extern void shadow_volume_transform(s32, s32);
extern void shadow_volume_draw_sides_clipped(s32, s32);
extern void shadow_volume_draw_near_cap(s32);

/* Draws the shadows: for each caster group, builds its shapes, projects them between two planes
   and writes the resulting volumes in two passes, then darkens the screen through the mask left
   behind. */
void draw_shadows(ShadowCaster *next) {
    ShadowCaster *caster;
    ShadowDmaTag *tag;
    s32 a, b, shape, clip_result, qwords;
    f32 top_plane[4];
    f32 bottom_plane[4];

    append_fullscreen_setup_strips();
    caster = next;
    front_dma_cursor[0]->unk_00 = 0x30000007;
    front_dma_cursor[0]->unk_04 = D_1420B0;
    front_dma_cursor[0]->unk_08 = 0x13000000;
    front_dma_cursor[0]->unk_0C = 0x50000007;
    (++front_dma_cursor[0])->unk_00 = 0x30000003;
    front_dma_cursor[0]->unk_04 = shadow_setup_packet;
    front_dma_cursor[0]->unk_08 = 0x13000000;
    front_dma_cursor[0]->unk_0C = 0x50000003;
    tag = front_dma_cursor[0] + 1;
    shadow_gs_offset_x = (front_display_settings_short.x >> 1) - 0x800;
    shadow_gs_offset_y = (front_display_settings_short.y >> 1) - 0x800;
    front_dma_cursor[0] = front_dma_cursor[0] + 2;
    if (mirror_mode_enabled) {
        b = 1;
        a = 2;
    } else {
        b = 2;
        a = 1;
    }
    while (caster->unk_00 != 0) {
        next++;
        shadow_set_light_direction(caster->direction, 1000.0f);
        bottom_plane[0] = top_plane[0] = caster->unk_10;
        bottom_plane[1] = top_plane[1] = caster->unk_14;
        bottom_plane[2] = top_plane[2] = caster->unk_18;
        top_plane[3] = -caster->unk_08 - caster->unk_0C;
        bottom_plane[3] = -caster->unk_08 + caster->unk_0C;
        for (shape = 0; shape < caster->unk_00; shape++) {
            next = (ShadowCaster *)shadow_shape_build((s16 *)next);
            shadow_project_outline(top_plane, bottom_plane);
            if (caster->unk_04 != 0) {
                clip_result = shadow_volume_transform_clip(0x70000000, shadow_outline_point_count);
            } else {
                shadow_volume_transform(0x70000000, shadow_outline_point_count);
                clip_result = 0;
            }
            if (clip_result != 0) {
                shadow_volume_draw_sides_clipped(a, D_001D9344);
                shadow_volume_draw_sides_clipped(b, D_001D9340);
                if (clip_result & 0x20) {
                    shadow_volume_draw_near_cap(D_001D9340);
                }
            } else {
                shadow_volume_draw_sides(a, D_001D9344);
                shadow_volume_draw_sides(b, D_001D9340);
            }
        }
        caster = next;
    }
    qwords = front_dma_cursor[0] - tag - 1;
    if (qwords > 0) {
        tag->unk_00 = qwords | 0x10000000;
        tag->unk_04 = 0;
        tag->unk_08 = 0;
        tag->unk_0C = qwords | 0x50000000;
    } else {
        front_dma_cursor[0]--;
    }
    packet_set_gs_register(0x4C, 0x80000 | (front_vram_layout[1] >> 13));
    packet_set_gs_register(0x42, (0x8000L << 22) | 0x64);
    append_fullscreen_clear_strips(0);
    packet_set_gs_register(0x47, 0x5360B);
    packet_set_gs_register(0x42, (0x8000L << 24) | 0x44);
}
/* localdecomp:end func_003D13B0 */

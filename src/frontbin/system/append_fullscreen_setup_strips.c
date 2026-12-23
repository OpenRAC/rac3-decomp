#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/system/append_fullscreen_setup_strips.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
extern void draw_shadows();
/* --- end of declarations from other files --- */

/* declarations of 3CB890.c's earlier functions (tools/port_from_us.py) */
extern void light_pieces_release_tfrags(s32, s32, s32);
extern s32 light_pieces_release_ties(s32, s32, s32);
extern s32 light_pieces_release_shrubs(s32, s32, s32);
extern u8 point_light_piece_lists[];
typedef int u128_3CB958 __attribute__((mode(TI)));
extern u8 shadow_light_dir[8];
extern f32 shadow_light_side;
extern f32 shadow_light_side_y;
extern volatile f32 shadow_light_side_z;
extern u8 shadow_light_extrude[];
extern void vec4_abs(void *, void *);
extern void vec_scale(f32 *, void *, f32);
extern void vec3_cross(void *, void *, void *);
extern void vec_set_length(s32, s32, f32);
void build_shadow_sphere_outline(s16 *);
void build_shadow_capsule_outline(s16 *);

/* localdecomp:start func_003D1030 */
typedef struct { u8 pad0[0x150]; s16 x; s16 y; } ScreenStripSize;
extern ScreenStripSize front_display_settings;
extern u32 *front_dma_cursor_003D1030;
extern void packet_set_gs_register(s32, unsigned long);
/* Appends a GIF packet of 32-pixel-wide vertical strips covering the whole screen, with the GS
   test and alpha set up for the shadow pass. */
void append_fullscreen_setup_strips(void) {
    ScreenStripSize *screen = &front_display_settings;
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
typedef struct { u8 pad0[0x150]; s16 x; s16 y; } S_3CBC70;
extern S_3CBC70 front_display_settings_003D11E0;
extern u32 *front_dma_cursor_003D11E0;
/* Appends full-screen 32-pixel-wide strips in the color rgba, followed by a flush tag. */
void append_fullscreen_clear_strips(s32 rgba) {
    S_3CBC70 *screen = &front_display_settings_003D11E0;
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

typedef struct { s32 x0; void *x4; s32 x8; s32 xC; } ShadowDmaTag;
typedef struct {
    s32 x0;
    s32 x4;
    f32 x8;
    f32 xC;
    f32 x10;
    f32 x14;
    f32 x18;
    u8 pad1C[4];
    u8 x20[0x10];
} ShadowCaster;
typedef struct { u8 pad[0x150]; s16 x150; s16 x152; } V_003CBE40;
extern ShadowDmaTag *front_dma_cursor[1];
extern s32 shadow_outline_point_count;
extern s32 D_001D9340;
extern volatile s32 D_001D9344;
extern f32 shadow_gs_offset_x;
extern f32 shadow_gs_offset_y;
extern u8 mirror_mode_enabled;
extern u8 D_1420B0[];
extern u8 shadow_setup_packet[];
extern V_003CBE40 front_display_settings_short;
extern s32 front_vram_layout[];
extern void shadow_set_light_direction(void *, f32);
extern void shadow_project_outline(f32 *, f32 *);
extern void shadow_volume_draw_sides(s32, s32);
extern void packet_set_gs_register(s32, unsigned long);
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
    front_dma_cursor[0]->x0 = 0x30000007;
    front_dma_cursor[0]->x4 = D_1420B0;
    front_dma_cursor[0]->x8 = 0x13000000;
    front_dma_cursor[0]->xC = 0x50000007;
    (++front_dma_cursor[0])->x0 = 0x30000003;
    front_dma_cursor[0]->x4 = shadow_setup_packet;
    front_dma_cursor[0]->x8 = 0x13000000;
    front_dma_cursor[0]->xC = 0x50000003;
    tag = front_dma_cursor[0] + 1;
    shadow_gs_offset_x = (front_display_settings_short.x150 >> 1) - 0x800;
    shadow_gs_offset_y = (front_display_settings_short.x152 >> 1) - 0x800;
    front_dma_cursor[0] = front_dma_cursor[0] + 2;
    if (mirror_mode_enabled) {
        b = 1;
        a = 2;
    } else {
        b = 2;
        a = 1;
    }
    while (caster->x0 != 0) {
        next++;
        shadow_set_light_direction(caster->x20, 1000.0f);
        bottom_plane[0] = top_plane[0] = caster->x10;
        bottom_plane[1] = top_plane[1] = caster->x14;
        bottom_plane[2] = top_plane[2] = caster->x18;
        top_plane[3] = -caster->x8 - caster->xC;
        bottom_plane[3] = -caster->x8 + caster->xC;
        for (shape = 0; shape < caster->x0; shape++) {
            next = (ShadowCaster *)shadow_shape_build((s16 *)next);
            shadow_project_outline(top_plane, bottom_plane);
            if (caster->x4 != 0) {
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
        tag->x0 = qwords | 0x10000000;
        tag->x4 = 0;
        tag->x8 = 0;
        tag->xC = qwords | 0x50000000;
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

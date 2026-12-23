#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/system/append_fullscreen_setup_strips.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
extern void draw_shadows();
/* --- end of declarations from other files --- */

/* declarations of 3D1050.c's earlier functions (tools/port_from_us.py) */
extern void light_pieces_release_tfrags(s32, s32, s32);
extern s32 light_pieces_release_ties(s32, s32, s32);
extern s32 light_pieces_release_shrubs(s32, s32, s32);
extern u8 point_light_caches[];
typedef int u128_3CB958 __attribute__((mode(TI)));
extern u8 shadow_direction[8];
extern f32 shadow_basis_axis;
extern f32 D_001DA6C4;
extern volatile f32 D_001DA6C8;
extern u8 shadow_scaled_direction[];
extern void vec4_abs(void *, void *);
extern void vec_scale(f32 *, void *, f32);
extern void vec3_cross(void *, void *, void *);
extern void vec_set_length(s32, s32, f32);
void build_shadow_sphere_outline(s16 *);
void build_shadow_capsule_outline(s16 *);

/* localdecomp:start func_003D13E8 */
typedef struct { u8 pad0[0x150]; s16 x; s16 y; } ScreenStripSize;
extern ScreenStripSize screen_state;
extern u32 *packet_write_ptr_003D13E8;
extern void packet_set_gs_register(s32, unsigned long);
/* Appends GS data that draws a row of 32-pixel-wide sprites over the whole screen with ALPHA
   0x64 and TEST 0x35001. Probably prepares the frame buffer before the shadow pass. */
void append_fullscreen_setup_strips(void) {
    ScreenStripSize *screen = &screen_state;
    s32 width = screen->x;
    s32 height = screen->y;
    s32 strip_count = width / 32;
    s32 i;
    unsigned long *gif;
    s32 index;
    packet_set_gs_register(0x42, 0x64);
    packet_write_ptr_003D13E8[0] = (strip_count + 5) | 0x10000000;
    packet_write_ptr_003D13E8[1] = 0;
    packet_write_ptr_003D13E8[2] = 0;
    packet_write_ptr_003D13E8[3] = (strip_count + 5) | 0x50000000;
    packet_write_ptr_003D13E8 += 4;
    gif = (unsigned long *)packet_write_ptr_003D13E8;
    gif[0] = 0x1000000000000001UL;
    gif[1] = 0xE;
    gif[2] = 0x35001;
    gif[3] = 0x47;
    gif[4] = 0x2400000000008001UL;
    gif[5] = 0x10;
    gif[6] = 0x146;
    gif[7] = 0x80808080;
    gif[8] = (strip_count | 0x8000) | 0x2400000000000000UL;
    gif[9] = 0x44;
    i = 0;
    if (i < strip_count) {
        index = 10;
        do {
            gif[index++] = (0x8000 - width * 8 + i * 0x200) | ((unsigned long)(0x8000 - height * 8) << 16);
            gif[index++] = (0x8200 - width * 8 + i * 0x200) | ((unsigned long)(height * 8 + 0x7FF0) << 16);
            i++;
        } while (i < strip_count);
    }
    packet_write_ptr_003D13E8 += strip_count * 4 + 20;
}
/* localdecomp:end func_003D13E8 */

/* localdecomp:start func_003D1598 */
typedef struct { u8 pad0[0x150]; s16 x; s16 y; } S_3CBC70;
extern S_3CBC70 screen_state_003D1598;
extern u32 *packet_write_ptr_003D1598;
/* Appends GS data that draws full-screen 32-pixel-wide sprites in the given color, followed by a
   DMA tag that flushes the VIF. */
void append_fullscreen_clear_strips(s32 rgba) {
    S_3CBC70 *screen = &screen_state_003D1598;
    s32 width = screen->x;
    s32 height = screen->y;
    s32 strip_count = width / 32;
    s32 i;
    unsigned long *gif;
    s32 index;
    packet_write_ptr_003D1598[0] = (strip_count + 5) | 0x10000000;
    packet_write_ptr_003D1598[1] = 0;
    packet_write_ptr_003D1598[2] = 0;
    packet_write_ptr_003D1598[3] = (strip_count + 5) | 0x50000000;
    packet_write_ptr_003D1598 += 4;
    gif = (unsigned long *)packet_write_ptr_003D1598;
    gif[0] = 0x1000000000000001UL;
    gif[1] = 0xE;
    gif[2] = 0x35801;
    gif[3] = 0x47;
    gif[4] = 0x2400000000000001UL;
    gif[5] = 0x10;
    gif[6] = 0x146;
    gif[7] = rgba;
    gif[8] = (strip_count | 0x8000) | 0x2400000000000000UL;
    gif[9] = 0x44;
    i = 0;
    if (i < strip_count) {
        index = 10;
        do {
            gif[index++] = (0x8000 - width * 8 + i * 0x200) | ((unsigned long)(0x8000 - height * 8) << 16);
            gif[index++] = (0x8200 - width * 8 + i * 0x200) | ((unsigned long)(height * 8 + 0x7FF0) << 16);
            i++;
        } while (i < strip_count);
    }
    packet_write_ptr_003D1598 += strip_count * 4 + 20;
    packet_write_ptr_003D1598[0] = 0x10000000;
    packet_write_ptr_003D1598[1] = 0;
    packet_write_ptr_003D1598[2] = 0x13000000;
    packet_write_ptr_003D1598[3] = 0;
    packet_write_ptr_003D1598 += 4;
}
/* localdecomp:end func_003D1598 */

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
extern ShadowDmaTag *packet_write_ptr[1];
extern s32 shadow_outline_point_count;
extern s32 shadow_back_pass_colour;
extern volatile s32 shadow_front_pass_colour;
extern f32 shadow_screen_offset_x;
extern f32 shadow_screen_offset_y;
extern u8 mirror_mode_active;
extern u8 D_1420B0[];
extern u8 D_003801F0[];
extern V_003CBE40 screen_state_short;
extern s32 gs_buffer_addresses[];
extern void shadow_set_light_direction(void *, f32);
extern void shadow_project_outline(f32 *, f32 *);
extern void shadow_volume_draw_sides(s32, s32);
extern void packet_set_gs_register(s32, unsigned long);
/* localdecomp:start func_003D1768 */
/* from frontbin's func_003D13B0 (its twin, already C) */
__asm__(".extern D_001D9340, 4");
extern s16 *shadow_shape_build(s16 *);
extern s32 shadow_volume_transform_clip(s32, s32);
extern void shadow_volume_transform(s32, s32);
extern void shadow_volume_draw_sides_clipped(s32, s32);
extern void shadow_volume_draw_near_cap(s32);

/* Draws the shadows in a list ending with a zero count. Each record gives a light direction, a
   plane and offsets and a number of caster shapes; every shape is built, clipped between the two
   planes and emitted into the stencil-like counting passes, after which the result is composited
   over the screen. */
void draw_shadows(ShadowCaster *cursor) {
    ShadowCaster *record;
    ShadowDmaTag *dma_start;
    s32 front_pass, back_pass, shape_index, clip_result, quad_count;
    f32 near_plane[4];
    f32 far_plane[4];

    append_fullscreen_setup_strips();
    record = cursor;
    packet_write_ptr[0]->x0 = 0x30000007;
    packet_write_ptr[0]->x4 = D_1420B0;
    packet_write_ptr[0]->x8 = 0x13000000;
    packet_write_ptr[0]->xC = 0x50000007;
    (++packet_write_ptr[0])->x0 = 0x30000003;
    packet_write_ptr[0]->x4 = D_003801F0;
    packet_write_ptr[0]->x8 = 0x13000000;
    packet_write_ptr[0]->xC = 0x50000003;
    dma_start = packet_write_ptr[0] + 1;
    shadow_screen_offset_x = (screen_state_short.x150 >> 1) - 0x800;
    shadow_screen_offset_y = (screen_state_short.x152 >> 1) - 0x800;
    packet_write_ptr[0] = packet_write_ptr[0] + 2;
    if (mirror_mode_active) {
        back_pass = 1;
        front_pass = 2;
    } else {
        back_pass = 2;
        front_pass = 1;
    }
    while (record->x0 != 0) {
        cursor++;
        shadow_set_light_direction(record->x20, 1000.0f);
        far_plane[0] = near_plane[0] = record->x10;
        far_plane[1] = near_plane[1] = record->x14;
        far_plane[2] = near_plane[2] = record->x18;
        near_plane[3] = -record->x8 - record->xC;
        far_plane[3] = -record->x8 + record->xC;
        for (shape_index = 0; shape_index < record->x0; shape_index++) {
            cursor = (ShadowCaster *)shadow_shape_build((s16 *)cursor);
            shadow_project_outline(near_plane, far_plane);
            if (record->x4 != 0) {
                clip_result = shadow_volume_transform_clip(0x70000000, shadow_outline_point_count);
            } else {
                shadow_volume_transform(0x70000000, shadow_outline_point_count);
                clip_result = 0;
            }
            if (clip_result != 0) {
                shadow_volume_draw_sides_clipped(front_pass, shadow_front_pass_colour);
                shadow_volume_draw_sides_clipped(back_pass, shadow_back_pass_colour);
                if (clip_result & 0x20) {
                    shadow_volume_draw_near_cap(shadow_back_pass_colour);
                }
            } else {
                shadow_volume_draw_sides(front_pass, shadow_front_pass_colour);
                shadow_volume_draw_sides(back_pass, shadow_back_pass_colour);
            }
        }
        record = cursor;
    }
    quad_count = packet_write_ptr[0] - dma_start - 1;
    if (quad_count > 0) {
        dma_start->x0 = quad_count | 0x10000000;
        dma_start->x4 = 0;
        dma_start->x8 = 0;
        dma_start->xC = quad_count | 0x50000000;
    } else {
        packet_write_ptr[0]--;
    }
    packet_set_gs_register(0x4C, 0x80000 | (gs_buffer_addresses[1] >> 13));
    packet_set_gs_register(0x42, (0x8000L << 22) | 0x64);
    append_fullscreen_clear_strips(0);
    packet_set_gs_register(0x47, 0x5360B);
    packet_set_gs_register(0x42, (0x8000L << 24) | 0x44);
}
/* localdecomp:end func_003D1768 */

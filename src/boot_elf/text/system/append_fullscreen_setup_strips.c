#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/system/append_fullscreen_setup_strips.h"
#include "vu0.h"
#include "structs/globals_render.h"
#include "structs/system_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void draw_shadows();
/* --- end of declarations from other files --- */

/* declarations of 3D1050.c's earlier functions (tools/port_from_us.py) */
void build_shadow_sphere_outline(s16 *);
void build_shadow_capsule_outline(s16 *);

/* localdecomp:start func_003D13E8 */
extern struct ScreenState screen_state;
extern u32 *packet_write_ptr_003D13E8;
extern void packet_set_gs_register(s32, unsigned long);
/* Appends GS data that draws a row of 32-pixel-wide sprites over the whole screen with ALPHA
   0x64 and TEST 0x35001. Probably prepares the frame buffer before the shadow pass. */
void append_fullscreen_setup_strips(void) {
    struct ScreenState *screen = &screen_state;
    s32 width = screen->width;
    s32 height = screen->height;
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
extern struct ScreenState screen_state_003D1598;
extern u32 *packet_write_ptr_003D1598;
/* Appends GS data that draws full-screen 32-pixel-wide sprites in the given color, followed by a
   DMA tag that flushes the VIF. */
void append_fullscreen_clear_strips(s32 rgba) {
    struct ScreenState *screen = &screen_state_003D1598;
    s32 width = screen->width;
    s32 height = screen->height;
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

extern ShadowDmaTag *packet_write_ptr[1];
extern s32 shadow_outline_point_count;
extern s32 shadow_back_pass_colour;
extern volatile s32 shadow_front_pass_colour;
extern f32 shadow_screen_offset_x;
extern f32 shadow_screen_offset_y;
extern u8 mirror_mode_active;
extern u8 D_1420B0[];
extern u8 D_003801F0[];
extern struct ScreenState screen_state_short;
extern s32 gs_buffer_addresses[];
extern void shadow_set_light_direction(void *, f32);
extern void shadow_project_outline(f32 *, f32 *);
extern void shadow_volume_draw_sides(s32, s32);
/* localdecomp:start func_003D1768 */
/* from frontbin's `draw_shadows` (its twin, already C) */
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
    packet_write_ptr[0]->unk_00 = 0x30000007;
    packet_write_ptr[0]->unk_04 = D_1420B0;
    packet_write_ptr[0]->unk_08 = 0x13000000;
    packet_write_ptr[0]->unk_0C = 0x50000007;
    (++packet_write_ptr[0])->unk_00 = 0x30000003;
    packet_write_ptr[0]->unk_04 = D_003801F0;
    packet_write_ptr[0]->unk_08 = 0x13000000;
    packet_write_ptr[0]->unk_0C = 0x50000003;
    dma_start = packet_write_ptr[0] + 1;
    shadow_screen_offset_x = (screen_state_short.width >> 1) - 0x800;
    shadow_screen_offset_y = (screen_state_short.height >> 1) - 0x800;
    packet_write_ptr[0] = packet_write_ptr[0] + 2;
    if (mirror_mode_active) {
        back_pass = 1;
        front_pass = 2;
    } else {
        back_pass = 2;
        front_pass = 1;
    }
    while (record->unk_00 != 0) {
        cursor++;
        shadow_set_light_direction(record->direction, 1000.0f);
        far_plane[0] = near_plane[0] = record->unk_10;
        far_plane[1] = near_plane[1] = record->unk_14;
        far_plane[2] = near_plane[2] = record->unk_18;
        near_plane[3] = -record->unk_08 - record->unk_0C;
        far_plane[3] = -record->unk_08 + record->unk_0C;
        for (shape_index = 0; shape_index < record->unk_00; shape_index++) {
            cursor = (ShadowCaster *)shadow_shape_build((s16 *)cursor);
            shadow_project_outline(near_plane, far_plane);
            if (record->unk_04 != 0) {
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
        dma_start->unk_00 = quad_count | 0x10000000;
        dma_start->unk_04 = 0;
        dma_start->unk_08 = 0;
        dma_start->unk_0C = quad_count | 0x50000000;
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

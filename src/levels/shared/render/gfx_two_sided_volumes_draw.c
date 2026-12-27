#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/render/gfx_two_sided_volumes_draw.h"

/* localdecomp:start func_L39_005EC4C0 */
typedef struct {
    /* 0x00 */ u32 w[4];
} VolumeDmaQword;
__asm__(".extern D_L39_0024CAD0_005EC4C0, 4");
__asm__(".extern D_L39_0024C8E0, 4");
__asm__(".extern D_001D8678_sda, 4");
extern u32 *draw_chain_next_mp;
extern u8 frame_copy_registers_mp[];
extern u8 gfx_volume_setup_packet[];
typedef struct {
    /* 0x000 */ u8 pad[0x150];
    /* 0x150 */ s16 w;
    /* 0x152 */ s16 h;
} VolumeVideoSize;
extern VolumeVideoSize video_state_mp;
extern f32 gfx_volume_screen_offset_y;
extern f32 gfx_volume_screen_offset_x;
extern u8 mp_mirror_input_l39;
extern VolumeDmaQword *draw_chain_next_mp_005EC4C0;
extern s32 D_L39_0024C8E0;
extern s32 D_001D8678_sda;
extern s32 D_L39_00243D80[] __attribute__((section(".sdata")));
extern s32 vram_layout_mp[];
extern void append_fullscreen_setup_strips(void);
extern void shadow_set_light_direction(void *, f32);
extern void *shadow_shape_build(void *);
extern void shadow_project_outline(f32 *, f32 *);
extern s32 shadow_volume_transform_clip(s32, s32);
extern void shadow_volume_transform(s32, s32);
extern void shadow_volume_draw_sides_clipped(s32, s32);
extern void shadow_volume_draw_sides(s32, s32);
extern void shadow_volume_draw_near_cap(s32);
extern void append_fullscreen_clear_strips(s32);
extern void packet_set_gs_register(s32, unsigned long);
typedef struct {
    /* 0x00 */ s32 count;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ f32 unk_1C;
    /* 0x20 */ u8 direction[0x10];
} VolumeDrawGroup;

/* Draws a list of groups of shapes as a screen effect (probably stencil-style volumes): for each
   group it sets up the matrix, transforms two points per shape, clips and appends strips in one
   of two colors depending on the facing, then fixes up the DMA packet header and restores the GS
   state. */
void gfx_two_sided_volumes_draw(VolumeDrawGroup *data) {
    VolumeDrawGroup *group;
    s32 i;
    s32 visible;
    s32 front_pass, back_pass;
    VolumeDmaQword *header;
    f32 v[8];
    s32 packet_qwords;
    append_fullscreen_setup_strips();
    group = data;
    draw_chain_next_mp[0] = 0x30000007;
    draw_chain_next_mp[1] = (u32)frame_copy_registers_mp;
    draw_chain_next_mp[2] = 0x13000000;
    draw_chain_next_mp[3] = 0x50000007;
    draw_chain_next_mp += 4;
    draw_chain_next_mp[0] = 0x30000003;
    draw_chain_next_mp[1] = (u32)gfx_volume_setup_packet;
    draw_chain_next_mp[2] = 0x13000000;
    draw_chain_next_mp[3] = 0x50000003;
    gfx_volume_screen_offset_x = (f32)((video_state_mp.w >> 1) - 0x800);
    gfx_volume_screen_offset_y = (f32)((video_state_mp.h >> 1) - 0x800);
    header = (VolumeDmaQword *)(draw_chain_next_mp + 4);
    draw_chain_next_mp_005EC4C0 = (VolumeDmaQword *)(draw_chain_next_mp + 8);
    if (mp_mirror_input_l39) { back_pass = 1; front_pass = 2; } else { back_pass = 2; front_pass = 1; }
    while (group->count != 0) {
        data++;
        shadow_set_light_direction(group->direction, 1000.0f);
        v[4] = v[0] = group->unk_10;
        v[5] = v[1] = group->unk_14;
        v[6] = v[2] = group->unk_18;
        v[3] = -group->unk_08 - group->unk_0C;
        v[7] = -group->unk_08 + group->unk_0C;
        for (i = 0; i < group->count; i++) {
            data = shadow_shape_build(data);
            shadow_project_outline(v, v + 4);
            if (group->unk_04) visible = shadow_volume_transform_clip(0x70000000, D_L39_0024C8E0);
            else { shadow_volume_transform(0x70000000, D_L39_0024C8E0); visible = 0; }
            if (visible) {
                shadow_volume_draw_sides_clipped(front_pass, D_L39_00243D80[3]);
                shadow_volume_draw_sides_clipped(back_pass, D_001D8678_sda);
                if (visible & 0x20) shadow_volume_draw_near_cap(D_001D8678_sda);
            } else {
                shadow_volume_draw_sides(front_pass, D_L39_00243D80[3]);
                shadow_volume_draw_sides(back_pass, D_001D8678_sda);
            }
        }
        group = data;
    }
    packet_qwords = draw_chain_next_mp_005EC4C0 - header - 1;
    if (packet_qwords > 0) {
        header->w[0] = packet_qwords | 0x10000000;
        header->w[1] = 0;
        header->w[2] = 0;
        header->w[3] = packet_qwords | 0x50000000;
    } else {
        draw_chain_next_mp = (u32 *)(draw_chain_next_mp_005EC4C0 - 1);
    }
    packet_set_gs_register(0x4C, 0x80000 | (vram_layout_mp[1] >> 13));
    packet_set_gs_register(0x42, 0x2000000064UL);
    append_fullscreen_clear_strips(0);
    packet_set_gs_register(0x47, 0x5360B);
    packet_set_gs_register(0x42, 0x8000000044UL);
}
/* localdecomp:end func_L39_005EC4C0 */

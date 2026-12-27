#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/network/depth_blur_build_downsample_packet_and_fx_quad_setup.h"
#include "structs/boot_elf_records.h"
#include "structs/vector.h"
#include "structs/globals_render.h"
#include "structs/effects_types.h"
#include "structs/render_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void tie_display_list_build(void);
extern void patch_tie_gifs(void);
extern void tie_draw_state_reset(void);
extern void tie_draw_state_reset();
extern void fx_quad_build();
extern void fx_ring_fan(void *, s32, s32, s32, s32, f32);
/* --- end of declarations from other files --- */

extern void fx_billboard(DrawJitteredSpriteLineView *, s32, s32, s32, f32, f32, f32);

/* declarations of 3D6C70.c's earlier functions (tools/port_from_us.py) */
extern s32 bloom_result_buffer, bloom_frame_buffer, bloom_bright_buffer, bloom_blur_buffer;
extern s32 D_001D5624, D_001D560C, bloom_temp_buffer, screen_effect_ready_flags;
extern s32 screen_effect_width, screen_effect_height, bloom_result_buffer_003D81A0, bloom_frame_buffer_003D81A0, bloom_bright_buffer_003D81A0, bloom_blur_buffer_003D81A0, bloom_temp_buffer, bloom_downsample_packet_size;
extern s32 bloom_tint_red, bloom_tint_green, bloom_tint_blue, bloom_tint_alpha;
extern s32 bloom_result_buffer_003D88B8, bloom_temp_buffer, bloom_blur_buffer_003D88B8, bloom_strength, bloom_composite_packet_size;
typedef struct {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
} DepthBlurBuildDownsamplePacketAndFxQuadSetupGsBufferAddresses;

LINKER_REMNANT("asm/boot_elf/remnants", func_003D9730);

/* localdecomp:start func_003D9768 */
extern long fx_tex0(s32);
extern u8 fx_blend_modes[];

/* Fills the register values of an effect quad: the texture register of effect texture tex, a
   fixed TEX1 value, a zero clamp value and the ALPHA value of blend mode blend with fixed alpha
   fix. */
void fx_quad_setup(struct FxQuadRecord3 *quad, s32 texture, s32 blend, long fix) {
    struct FxQuadSetupBlendEntry *blend_entry;

    (quad->tex0) = fx_tex0(texture);
    (quad->unk_80) = (long) (0xFF9000000000 | 0x260);
    (quad->unk_70) = 0;
    blend_entry = (struct FxQuadSetupBlendEntry *)((blend * 0x14) + fx_blend_modes);
    (quad->unk_88) = (long) ((blend_entry->unk_00) | ((long) (blend_entry->unk_04) * 4) | ((long) (blend_entry->unk_08) * 0x10) | ((long) (blend_entry->unk_0C) << 6) | (fix << 0x20));
}
/* localdecomp:end func_003D9768 */

/* localdecomp:start func_003D9808 */
extern void fx_quad_setup(struct FxQuadRecord3 *, s32, s32, long);
/* Fills a textured effect quad: registers for the texture and blend mode, then for each of the 4
   corners its position, texture coordinate and color. */
void fx_quad_build(struct FxQuadRecord3 *quad, s32 texture, s32 colour, f32 *uvs, vu0_q *positions, s32 blend) {
    s32 i;
    f32 *quad_uvs;
    s32 *quad_colours;
    fx_quad_setup(quad, texture, blend, 0x80);
    quad_colours = (s32 *)&quad->unk_00[64];
    quad_uvs = (f32 *)&quad->unk_00[84];
    for (i = 0; i < 4; i++) {
        quad_uvs[i * 2 - 1] = uvs[i * 2];
        quad_uvs[i * 2] = uvs[i * 2 + 1];
        quad_colours[i] = colour;
        ((vu0_q *)quad)[i] = positions[i];
    }
}
/* localdecomp:end func_003D9808 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003D98A0);

/* localdecomp:start func_003D98C0 */
#include "vu0.h"
extern vu0_v4 camera_eye_position[];
extern vu0_v4 camera_quad_corners[];
extern FxViewBasis camera_view_hero_infos[];
extern s32 current_view_index;
extern void vec_set_length(void *, void *, f32);
extern void vec3_cross(void *, void *, void *);
extern void mat3_from_euler_vu0(void *, void *);
extern void matrix_multiply(void *, void *, void *);
extern void vec_scale(void *, void *, f32);
extern void vec4_transform(void *, void *, void *);
extern void fx_quad_draw(void *, s32, s32);

/* Draws a camera-facing textured quad of the given size at a position, rolled by roll radians
   and pulled toward the camera by depth_offset. */
void fx_billboard(DrawJitteredSpriteLineView *position, s32 texture, s32 colour, s32 blend, f32 size, f32 depth_offset, f32 roll) {
    FxBillboardQuad quad;
    vu0_v4 basis[4];
    vu0_v4 offset;
    vu0_v4 roll_matrix[3];
    s32 i;
    FxViewBasis *camera;

    fx_quad_setup(&quad, texture, blend, 0x80);
    *(vu0_q *)&basis[3] = *(vu0_q *)position;
    quad.c[0] = quad.c[1] = quad.c[2] = quad.c[3] = colour;
    quad.uv[0] = 0.0f;
    quad.uv[1] = 0.0f;
    quad.uv[2] = 0.0f;
    quad.uv[3] = 1.0f;
    quad.uv[4] = 1.0f;
    quad.uv[5] = 0.0f;
    quad.uv[6] = 1.0f;
    quad.uv[7] = 1.0f;
    vec_sub_ab(&basis[0], &camera_eye_position[0], &basis[3]);
    vec_set_length(&basis[0], &basis[0], 1.0f);
    camera = &camera_view_hero_infos[current_view_index];
    vec3_cross(&basis[1], &basis[0], camera->unk_80);
    vec_set_length(&basis[1], &basis[1], 1.0f);
    vec3_cross(&basis[2], &basis[1], &basis[0]);
    if (roll != 0.0f) {
        *(vu0_q *)&offset = 0;
        offset.x = roll;
        mat3_from_euler_vu0(roll_matrix, &offset);
        matrix_multiply(basis, basis, roll_matrix);
    }
    vec_scale(&offset, &basis[0], depth_offset);
    vec_add_ab(&basis[3], &basis[3], &offset);
    for (i = 0; i < 4; i++) {
        vec_scale(&quad.v[i], &camera_quad_corners[i], size);
        vec4_transform(&quad.v[i], &quad.v[i], basis);
    }
    fx_quad_draw(&quad, 0, 0);
}
/* localdecomp:end func_003D98C0 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003D9AB8);

extern f32 fx_dome_ring_cos;
extern f32 fx_dome_ring_sin;
extern s32 frame_blur_request_flags;
extern Vec3f fx_dome_strip_positions[];
extern s32 fx_dome_strip_colours[];
extern RingStripUv fx_dome_strip_uvs[];
extern void packet_set_gs_register(s32, unsigned long);
extern void fx_strip_vu1_setup(void);
extern void vec4_transform();
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern s32 colour_lerp(s32, s32, f32);
extern void fx_strip(s32, void *, void *, void *, s32);
/* localdecomp:start func_003D9AF8 */
__asm__(".extern D_001D9390, 4");
__asm__(".extern D_001D93C0, 4");
/* Draws a textured dome built from rings of 22-vertex strips around the matrix's axis, 18
   degrees apart, fading toward zero alpha over count rings. A negative count disables the fade,
   at most 10 rings are drawn, a non-zero mode blends additively and scroll moves the texture. */
void fx_ring_fan(void *matrix, s32 texture, s32 colour, s32 ring_count, s32 mode, f32 scroll) {
    f32 local_point[4];
    f32 world_point[4];
    s32 i, rings_left, ring_colour, end_colour, mask;
    f32 ring_angle, angle, fade, fade_step, ring_radius;
    s32 k;
    packet_set_gs_register(8, 0);
    ring_angle = 0.31415927f;
    packet_set_gs_register(0x14, 0xFF9000000260UL);
    packet_set_gs_register(6, fx_tex0(texture));
    if (mode != 0) {
        if (mode == 2) {
            packet_set_gs_register(0x47, 0x513F1);
            frame_blur_request_flags |= 1;
        } else {
            packet_set_gs_register(0x47, 0x53001);
        }
        packet_set_gs_register(0x42, 0x8000000048UL);
        mask = 0xFF000000;
        end_colour = colour & mask;
    } else {
        packet_set_gs_register(0x47, 0x513F1);
        packet_set_gs_register(0x42, 0x8000000044UL);
        end_colour = colour & 0xFFFFFF;
    }
    fx_strip_vu1_setup();
    scroll = scroll - (f32)(s32)scroll + 7.0f;
    local_point[0] = 0;
    local_point[1] = 0;
    local_point[2] = 1.0f;
    local_point[3] = 1.0f;
    vec4_transform(world_point, local_point, matrix);
    for (i = 0; i < 22; i++) {
        fx_dome_strip_uvs[i].a = (f32)((i / 2) & 1);
        if ((i ^ 1) & 1) {
            fx_dome_strip_positions[i].x = world_point[0];
            fx_dome_strip_positions[i].y = world_point[1];
            fx_dome_strip_positions[i].z = world_point[2];
            fx_dome_strip_colours[i] = colour;
            fx_dome_strip_uvs[i].b = scroll;
        }
    }
    if (ring_count < 0) {
        fade_step = 0;
        ring_count = -ring_count;
    } else {
        fade_step = 1.0f / (f32)ring_count;
    }
    fade = 0;
    if (ring_count > 10) ring_count = 10;
    rings_left = ring_count;
    angle = fade;
    while (rings_left != 0) {
        angle += ring_angle;
        fade += fade_step;
        scroll -= 1.0f;
        ring_radius = fast_sin(angle);
        local_point[2] = fast_cos(angle);
        ring_colour = colour_lerp(colour, end_colour, fade);
        for (i = 1, k = 0; i < 22; i += 2, k++) {
            local_point[0] = ring_radius * (&fx_dome_ring_cos)[k];
            local_point[1] = ring_radius * (&fx_dome_ring_sin)[k];
            vec4_transform(world_point, local_point, matrix);
            fx_dome_strip_positions[i].x = world_point[0];
            fx_dome_strip_positions[i].y = world_point[1];
            fx_dome_strip_positions[i].z = world_point[2];
            fx_dome_strip_colours[i] = ring_colour;
            fx_dome_strip_uvs[i].b = scroll;
        }
        fx_strip(0x16, fx_dome_strip_positions, fx_dome_strip_colours, fx_dome_strip_uvs, 1);
        rings_left--;
        if (rings_left == 0) break;
        angle += ring_angle;
        fade += fade_step;
        scroll -= 1.0f;
        ring_radius = fast_sin(angle);
        local_point[2] = fast_cos(angle);
        ring_colour = colour_lerp(colour, end_colour, fade);
        for (i = 0, k = 0; i < 22; i += 2, k++) {
            local_point[0] = ring_radius * (&fx_dome_ring_cos)[k];
            local_point[1] = ring_radius * (&fx_dome_ring_sin)[k];
            vec4_transform(world_point, local_point, matrix);
            fx_dome_strip_positions[i].x = world_point[0];
            fx_dome_strip_positions[i].y = world_point[1];
            fx_dome_strip_positions[i].z = world_point[2];
            fx_dome_strip_colours[i] = ring_colour;
            fx_dome_strip_uvs[i].b = scroll;
        }
        fx_strip(0x16, fx_dome_strip_positions, fx_dome_strip_colours, fx_dome_strip_uvs, 1);
        rings_left--;
    }
}
/* localdecomp:end func_003D9AF8 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003D9F98);

/* localdecomp:start func_003D9FB8 */
/*
 * Retail (PAL, 0x003D9C00): addiu $sp, $sp, -0x10 lui $4, 0x1d lw $4, 0x4bb0($4) sd $31, 0($sp)
 * jal `upload_frame_moby_textures` jal `packet_add_texflush_tex0` ld $31, 0($sp)
 * jr $31 The global read is the "no split" form: the high part of the address is materialised in
 * the destination register itself ($4), so the load reads %lo(D)($4) instead of %lo(D)($2). With a
 * plain, size-less declaration gcc materialises the address in the split-address register ($2),
 * giving "lui $2 / lw $4, lo($2)". A sized declaration makes gcc emit a $gp relative reference,
 * and the assembler expands that back into the lui/lw pair with the destination register as the
 * base, which is exactly what retail has.
 */

extern s32 vram_alloc_ptr_003D9FB8;
__asm__(".extern D_001D4BB0_003D9FB8, 16");
extern void upload_frame_moby_textures(s32);
extern void packet_add_texflush_tex0(void);
/*
 * Uploads the textures used by the mobys this frame, starting at the address in `vram_alloc_ptr`,
 * then calls `packet_add_texflush_tex0`. PAL frontbin.
 */
void moby_textures_upload_frame(void) {
    upload_frame_moby_textures(vram_alloc_ptr_003D9FB8);
    packet_add_texflush_tex0();
}
/* localdecomp:end func_003D9FB8 */

/* localdecomp:start func_003D9FE8 */
extern s32 tie_class_ids[];
extern TieClassTextures *tie_classes_by_id[];
extern TieTextureVram tie_texture_addresses[];
/* Patches the texture base pointers in the tie GIF packets of every tie class in the list at
   `tie_class_ids` (ended by a negative id) with the addresses in `tie_texture_addresses`. A zero address leaves
   the word unchanged. */
void patch_tie_gifs(void) {
    s32 *class_id;
    s32 i;
    TieClassTextures *tie_class;
    struct PatchTieGifsPacket2 *packet;
    for (class_id = tie_class_ids; *class_id >= 0; class_id++) {
        tie_class = tie_classes_by_id[*class_id];
        packet = (struct PatchTieGifsPacket2 *)tie_class->ent;
        for (i = 0; i < tie_class->cnt; i++) {
            TieTextureVram *tex_addresses = &tie_texture_addresses[packet->tie_texture_vram_index];
            if (tex_addresses->a != 0) { *(u32 *)packet = (*(u32 *)packet & 0xFFFFC000) | tex_addresses->a; }
            if (tex_addresses->b != 0) { packet->unk_20 = (packet->unk_20 & 0xFFFFC000) | tex_addresses->b; }
            packet = (struct PatchTieGifsPacket2 *)((u8 *)packet + 0x50);
        }
    }
}
/* localdecomp:end func_003D9FE8 */

void copy_qwords(s32, s32 *, s32);
void vif0_send_chain(s32 *);
void func_003DB148();
void func_003DC518();
void func_003DD258();
void flush_cache_syscall_short(s32);
/* localdecomp:start func_003DA0A8 */
void copy_qwords(s32, s32 *, s32);
void vif0_send_chain(s32 *);
extern void packet_set_gs_register_003DA0A8(s32, unsigned long);
void func_003DB148();
void func_003DC518();
void func_003DD258();
void flush_cache_syscall(s32);
extern s32 vram_alloc_ptr_003DA0A8_003DA0A8;
extern u8 moby_draw_end_packet[];
extern u8 D_100AE0_003DA0A8[];
extern u8 D_1159B0_003DA0A8[];
extern s32 vram_alloc_base;
__asm__(".extern D_001D4BB4_003D9CF0_k, 16");
extern s32 packet_write_ptr_003D9CF0_h;
__asm__(".extern D_001DA050_003D9CF0_h, 16");
extern s32 packet_write_ptr_003D9CF0_i;
__asm__(".extern D_001DA050_003D9CF0_i, 16");
extern s32 packet_write_ptr_003D9CF0_j;
__asm__(".extern D_001DA050_003D9CF0_j, 16");
void moby_textures_upload_frame();
void func_003DA1E0();

/* Runs the moby drawing pass for the frame: sets the TEST register, uploads moby textures, loads
   two VU1 programs around the draw stages and appends the 0x20-byte packet at `moby_draw_end_packet` to the
   DMA list. */
void tie_display_list_build(void) {
    packet_set_gs_register_003DA0A8(0x47, 0x5340B);
    vram_alloc_ptr_003DA0A8_003DA0A8 = vram_alloc_base;
    flush_cache_syscall(0);
    func_003DA1E0();
    moby_textures_upload_frame();
    flush_cache_syscall(0);
    func_003DD258();
    vif0_send_chain(D_1159B0_003DA0A8);
    func_003DB148();
    func_003DC518();
    vif0_send_chain(D_100AE0_003DA0A8);
    copy_qwords(packet_write_ptr_003D9CF0_h, moby_draw_end_packet, 0x20);
    packet_write_ptr_003D9CF0_j = packet_write_ptr_003D9CF0_i + 0x20;
}
/* localdecomp:end func_003DA0A8 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003DA158);

/* localdecomp:start func_003DA160 */
extern u8 *moby_draw_entries_start;
extern u8 *moby_draw_entries_end;
extern s32 D_001DA710_003DA160;
extern s32 D_001DA728_003DA160;
extern s32 D_001DA72C_003DA160;
extern s32 D_001DA730_003DA160;
extern u8 *D_001DA734_003DA160;
/* Retail reaches these through lui/%lo, not $gp: the size hints tell the assembler they are not small data. */
__asm__(".extern D_001DA704_003DA160, 16");
__asm__(".extern D_001DA708_003DA160, 16");
__asm__(".extern D_001DA710_003DA160, 16");
__asm__(".extern D_001DA728_003DA160, 16");
__asm__(".extern D_001DA72C_003DA160, 16");
__asm__(".extern D_001DA734_003DA160, 16");
extern s32 D_00227594[];
extern u8 moby_draw_work_buffer[];


/* Resets the per-frame moby drawing state: points it at the work buffer `moby_draw_work_buffer`, zeroes three
   counters and marks every 0x20-byte entry between `moby_draw_entries_start` and `moby_draw_entries_end` as empty. */
void tie_draw_state_reset(void) {
    s32 source_address;
    u8 *buffer;
    TieDrawRecord *entry;

    source_address = D_00227594[0];
    buffer = moby_draw_work_buffer;
    entry = (TieDrawRecord *)moby_draw_entries_start;
    D_001DA710_003DA160 = source_address;
    D_001DA734_003DA160 = buffer;
    D_001DA728_003DA160 = 0;
    D_001DA72C_003DA160 = 0;
    D_001DA730_003DA160 = 0;
    if (entry != (TieDrawRecord *)moby_draw_entries_end) {
        u16 empty = 0xFFFF;
        for (; entry != (TieDrawRecord *)moby_draw_entries_end; entry++) {
            entry->unk_1F = 0xFF;
            entry->unk_16 = 0;
            entry->empty = empty;
        }
    }
}
/* localdecomp:end func_003DA160 */

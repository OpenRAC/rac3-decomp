#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/effects/fx_quad_setup.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
typedef struct { u8 pad0[0x24]; f32 f24; f32 f28; u8 pad2C[4]; s32 f30; u8 pad34[4]; s32 f38; s32 f3C; u8 pad40[8]; s32 f48; s32 f4C; } E_3A3028_003A8450;
extern void fx_billboard(E_3A3028_003A8450 *, s32, s32, s32, f32, f32, f32);
/* --- end of declarations from other files --- */

/* declarations carried from the file this was cut from */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void tie_display_list_build(void);
extern void patch_tie_gifs(void);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
extern void tie_draw_state_reset();
extern void fx_quad_build();
extern void fx_ring_fan(void *, s32, s32, s32, s32, f32);


LINKER_REMNANT("asm/remnants", func_003D9378);

/* localdecomp:start func_003D93B0 */
extern long fx_tex0(s32);
extern u8 fx_blend_table[];

/* Fills the render state of an effect quad: the TEX0 of effect texture arg1, a fixed clamp word,
   and the GS alpha-blend word built from entry arg2 of the blend table `fx_blend_table` with arg3 as
   the fixed alpha. */
void fx_quad_setup(void *quad, s32 texture, s32 blend, long fixed_alpha) {
    void *mode;

    (*(long *)((u8 *)(quad) + 0x78)) = fx_tex0(texture);
    (*(long *)((u8 *)(quad) + 0x80)) = (long) (0xFF9000000000 | 0x260);
    (*(long *)((u8 *)(quad) + 0x70)) = 0;
    mode = (blend * 0x14) + fx_blend_table;
    (*(long *)((u8 *)(quad) + 0x88)) = (long) ((*(s32 *)((u8 *)(mode) + 0)) | ((long) (*(s32 *)((u8 *)(mode) + 4)) * 4) | ((long) (*(s32 *)((u8 *)(mode) + 8)) * 0x10) | ((long) (*(s32 *)((u8 *)(mode) + 0xC)) << 6) | (fixed_alpha << 0x20));
}
/* localdecomp:end func_003D93B0 */

/* localdecomp:start func_003D9450 */
typedef int u128_3D3EE0 __attribute__((mode(TI)));
extern void fx_quad_setup(void *, s32, s32, long);
/* Builds an effect quad in p: sets up its texture and blend mode, then copies in the four corner
   positions and texture coordinates and gives all four corners one color. */
void fx_quad_build(u8 *quad, s32 texture, s32 color, f32 *uvs, u128_3D3EE0 *corners, s32 blend) {
    s32 i;
    f32 *quad_uvs;
    s32 *quad_colors;
    fx_quad_setup(quad, texture, blend, 0x80);
    quad_colors = (s32 *)(quad + 0x40);
    quad_uvs = (f32 *)(quad + 0x54);
    for (i = 0; i < 4; i++) {
        quad_uvs[i * 2 - 1] = uvs[i * 2];
        quad_uvs[i * 2] = uvs[i * 2 + 1];
        quad_colors[i] = color;
        ((u128_3D3EE0 *)quad)[i] = corners[i];
    }
}
/* localdecomp:end func_003D9450 */

LINKER_REMNANT("asm/remnants", func_003D94E8);

/* localdecomp:start func_003D9508 */
#include "vu0.h"
typedef int Q_3D3FA0 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_3D3FA0;
typedef struct { V_3D3FA0 v[4]; s32 c[4]; f32 uv[8]; long t70, t78, t80, t88; } FxBillboardQuad;
extern V_3D3FA0 front_published_camera[];
extern V_3D3FA0 fx_billboard_corners[];
typedef struct { u8 pad[0x80]; f32 f80[4]; u8 pad2[0x3D0]; } FxViewBasis;
extern FxViewBasis front_view_basis_003D3FA0[];
extern u8 front_view_basis[];
extern s32 front_view_index;
extern void vec_set_length(void *, void *, f32);
extern void vec3_cross(void *, void *, void *);
extern void mat3_from_euler_vu0(void *, void *);
extern void matrix_multiply(void *, void *, void *);
extern void vec_scale(void *, void *, f32);
extern void vec4_transform(void *, void *, void *);
extern void fx_quad_draw(void *, s32, s32);

/* Draws a camera-facing quad at a position: width/height come from the template corners scaled
   by the size argument, the quad is pulled towards the camera by the second float, and it is
   rolled by the third when that is not zero. */
void fx_billboard(E_3A3028_003A8450 *position, s32 texture, s32 color, s32 blend, f32 size, f32 camera_pull, f32 roll) {
    FxBillboardQuad quad;
    V_3D3FA0 basis[4];
    V_3D3FA0 offset;
    V_3D3FA0 roll_matrix[3];
    s32 i;
    FxViewBasis *view;

    fx_quad_setup(&quad, texture, blend, 0x80);
    *(Q_3D3FA0 *)&basis[3] = *(Q_3D3FA0 *)position;
    quad.c[0] = quad.c[1] = quad.c[2] = quad.c[3] = color;
    quad.uv[0] = 0.0f;
    quad.uv[1] = 0.0f;
    quad.uv[2] = 0.0f;
    quad.uv[3] = 1.0f;
    quad.uv[4] = 1.0f;
    quad.uv[5] = 0.0f;
    quad.uv[6] = 1.0f;
    quad.uv[7] = 1.0f;
    vec_sub_ab(&basis[0], &front_published_camera[0], &basis[3]);
    vec_set_length(&basis[0], &basis[0], 1.0f);
    view = &front_view_basis_003D3FA0[front_view_index];
    vec3_cross(&basis[1], &basis[0], view->f80);
    vec_set_length(&basis[1], &basis[1], 1.0f);
    vec3_cross(&basis[2], &basis[1], &basis[0]);
    if (roll != 0.0f) {
        *(Q_3D3FA0 *)&offset = 0;
        offset.x = roll;
        mat3_from_euler_vu0(roll_matrix, &offset);
        matrix_multiply(basis, basis, roll_matrix);
    }
    /* basis[0] is the unit vector from the position to the camera. */
    vec_scale(&offset, &basis[0], camera_pull);
    vec_add_ab(&basis[3], &basis[3], &offset);
    for (i = 0; i < 4; i++) {
        vec_scale(&quad.v[i], &fx_billboard_corners[i], size);
        vec4_transform(&quad.v[i], &quad.v[i], basis);
    }
    fx_quad_draw(&quad, 0, 0);
}
/* localdecomp:end func_003D9508 */

LINKER_REMNANT("asm/remnants", func_003D9700);

/* localdecomp:start func_003D9740 */
typedef struct { f32 x, y, z; } RingStripPosition;
typedef struct { f32 a, b; } RingStripUv;
__asm__(".extern D_001D9390, 4");
__asm__(".extern D_001D93C0, 4");
extern f32 fx_ring_point_x;
extern f32 fx_ring_point_y;
extern s32 glow_draw_requested;
extern RingStripPosition fx_ring_positions[];
extern s32 fx_ring_colors[];
extern RingStripUv fx_ring_uvs[];
extern void packet_set_gs_register(s32, unsigned long);
extern long fx_tex0(s32);
extern void fx_strip_vu1_setup(void);
extern void vec4_transform();
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern s32 colour_lerp(s32, s32, f32);
extern void fx_strip(s32, void *, void *, void *, s32);
/* Draws a dome of textured bands, up to 10 rings of 22-vertex strips, around the matrix m: each
   ring is 18 degrees further up and the color fades towards transparent over cnt rings. A
   negative cnt turns the fade off; mode 0 blends normally, other modes add, and mode 2 also sets
   bit 0 of `glow_draw_requested`. t scrolls the texture. */
void fx_ring_fan(void *matrix, s32 texture, s32 rgba, s32 ring_count, s32 mode, f32 scroll) {
    f32 local[4];
    f32 world[4];
    s32 i, rings_left, ring_color, faded_color, mask;
    f32 angle_step, angle, fade, fade_step, radius;
    s32 k;
    packet_set_gs_register(8, 0);
    angle_step = 0.31415927f;
    packet_set_gs_register(0x14, 0xFF9000000260UL);
    packet_set_gs_register(6, fx_tex0(texture));
    if (mode != 0) {
        if (mode == 2) {
            packet_set_gs_register(0x47, 0x513F1);
            glow_draw_requested |= 1;
        } else {
            packet_set_gs_register(0x47, 0x53001);
        }
        packet_set_gs_register(0x42, 0x8000000048UL);
        mask = 0xFF000000;
        faded_color = rgba & mask;
    } else {
        packet_set_gs_register(0x47, 0x513F1);
        packet_set_gs_register(0x42, 0x8000000044UL);
        faded_color = rgba & 0xFFFFFF;
    }
    fx_strip_vu1_setup();
    scroll = scroll - (f32)(s32)scroll + 7.0f;
    local[0] = 0;
    local[1] = 0;
    local[2] = 1.0f;
    local[3] = 1.0f;
    vec4_transform(world, local, matrix);
    for (i = 0; i < 22; i++) {
        fx_ring_uvs[i].a = (f32)((i / 2) & 1);
        if ((i ^ 1) & 1) {
            fx_ring_positions[i].x = world[0];
            fx_ring_positions[i].y = world[1];
            fx_ring_positions[i].z = world[2];
            fx_ring_colors[i] = rgba;
            fx_ring_uvs[i].b = scroll;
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
        angle += angle_step;
        fade += fade_step;
        scroll -= 1.0f;
        radius = fast_sin(angle);
        local[2] = fast_cos(angle);
        ring_color = colour_lerp(rgba, faded_color, fade);
        for (i = 1, k = 0; i < 22; i += 2, k++) {
            local[0] = radius * (&fx_ring_point_x)[k];
            local[1] = radius * (&fx_ring_point_y)[k];
            vec4_transform(world, local, matrix);
            fx_ring_positions[i].x = world[0];
            fx_ring_positions[i].y = world[1];
            fx_ring_positions[i].z = world[2];
            fx_ring_colors[i] = ring_color;
            fx_ring_uvs[i].b = scroll;
        }
        fx_strip(0x16, fx_ring_positions, fx_ring_colors, fx_ring_uvs, 1);
        rings_left--;
        if (rings_left == 0) break;
        angle += angle_step;
        fade += fade_step;
        scroll -= 1.0f;
        radius = fast_sin(angle);
        local[2] = fast_cos(angle);
        ring_color = colour_lerp(rgba, faded_color, fade);
        for (i = 0, k = 0; i < 22; i += 2, k++) {
            local[0] = radius * (&fx_ring_point_x)[k];
            local[1] = radius * (&fx_ring_point_y)[k];
            vec4_transform(world, local, matrix);
            fx_ring_positions[i].x = world[0];
            fx_ring_positions[i].y = world[1];
            fx_ring_positions[i].z = world[2];
            fx_ring_colors[i] = ring_color;
            fx_ring_uvs[i].b = scroll;
        }
        fx_strip(0x16, fx_ring_positions, fx_ring_colors, fx_ring_uvs, 1);
        rings_left--;
    }
}
/* localdecomp:end func_003D9740 */

LINKER_REMNANT("asm/remnants", func_003D9BE0);

/* `moby_textures_upload_frame`: PAL frontbin.
 *
 * Retail (PAL, 0x003D9C00):
 *   addiu $sp, $sp, -0x10
 *   lui   $4, 0x1d
 *   lw    $4, 0x4bb0($4)
 *   sd    $31, 0($sp)
 *   jal   `upload_frame_moby_textures`
 *   jal   `packet_add_texflush_tex0`
 *   ld    $31, 0($sp)
 *   jr    $31
 *
 * The global read is the "no split" form: the high part of the address is
 * materialised in the destination register itself ($4), so the load reads
 * %lo(D)($4) instead of %lo(D)($2).  With a plain, size-less declaration
 * gcc materialises the address in the split-address register ($2), giving
 * "lui $2 / lw $4, lo($2)".  A sized declaration makes gcc emit a $gp
 * relative reference, and the assembler expands that back into the
 * lui/lw pair with the destination register as the base, which is exactly
 * what retail has.
 */

/* localdecomp:start func_003D9C00 */
extern s32 front_vram_next_free_003D9C00;
__asm__(".extern D_001D4BB0_003D9C00, 16");
extern void upload_frame_moby_textures(s32);
extern void packet_add_texflush_tex0(void);
/* Uploads the used moby textures into the display list at `front_vram_next_free`, then calls `packet_add_texflush_tex0`. */
void moby_textures_upload_frame(void) {
    upload_frame_moby_textures(front_vram_next_free_003D9C00);
    packet_add_texflush_tex0();
}
/* localdecomp:end func_003D9C00 */

/* localdecomp:start func_003D9C30 */
typedef struct { s16 a; s16 b; } TieTextureVram;
typedef struct { u8 p0[0x33]; u8 f33; } TieTextureEntry;
typedef struct { u8 p0[0xF]; u8 cnt; u8 q[0xC]; TieTextureEntry *ent; } TieClassTextures;
extern s32 tie_patch_class_list[];
extern TieClassTextures *tie_class_texture_table[];
extern TieTextureVram tie_texture_vram_table[];
/* For every tie class listed in `tie_patch_class_list`, rewrites the low 14 bits of two GS register words in
   each of its texture entries with the VRAM addresses that `tie_texture_vram_table` holds for the entry's
   texture index (zero means leave as is). */
void patch_tie_gifs(void) {
    s32 *class_id;
    s32 i;
    TieClassTextures *tie_class;
    u8 *entry;
    for (class_id = tie_patch_class_list; *class_id >= 0; class_id++) {
        tie_class = tie_class_texture_table[*class_id];
        entry = (u8 *)tie_class->ent;
        for (i = 0; i < tie_class->cnt; i++) {
            TieTextureVram *t = &tie_texture_vram_table[entry[0x33]];
            if (t->a != 0) { *(u32 *)entry = (*(u32 *)entry & 0xFFFFC000) | t->a; }
            if (t->b != 0) { *(u32 *)(entry + 0x20) = (*(u32 *)(entry + 0x20) & 0xFFFFC000) | t->b; }
            entry += 0x50;
        }
    }
}
/* localdecomp:end func_003D9C30 */

extern s32 front_vram_free_start;
void copy_qwords(s32, s32 *, s32);
void vif0_send_chain(s32 *);
extern void packet_set_gs_register(s32, unsigned long);
void func_003DAD90();
void func_003DC160();
void func_003DCEA0();
void flush_cache_syscall(s32);
extern s32 front_vram_next_free_003D9CF0;
extern u8 tie_list_end_packet[];
extern s32 front_dma_cursor_003D9CF0;
extern u8 D_100AE0[];
extern u8 D_1159B0[];
/* localdecomp:start func_003D9CF0 */
/* Candidate for `tie_display_list_build` (PAL retail, file flags -mvu0-use-vf0-vf2 -O2 -G8
   -fopt-stack -mno-check-zero-division).  Starts from the US near miss in draft.c. */

extern s32 front_vram_free_start_003D9CF0_k;
__asm__(".extern D_001D4BB4_003D9CF0_k, 16");
extern s32 front_dma_cursor_003D9CF0_h;
__asm__(".extern D_001DA050_003D9CF0_h, 16");
extern s32 front_dma_cursor_003D9CF0_i;
__asm__(".extern D_001DA050_003D9CF0_i, 16");
extern s32 front_dma_cursor_003D9CF0_j;
__asm__(".extern D_001DA050_003D9CF0_j, 16");
void moby_textures_upload_frame();
void func_003D9E28();

/* Probably builds the tie part of the frame's display list: sets the GS test register, restarts
   `front_vram_next_free` from `front_vram_free_start`, runs the tie passes, and copies the 0x20 bytes at `tie_list_end_packet` to
   the display-list cursor `front_dma_cursor`. */
void tie_display_list_build(void) {
    packet_set_gs_register(0x47, 0x5340B);
    front_vram_next_free_003D9CF0 = front_vram_free_start_003D9CF0_k;
    flush_cache_syscall(0);
    func_003D9E28();
    moby_textures_upload_frame();
    flush_cache_syscall(0);
    func_003DCEA0();
    vif0_send_chain(D_1159B0);
    func_003DAD90();
    func_003DC160();
    vif0_send_chain(D_100AE0);
    copy_qwords(front_dma_cursor_003D9CF0_h, tie_list_end_packet, 0x20);
    front_dma_cursor_003D9CF0_j = front_dma_cursor_003D9CF0_i + 0x20;
}
/* localdecomp:end func_003D9CF0 */

LINKER_REMNANT("asm/remnants", func_003D9DA0);

typedef struct {
    u8 pad[0x7614];
    s32 value;
} SourceBlock_003D4858;
extern u8 *tie_draw_records_begin;
extern u8 *tie_draw_records_end;
extern s32 D_001DA710;
extern s32 D_001DA728;
extern s32 D_001DA72C;
extern s32 D_001DA730;
extern u8 *D_001DA734;
/* localdecomp:start func_003D9DA8 */
/* Retail reaches these through lui/%lo, not $gp: the size hints tell the assembler they are not small data. */
__asm__(".extern D_001DA704, 16");
__asm__(".extern D_001DA708, 16");
__asm__(".extern D_001DA710, 16");
__asm__(".extern D_001DA728, 16");
__asm__(".extern D_001DA72C, 16");
__asm__(".extern D_001DA734, 16");
extern s32 D_00227594[];
extern u8 tie_draw_buffer[];

typedef struct { u8 p0[0x14]; u16 h14; s16 h16; u8 p18[7]; u8 b1F; } TieDrawRecord;

/* Resets the per-frame tie drawing state: takes the source pointer from D_00227594 and the
   buffer `tie_draw_buffer`, zeroes three counters, and clears each 0x20-byte record from `tie_draw_records_begin` to
   `tie_draw_records_end`. */
void tie_draw_state_reset(void) {
    s32 source;
    u8 *buffer;
    TieDrawRecord *entry;

    source = D_00227594[0];
    buffer = tie_draw_buffer;
    entry = (TieDrawRecord *)tie_draw_records_begin;
    D_001DA710 = source;
    D_001DA734 = buffer;
    D_001DA728 = 0;
    D_001DA72C = 0;
    D_001DA730 = 0;
    if (entry != (TieDrawRecord *)tie_draw_records_end) {
        u16 empty = 0xFFFF;
        for (; entry != (TieDrawRecord *)tie_draw_records_end; entry++) {
            entry->b1F = 0xFF;
            entry->h16 = 0;
            entry->h14 = empty;
        }
    }
}
/* localdecomp:end func_003D9DA8 */

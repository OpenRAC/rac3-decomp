#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/render/gfx_put_draw_env.h"
#include "structs/boot_elf_records.h"
#include "vu0.h"
#include "structs/globals_ui.h"
#include "structs/ui_types.h"
#include "structs/render_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void gfx_put_draw_env(void);
extern void queue_clear_packet(s32);
extern void gfx_queue_second_draw_env(void);
extern void gfx_queue_display_copy(s32);
extern void render_target_begin(s32, s32, s32, s32);
extern void gfx_draw_center_mask_rect(s32, s32);
extern void gfx_queue_fs_aa_resolve(void);
/* --- end of declarations from other files --- */

/* declarations of 38E1F8.c's earlier functions (tools/port_from_us.py) */
extern int sceGsSetDefDrawEnv(s32, s32, s32, s32, s32, s32);

/* localdecomp:start func_00392698 */
extern u32 *packet_write_ptr;
extern s32 gfx_draw_buffers_00392698; 
extern s32 sceGsPutDrawEnv(s32);

/*
 * Applies the first draw environment: appends a reference to it to the DMA chain when a chain is
 * being built, and otherwise sends it at once.
 */
void gfx_put_draw_env(void) {
    if (packet_write_ptr != 0) {
        packet_write_ptr[0] = 0x30000009;
        packet_write_ptr[1] = (gfx_draw_buffers_00392698 + 0x30) & 0xFFFFFFF;
        packet_write_ptr[2] = 0;
        packet_write_ptr[3] = 0x50000009;
        packet_write_ptr += 4;
    } else {
        sceGsPutDrawEnv(gfx_draw_buffers_00392698 + 0x30);
    }
}
/* localdecomp:end func_00392698 */

/* localdecomp:start func_00392730 */
extern u8 gfx_clear_packet_ref[], gfx_clear_packet_copy_ref[];
/* When a DMA chain is being built, appends one of the two full-screen fill packets: `gfx_clear_packet_ref`
   if a is 0, `gfx_clear_packet_copy_ref` otherwise. */
void queue_clear_packet(s32 alternate) {
    if (packet_write_ptr != 0) {
        packet_write_ptr[0] = 0x30000015;
        if (alternate == 0) packet_write_ptr[1] = (u32)gfx_clear_packet_ref;
        else packet_write_ptr[1] = (u32)gfx_clear_packet_copy_ref;
        packet_write_ptr[2] = 0;
        packet_write_ptr[3] = 0x50000015;
        packet_write_ptr += 4;
    }
}
/* localdecomp:end func_00392730 */

/* localdecomp:start func_003927B0 */
extern s32 gfx_draw_buffers_003927B0;
/* Appends a reference to the second draw environment to the DMA chain. */
void gfx_queue_second_draw_env(void) {
    packet_write_ptr[0] = 0x30000009;
    packet_write_ptr[1] = (gfx_draw_buffers_003927B0 + 0xC0) & 0xFFFFFFF;
    packet_write_ptr[2] = 0;
    packet_write_ptr[3] = 0x50000009;
    packet_write_ptr += 4;
}
/* localdecomp:end func_003927B0 */

/* localdecomp:start func_00392820 */
/* `render_target_begin`: MATCH (try_func.py and try_in_context.py). Flags: S mode + @ps2as, a single-function override
 * (the file's range is N): text_parts line 0x0038DC08 "... @ps2as" plus a restore line at 0x0038DEB0 if needed
 * (0x0038DEB0 already has its own override). Aliases: `screen_state` = 0x1CFEC0, `packet_write_ptr_00392820` = 0x1DA0D0.
 * Fix over the 4-diff draft: the second packet's stores in plain order (t[0]..t[7]) and the tail's struct pointer as
 * its own variable with an empty register fence (__asm__("" : "+r"(s2)), the documented barrier form) after the
 * t[7] store. The fence insn takes an issue slot in sched1, so the 0x8000 constant is born one insn later and
 * local-alloc gives 0xE and 0x8000 the same $a2, as retail. Without the fence: 7.
 */
typedef struct { unsigned long fbp : 9; unsigned long hi : 55; } BF_38DC08;
extern GfxDrawEnvView screen_state[];
extern s32 packet_write_ptr_00392820;
extern long gfx_render_target_tex0;
extern void zero_qwords();


/* Redirects drawing into a texture at texture_address, of size (1 << log2_width) by (1 <<
   log2_height): records its TEX0 value in `gfx_render_target_tex0`, then queues a draw environment for it and
   a clear sprite. With own_zbuffer 0 the usual depth buffer is kept; otherwise a depth buffer is
   placed just below the texture. */
void render_target_begin(s32 log2_width, s32 log2_height, s32 texture_address, s32 own_zbuffer) {
    GfxDrawEnvView *env = screen_state;
    s32 log2_buffer_width;
    long tex0;
    struct PacketWritePtrRecord *packet;
    long *q;
    long v;
    long w;

    log2_buffer_width = log2_width - 6;
    if (log2_buffer_width <= 0) log2_buffer_width = 1;
    env->fbp = texture_address >> 13;
    env->unk_160 = 1 << log2_width;
    env->unk_162 = 1 << log2_height;
    tex0 = (texture_address >> 8) | ((long)(1 << log2_buffer_width) << 14) | ((long)log2_width << 26) | ((long)log2_height << 30) | (0x8000UL << 19);
    gfx_render_target_tex0 = tex0;
    zero_qwords(packet_write_ptr_00392820, 0xF0);
    *(u32 *)&((PacketWritePtrData *)packet_write_ptr_00392820)->unk_00 = 0x1000000E;
    *(u32 *)&((PacketWritePtrData *)packet_write_ptr_00392820)->unk_04 = 0;
    *(u32 *)&((PacketWritePtrData *)packet_write_ptr_00392820)->unk_08 = 0;
    *(u32 *)&((PacketWritePtrData *)packet_write_ptr_00392820)->unk_0C = 0x5000000E;
    w = 0x4410;
    v = 0x106;
    {
        long *t = (long *)(packet_write_ptr_00392820 + 0x10);
        packet_write_ptr_00392820 = (s32)t;
        t[0] = 0x1000000000000008UL;
        t[1] = 0xE;
    }
    packet = (struct PacketWritePtrRecord *)packet_write_ptr_00392820;
    q = &packet->unk_10;
    packet_write_ptr_00392820 = (s32)q;
    sceGsSetDefDrawEnv((s32)q, env->psm, env->unk_160, env->unk_162, 3, 0);
    ((BF_38DC08 *)&packet->unk_10)->fbp = env->fbp;
    if (own_zbuffer == 0) {
        q[2] = env->unk_16E | ((long)(env->unk_16C & 0xF) << 24);
    } else {
        s32 n = log2_width + log2_height;
        if (n > 16) n = 16;
        q[2] = ((texture_address - (4 << n)) >> 13) | ((long)(env->unk_16C & 0xF) << 24);
    }
    {
        long *t = (long *)(packet_write_ptr_00392820 + 0x80);
        GfxDrawEnvView *s2 = screen_state;
        packet_write_ptr_00392820 = (s32)t;
        t[0] = 0x1000000000000001UL;
        t[1] = 0xE;
        t[2] = 0x30003;
        t[3] = 0x47;
        t[4] = 0x4400000000008001UL;
        t[5] = w;
        t[6] = v;
        t[7] = 0;
        __asm__("" : "+r"(s2));
        t[8] = (0x8000 - s2->unk_160 * 8) | ((long)(0x8000 - s2->unk_162 * 8) << 16);
        t[9] = (s2->unk_160 * 8 + 0x8000) | ((long)(s2->unk_162 * 8 + 0x7FF0) << 16);
    }
    packet_write_ptr_00392820 += 0x50;
}
/* localdecomp:end func_00392820 */

/* localdecomp:start func_00392AC8 */
extern u8 gfx_frame_texture_copy_packet[];
/* Appends the prebuilt packet at `gfx_frame_texture_copy_packet`, which copies the frame as a texture, to the DMA
   chain. */
void gfx_queue_fs_aa_resolve(void) {
    packet_write_ptr[0] = 0x30000026;
    packet_write_ptr[1] = (u32)gfx_frame_texture_copy_packet;
    packet_write_ptr[2] = 0;
    packet_write_ptr[3] = 0x50000026;
    packet_write_ptr += 4;
}
/* localdecomp:end func_00392AC8 */

/* localdecomp:start func_00392B28 */
extern u8 gfx_display_copy_preamble[];
extern u8 gfx_display_copy_alt_preamble[];
extern u8 gfx_display_copy_packet[];
extern u8 gfx_display_copy_trailer[];
/* Queues three prebuilt packets: one of two short setup packets (`gfx_display_copy_preamble` if a0 is nonzero,
   else `gfx_display_copy_alt_preamble`), then `gfx_display_copy_packet`, then `gfx_display_copy_trailer`. */
void gfx_queue_display_copy(s32 use_first) {
    packet_write_ptr[0] = 0x30000002;
    if (use_first != 0) {
        packet_write_ptr[1] = (u32)gfx_display_copy_preamble;
    } else {
        packet_write_ptr[1] = (u32)gfx_display_copy_alt_preamble;
    }
    packet_write_ptr[2] = 0;
    packet_write_ptr[3] = 0x50000002;
    packet_write_ptr += 4;
    packet_write_ptr[0] = 0x30000029;
    packet_write_ptr[1] = (u32)gfx_display_copy_packet;
    packet_write_ptr[2] = 0;
    packet_write_ptr[3] = 0x50000029;
    packet_write_ptr += 4;
    packet_write_ptr[0] = 0x30000003;
    packet_write_ptr[1] = (u32)gfx_display_copy_trailer;
    packet_write_ptr[2] = 0;
    packet_write_ptr[3] = 0x50000003;
    packet_write_ptr += 4;
}
/* localdecomp:end func_00392B28 */

/* localdecomp:start func_00392C48 */
extern u32 *packet_write_ptr_00392C48;
extern void packet_set_gs_register(s32, unsigned long);
/* Draws a centered width by height rectangle as 32-pixel strips, with a blend mode that keeps
   the existing color, so it probably only marks depth or alpha. */
void gfx_draw_center_mask_rect(s32 width, s32 height) {
    s32 strip_count = width / 32;
    unsigned long *p, *q, *r;
    s32 i, a, b, lo, hi;
    packet_set_gs_register(0x42, (0x8000UL << 24) | 0x4A);
    packet_write_ptr_00392C48[0] = (strip_count + 5) | 0x10000000;
    packet_write_ptr_00392C48[1] = 0;
    packet_write_ptr_00392C48[2] = 0;
    packet_write_ptr_00392C48[3] = (strip_count + 5) | 0x50000000;
    p = (unsigned long *)packet_write_ptr_00392C48;
    r = p + 2;
    packet_write_ptr_00392C48 = (u32 *)r;
    p[2] = (0x8000UL << 45) | 1;
    r[1] = 0xE;
    r[2] = 0x32003;
    r[3] = 0x47;
    r[4] = (0x9000UL << 46) | 1;
    r[5] = 0x10;
    r[6] = 0x146;
    r[7] = (0x8000UL << 16) | 0x8080;
    r[8] = strip_count | 0x8000 | (0x9000UL << 46);
    r[9] = 0x44;
    i = 0;
    if (strip_count > i) {
        unsigned long t0, t1;
        a = height * 8;
        t0 = (unsigned long)(0x8000 - a) << 16;
        t1 = (unsigned long)(a + 0x7FF0) << 16;
        b = -(width * 8);
        lo = b + 0x8000;
        hi = b + 0x8200;
        q = p + 12;
        do {
            *q++ = lo | t0;
            *q++ = hi | t1;
            hi += 0x200;
            lo += 0x200;
            i++;
        } while (i < strip_count);
    }
    packet_write_ptr_00392C48 += strip_count * 4 + 0x14;
}
/* localdecomp:end func_00392C48 */

#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/core/mpeg/sce_mpeg_create.h"
#include "structs/mpeg_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 133BB8.c's earlier functions (tools/port_from_us.py) */
void mpeg_byte_align_boot(void *s);
void mpeg_skip_start_code_boot(void *s);
int mpeg_peek_bits_boot(void *s, int n);
int mpeg_get_bits_00133C58(void *s, int n);
void mpeg_skip_header_bits_boot(void *s, int n);
int mpeg_read_mb_address_increment(void *s);
void mpeg_error_format(void *s, char *fmt, int x);
extern s32 _Error();
extern u32 reserve_aligned_buffer_space();
int mpeg_get_bits_001345A8(void *s, int n);

/* localdecomp:start func_001350A8 */
typedef struct {
    u8 pad0[0x68];
} Fb_1350A8;

typedef struct {
    Fb_1350A8 *a;
    Fb_1350A8 *b;
    s32 pad;
    Fb_1350A8 *c;
} MpegFrameSet;

typedef struct {
    u8 pad0[0xC];
    s32 unk_0C;
    u8 pad10[0x18 - 0x10];
    s32 unk_18;
    u8 pad1C[0x24 - 0x1C];
    s32 (*unk_24)();
    u8 pad28[0x30 - 0x28];
    s32 (*unk_30)();
    u8 pad34[0x3C - 0x34];
    s32 unk_3C;
    u8 pad40[0x48 - 0x40];
    s32 unk_48;
    u8 pad4C[0x54 - 0x4C];
    s32 unk_54;
    u8 pad58[0x60 - 0x58];
    s32 unk_60;
    s32 unk_64;
    u8 pad68[0x8C - 0x68];
    s32 unk_8C;
    long unk_90;
    s32 unk_98;
    s32 unk_9C;
    long unk_A0;
    s32 unk_A8;
    s32 unk_AC;
    s32 unk_B0;
    u8 padB4[0xC0 - 0xB4];
    s32 unk_C0;
    s32 unk_C4;
    s32 unk_C8[14];
    long unk_100;
    s32 unk_108;
    s32 unk_10C;
    s32 unk_110;
    s32 unk_114;
    s32 unk_118[4];
    u8 pad128[0x1C8 - 0x128];
    MpegFrameSet g[3];
    Fb_1350A8 fb[9];
    u8 pad5A0[0x85C - 0x5A0];
    s32 unk_85C;
    s32 unk_860;
    s32 unk_864;
    void *unk_868;
} MpegWorkArea;

typedef struct {
    s32 unk_00;
    s32 unk_04;
    s32 unk_08;
    u8 padC[0x10 - 0xC];
    long unk_10;
    long unk_18;
    long unk_20;
    long unk_28;
    long unk_30;
    long unk_38;
    MpegWorkArea *dec;
} MpegCreateHandle;

extern char mpeg_work_area_too_small_message[];
extern char mpeg_bstag_alignment_message[];
extern char mpeg_idct_alignment_message[];
extern s32 mem_set(s32, s32, s32);
extern void mpeg_error_format_001350A8(void *, char *, ...);
extern void arena_init();
extern void mpeg_assign_work_buffers();
extern s32 mpeg_reset();
extern s32 sce_mpeg_clear_ref_buff();
extern s32 arena_save_mark();
extern s32 mpeg_stop_ipu_dma();
extern s32 mpeg_restart_ipu_dma();

/* Creates an MPEG decoder in the work area: clears it, sets up the allocator, default callbacks,
   picture records and state. Returns 1, or 0 if the area is too small or misaligned. */
s32 sce_mpeg_create(MpegCreateHandle *mpeg, u8 *work, s32 size)
{
    MpegWorkArea *dec;
    s32 align_offset;
    s32 remaining;
    u32 misalignment;

    mem_set((s32)work, 0, size);
    dec = (MpegWorkArea *)((((u32)work + 3) >> 2) << 2);
    align_offset = (u8 *)dec - work;
    remaining = size - align_offset;
    if (remaining < 0x19A0) {
        _Error(dec, mpeg_work_area_too_small_message);
        return 0;
    }
    mpeg->dec = dec;
    arena_init(dec->unk_118, (u8 *)dec + 0x19A0, remaining - 0x19A0);
    mpeg->unk_00 = 0;
    mpeg->unk_04 = 0;
    mpeg->unk_08 = 0;
    mpeg->unk_10 = -1;
    mpeg->unk_18 = -1;
    mpeg->unk_20 = 0;
    mpeg->unk_28 = -1;
    mpeg->unk_30 = -1;
    mpeg->unk_38 = 0;
    dec->unk_C8[0] = 0;
    dec->unk_C8[1] = 0;
    dec->unk_C8[2] = 0;
    dec->unk_C8[3] = 0;
    dec->unk_C8[4] = 0;
    dec->unk_C8[5] = 0;
    dec->unk_C8[6] = 0;
    dec->unk_C8[7] = 0;
    dec->unk_C8[8] = 0;
    dec->unk_C8[9] = 0;
    dec->unk_C8[10] = 0;
    dec->unk_C8[11] = 0;
    dec->unk_C8[12] = 0;
    dec->unk_C8[13] = 0;
    dec->unk_108 = 0;
    dec->unk_0C = 0;
    dec->unk_18 = 0;
    dec->unk_3C = 0;
    dec->unk_48 = 0;
    dec->unk_54 = 0;
    dec->unk_100 = -1;
    dec->unk_24 = mpeg_stop_ipu_dma;
    dec->unk_30 = mpeg_restart_ipu_dma;
    dec->unk_60 = reserve_aligned_buffer_space(dec, dec->unk_118, 0x800, 8);
    dec->unk_64 = 0;
    dec->unk_10C = 0;
    dec->unk_110 = 0;
    dec->unk_114 = 0;
    dec->unk_8C = 0;
    dec->unk_90 = 0;
    dec->unk_98 = -1;
    dec->unk_A0 = 0;
    dec->unk_9C = 0;
    dec->unk_C0 = 0;
    dec->unk_A8 = -1;
    dec->unk_AC = -1;
    dec->unk_B0 = -1;
    dec->unk_868 = mpeg;
    dec->unk_C4 = 1;
    mpeg_assign_work_buffers(dec);
    mpeg_reset(mpeg);
    sce_mpeg_clear_ref_buff(mpeg);
    dec->g[0].a = &dec->fb[0];
    dec->g[0].b = &dec->fb[1];
    dec->g[0].c = &dec->fb[2];
    dec->g[1].a = &dec->fb[3];
    dec->g[1].b = &dec->fb[4];
    dec->g[1].c = &dec->fb[5];
    dec->g[2].a = &dec->fb[6];
    dec->g[2].b = &dec->fb[7];
    dec->g[2].c = &dec->fb[8];
    arena_save_mark(dec->unk_118);
    dec->unk_860 = -1;
    dec->unk_85C = 0;
    dec->unk_864 = 0;
    /* _bstag and _idct alignment checks; both areas sit at 64-byte multiples in d */
    misalignment = ((u32)dec + 0x40) & 0x3F;
    if (misalignment) {
        mpeg_error_format_001350A8(dec, mpeg_bstag_alignment_message, misalignment);
        return 0;
    }
    misalignment = ((u32)dec + 0x80) & 0x3F;
    if (misalignment) {
        mpeg_error_format_001350A8(dec, mpeg_idct_alignment_message, misalignment);
        return 0;
    }
    return 1;
}
/* localdecomp:end func_001350A8 */

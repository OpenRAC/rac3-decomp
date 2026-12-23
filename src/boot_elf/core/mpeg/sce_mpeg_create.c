#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/core/mpeg/sce_mpeg_create.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 133BB8.c's earlier functions (tools/port_from_us.py) */
extern s32 DIntr(void);
extern void EIntr(void);
typedef struct {
    u8 pad0[0x12C];
    int f12C;
    u8 pad130[0x13C - 0x130];
    int f13C;
    u8 pad140[0x1C0 - 0x140];
    int f1C0;
    int f1C4;
    u8 pad1C8[0x878 - 0x1C8];
    int f878;
} MpegSlice;
void mpeg_byte_align_boot(void *s);
void mpeg_skip_start_code_boot(void *s);
int mpeg_peek_bits_boot(void *s, int n);
int mpeg_get_bits_00133C58(void *s, int n);
void mpeg_skip_header_bits_boot_00133C58(void *s, int n);
int mpeg_read_mb_address_increment(void *s);
void mpeg_error_format(void *s, char *fmt, int x);
extern s32 _Error();
extern char mpeg_slice_start_code_message[];
extern char mpeg_slice_error_message[];
typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    u8 pad14[0x68 - 0x14];
} MpegFrameBuffer;
typedef struct {
    u8 pad0[0x10C];
    u32 f10C;
    u32 f110;
    u32 f114;
    s32 f118[3];
    s32 f124;
    u8 pad128[0x134 - 0x128];
    s32 f134;
    s32 f138;
    s32 f13C;
    s32 f140;
    u8 pad144[0x14C - 0x144];
    s32 f14C;
    s32 f150;
    s32 f154;
    u8 pad158[0x184 - 0x158];
    s32 f184;
    s32 f188;
    s32 f18C;
    u8 pad190[0x198 - 0x190];
    s32 f198;
    u8 pad19C[0x1F8 - 0x19C];
    MpegFrameBuffer fb[9];
    u8 pad5A0[0x858 - 0x5A0];
    s32 f858;
    u8 pad85C[0x87C - 0x85C];
    s32 f87C;
} MpegSequence;
typedef struct {
    s32 w;
    s32 h;
    u8 pad8[0x40 - 8];
    MpegSequence *q;
} MpegHandle;
extern void arena_rewind();
extern u32 reserve_aligned_buffer_space();
typedef struct {
    u8 pad0[0x160];
    s32 f160;
    s32 f164;
    s32 f168;
    s32 f16C;
    s32 f170;
    u8 pad174[0x1BC - 0x174];
    s32 f1BC;
    u8 pad1C0[0x85C - 0x1C0];
    s32 f85C;
    s32 f860;
    s32 f864;
} MpegPictureHeader;
extern u32 mpeg_get_bits();
extern void mpeg_skip_header_bits_boot();
extern void mpeg_extension_and_user_data();
typedef struct {
    u8 pad0[0x134];
    u32 f134;
    u32 f138;
    u8 pad13C[0x144 - 0x13C];
    int f144;
    int f148;
    int f14C;
    int f150;
    u8 pad154[0x858 - 0x154];
    int f858;
} MpegSequenceExtension;
extern char mpeg_chroma_format_message[];
extern char mpeg_unsupported_profile_message[];
int mpeg_get_bits_001345A8(void *s, int n);
extern s32 _Error();
typedef struct {
    u8 pad0[0x828];
    s32 x828;           
    u32 x82C;           
    u8 pad830[0x850 - 0x830];
    u32 x850;           
    u32 x854;           
} MpegQuantizers;
extern u32 mpeg_get_bits();
extern void mpeg_ipu_wait_if_busy(MpegQuantizers *);
extern s32 _Error();
extern char mpeg_chroma_intra_matrix_message[];
extern char mpeg_chroma_non_intra_matrix_message[];
typedef struct { u8 pad[0x878]; s32 x878; } MpegExtensionState;
typedef struct { void (*f[11])(MpegExtensionState *); } MpegExtensionHandlers;
extern void mpeg_byte_align_boot_001349F8(MpegExtensionState *);
extern void mpeg_skip_start_code_boot_001349F8(MpegExtensionState *);
extern void mpeg_skip_header_bits_boot_001349F8(MpegExtensionState *, s32);
extern s32 mpeg_peek_bits_boot_001349F8(MpegExtensionState *, s32);
extern u32 mpeg_get_bits_001349F8(MpegExtensionState *, s32);
extern u8 mpeg_extension_handlers_boot[];
typedef struct {
    u8 pad0[0x160];
    s32 f160;
    u8 pad164[0x838 - 0x164];
    long f838;
    long f840;
    u8 pad848[0x868 - 0x848];
    s32 f868;
    u8 pad86C[0x878 - 0x86C];
    s32 f878;
} MpegHeaderState;
typedef struct {
    s32 type;
    s32 pad4;
    long f8;
    long f10;
} MpegCallbackEvent;
extern void mpeg_byte_align_boot_00134C08();
extern void mpeg_skip_header_bits_boot();
extern s32 mpeg_peek_bits_boot_00134C08();
extern u32 mpeg_get_bits();
extern void mpeg_sequence_header();
extern void _groupOfPicturesHeader();
extern void mpeg_picture_header();
extern s32 mpeg_dispatch_callback_boot(s32, s32 *);
extern u32 mpeg_get_bits();
typedef struct {
    u8 pad[0x154];
    s32 f154;
    s32 f158;
    s32 f15C;
} MpegDisplayExtension;
typedef struct {
    u8 pad0[0x14C];
    s32 f14C;
    u8 pad150[0x184 - 0x150];
    s32 f184;
    s32 f188;
    u8 pad18C[0x194 - 0x18C];
    s32 f194;
    u8 pad198[0x19C - 0x198];
    s32 hoff[3];
    s32 voff[3];
} MpegDisplayOffsets;
extern u32 mpeg_get_bits();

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
    s32 fC;
    u8 pad10[0x18 - 0x10];
    s32 f18;
    u8 pad1C[0x24 - 0x1C];
    s32 (*f24)();
    u8 pad28[0x30 - 0x28];
    s32 (*f30)();
    u8 pad34[0x3C - 0x34];
    s32 f3C;
    u8 pad40[0x48 - 0x40];
    s32 f48;
    u8 pad4C[0x54 - 0x4C];
    s32 f54;
    u8 pad58[0x60 - 0x58];
    s32 f60;
    s32 f64;
    u8 pad68[0x8C - 0x68];
    s32 f8C;
    long f90;
    s32 f98;
    s32 f9C;
    long fA0;
    s32 fA8;
    s32 fAC;
    s32 fB0;
    u8 padB4[0xC0 - 0xB4];
    s32 fC0;
    s32 fC4;
    s32 fC8[14];
    long f100;
    s32 f108;
    s32 f10C;
    s32 f110;
    s32 f114;
    s32 f118[4];
    u8 pad128[0x1C8 - 0x128];
    MpegFrameSet g[3];
    Fb_1350A8 fb[9];
    u8 pad5A0[0x85C - 0x5A0];
    s32 f85C;
    s32 f860;
    s32 f864;
    void *f868;
} MpegWorkArea;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    u8 padC[0x10 - 0xC];
    long f10;
    long f18;
    long f20;
    long f28;
    long f30;
    long f38;
    MpegWorkArea *f40;
} MpegCreateHandle;

extern char mpeg_work_area_too_small_message[];
extern char mpeg_bstag_alignment_message[];
extern char mpeg_idct_alignment_message[];
extern s32 func_0011A264(s32, s32, s32);
extern s32 _Error();
extern void mpeg_error_format_001350A8(void *, char *, ...);
extern void arena_init();
extern u32 reserve_aligned_buffer_space();
extern void mpeg_assign_work_buffers();
extern s32 mpeg_reset();
extern s32 sce_mpeg_clear_ref_buff();
extern s32 arena_save_mark();
extern s32 mpeg_stop_ipu_dma();
extern s32 mpeg_restart_ipu_dma();

/* Creates an MPEG decoder in the work area: clears it, sets up the allocator, default callbacks,
   picture records and state. Returns 1, or 0 if the area is too small or misaligned. */
s32 func_001350A8(MpegCreateHandle *mpeg, u8 *work, s32 size)
{
    MpegWorkArea *dec;
    s32 align_offset;
    s32 remaining;
    u32 misalignment;

    func_0011A264((s32)work, 0, size);
    dec = (MpegWorkArea *)((((u32)work + 3) >> 2) << 2);
    align_offset = (u8 *)dec - work;
    remaining = size - align_offset;
    if (remaining < 0x19A0) {
        _Error(dec, mpeg_work_area_too_small_message);
        return 0;
    }
    mpeg->f40 = dec;
    arena_init(dec->f118, (u8 *)dec + 0x19A0, remaining - 0x19A0);
    mpeg->f0 = 0;
    mpeg->f4 = 0;
    mpeg->f8 = 0;
    mpeg->f10 = -1;
    mpeg->f18 = -1;
    mpeg->f20 = 0;
    mpeg->f28 = -1;
    mpeg->f30 = -1;
    mpeg->f38 = 0;
    dec->fC8[0] = 0;
    dec->fC8[1] = 0;
    dec->fC8[2] = 0;
    dec->fC8[3] = 0;
    dec->fC8[4] = 0;
    dec->fC8[5] = 0;
    dec->fC8[6] = 0;
    dec->fC8[7] = 0;
    dec->fC8[8] = 0;
    dec->fC8[9] = 0;
    dec->fC8[10] = 0;
    dec->fC8[11] = 0;
    dec->fC8[12] = 0;
    dec->fC8[13] = 0;
    dec->f108 = 0;
    dec->fC = 0;
    dec->f18 = 0;
    dec->f3C = 0;
    dec->f48 = 0;
    dec->f54 = 0;
    dec->f100 = -1;
    dec->f24 = mpeg_stop_ipu_dma;
    dec->f30 = mpeg_restart_ipu_dma;
    dec->f60 = reserve_aligned_buffer_space(dec, dec->f118, 0x800, 8);
    dec->f64 = 0;
    dec->f10C = 0;
    dec->f110 = 0;
    dec->f114 = 0;
    dec->f8C = 0;
    dec->f90 = 0;
    dec->f98 = -1;
    dec->fA0 = 0;
    dec->f9C = 0;
    dec->fC0 = 0;
    dec->fA8 = -1;
    dec->fAC = -1;
    dec->fB0 = -1;
    dec->f868 = mpeg;
    dec->fC4 = 1;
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
    arena_save_mark(dec->f118);
    dec->f860 = -1;
    dec->f85C = 0;
    dec->f864 = 0;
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

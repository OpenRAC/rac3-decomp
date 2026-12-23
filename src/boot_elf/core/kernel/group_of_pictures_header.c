#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/core/kernel/group_of_pictures_header.h"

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
} S_133C58;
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
} S_133DF8;
typedef struct {
    s32 w;
    s32 h;
    u8 pad8[0x40 - 8];
    S_133DF8 *q;
} MpegHandle;
extern void arena_rewind();
extern u32 reserve_aligned_buffer_space();

/* localdecomp:start func_001343C0 */
/* Parses a group-of-pictures header: skips the time code, keeps the closed-GOP and broken-link
   flags and sets the frame number the new group counts from. */
void _groupOfPicturesHeader(u8 *dec) {
    *(s32 *)(dec + 0xFC) = 0;
    *(s32 *)(dec + 0x864) = 1;
    *(s32 *)(dec + 0x85C) = *(s32 *)(dec + 0x860) + 1;
    mpeg_get_bits(dec, 1);
    mpeg_get_bits(dec, 5);
    mpeg_get_bits(dec, 6);
    mpeg_get_bits(dec, 1);
    mpeg_get_bits(dec, 6);
    mpeg_get_bits(dec, 6);
    *(s32 *)(dec + 0x1B4) = mpeg_get_bits(dec, 1);
    *(s32 *)(dec + 0x1B8) = mpeg_get_bits(dec, 1);
    mpeg_extension_and_user_data(dec);
}
/* localdecomp:end func_001343C0 */

/* localdecomp:start func_00134460 */
typedef struct {
    u8 pad0[0x160];
    s32 picture_coding_type;
    s32 full_pel_forward;
    s32 forward_f_code;
    s32 full_pel_backward;
    s32 backward_f_code;
    u8 pad174[0x1BC - 0x174];
    s32 frame_number;
    u8 pad1C0[0x85C - 0x1C0];
    s32 gop_base;
    s32 max_frame_number;
    s32 first_in_gop;
} S_134460;

extern u32 mpeg_get_bits();
extern void mpeg_skip_header_bits_boot();
extern void mpeg_extension_and_user_data();

/* Parses a picture header: coding type, MPEG-1 motion vector fields and any extensions. Turns
   the 10-bit temporal reference into a running frame number and tracks the highest seen. */
void mpeg_picture_header(S_134460 *dec)
{
    s32 temporal_ref;
    s32 wrapped;
    s32 last_ref;

    temporal_ref = mpeg_get_bits(dec, 10);
    dec->picture_coding_type = mpeg_get_bits(dec, 3);
    mpeg_get_bits(dec, 16);
    if (dec->picture_coding_type == 2 || dec->picture_coding_type == 3) {
        dec->full_pel_forward = mpeg_get_bits(dec, 1);
        dec->forward_f_code = mpeg_get_bits(dec, 3);
    }
    if (dec->picture_coding_type == 3) {
        dec->full_pel_backward = mpeg_get_bits(dec, 1);
        dec->backward_f_code = mpeg_get_bits(dec, 3);
    }
    while (mpeg_get_bits(dec, 1) != 0) {
        mpeg_skip_header_bits_boot(dec, 8);
    }
    mpeg_extension_and_user_data(dec);
    wrapped = 0;
    last_ref = 0;
    if (dec->picture_coding_type != 3 && temporal_ref != 0) {
        /* tr comes from a 10-bit read, so it is never negative and this test cannot succeed. */
        if (temporal_ref < 0) {
            wrapped = dec->first_in_gop == 0;
        }
        dec->first_in_gop = 0;
        last_ref = temporal_ref;
    }
    dec->frame_number = dec->gop_base + temporal_ref;
    if (wrapped && last_ref >= temporal_ref) {
        dec->frame_number += 0x400;
    }
    dec->max_frame_number = (dec->max_frame_number < dec->frame_number) ? dec->frame_number : dec->max_frame_number;
}
/* localdecomp:end func_00134460 */

/* localdecomp:start func_001345A8 */
typedef struct {
    u8 pad0[0x134];
    u32 width;
    u32 height;
    u8 pad13C[0x144 - 0x13C];
    int bit_rate;
    int vbv_buffer_size;
    int progressive_sequence;
    int chroma_format;
    u8 pad154[0x858 - 0x154];
    int is_mpeg2;
} S_1345A8;
extern char mpeg_chroma_format_message[];
extern char mpeg_unsupported_profile_message[];
int mpeg_get_bits_001345A8(void *s, int n);
extern s32 _Error();

/* Parses the MPEG-2 sequence extension: marks the stream as MPEG-2, reports unsupported chroma
   format or profile, and adds the high bits to width, height, bit rate and buffer size. */
void func_001345A8(S_1345A8 *dec)
{
    u32 bits;
    u32 profile_level;
    u32 width_ext;
    u32 height_ext;
    u32 bit_rate_ext;
    u32 vbv_ext;

    dec->is_mpeg2 = 1;
    *(u32 *)0x10002010 &= ~0x800000;
    bits = (u32)mpeg_get_bits_001345A8(dec, 0x1C);
    bit_rate_ext = (bits >> 1) & 0xFFF;
    dec->chroma_format = (bits >> 17) & 3;
    height_ext = (bits >> 13) & 3;
    width_ext = (bits >> 15) & 3;
    if (dec->chroma_format != 1) {
        _Error(dec, mpeg_chroma_format_message);
    }
    dec->progressive_sequence = (bits >> 19) & 1;
    profile_level = bits >> 20;
    vbv_ext = (u32)mpeg_get_bits_001345A8(dec, 0x10) >> 8;
    if (profile_level != 0x48 && profile_level != 0x58 && profile_level != 0x44) {
        _Error(dec, mpeg_unsupported_profile_message);
    }
    dec->width = (width_ext << 12) | (dec->width & 0xFFF);
    dec->height = (height_ext << 12) | (dec->height & 0xFFF);
    dec->bit_rate += bit_rate_ext << 18;
    dec->vbv_buffer_size += vbv_ext << 10;
}
/* localdecomp:end func_001345A8 */

/* localdecomp:start func_001346E8 */
/* libmpeg: sequence extension flags (two IPU setup commands, two checks); 2.9-ee-991111 */
typedef struct {
    u8 pad0[0x828];
    s32 x828;           /* 0x828 */
    u32 x82C;           /* 0x82C */
    u8 pad830[0x850 - 0x830];
    u32 load_intra_matrix;     /* 0x850 */
    u32 load_non_intra_matrix; /* 0x854 */
} S_1346E8;

extern u32 mpeg_get_bits();
extern void mpeg_ipu_wait_if_busy(S_1346E8 *);
extern s32 _Error();
extern char mpeg_chroma_intra_matrix_message[];
extern char mpeg_chroma_non_intra_matrix_message[];

/* Sends a command to the IPU and records its type, noting whether it leaves look-ahead bits to
   be fetched again. */
static __inline__ void cmd_1346E8(S_1346E8 *dec, u32 cmd) {
    *(volatile u32 *)0x10002000 = cmd;
    dec->x82C = cmd & 0xF0000000;
    if (dec->x82C == 0x20000000 || dec->x82C == 0x30000000 || dec->x82C == 0x40000000) {
        dec->x828 = 0;
    } else {
        dec->x828 = 1;
    }
}

/* Parses a quantization matrix extension: loads new intra and non-intra matrices into the IPU if
   present and reports the unsupported chroma matrices. */
void mpeg_quant_matrix_extension(S_1346E8 *dec) {
    if ((dec->load_intra_matrix = mpeg_get_bits(dec, 1)) != 0) {
        mpeg_ipu_wait_if_busy(dec);
        cmd_1346E8(dec, 0x50000000);
        mpeg_ipu_wait_if_busy(dec);
    }
    if ((dec->load_non_intra_matrix = mpeg_get_bits(dec, 1)) != 0) {
        mpeg_ipu_wait_if_busy(dec);
        cmd_1346E8(dec, 0x58000000);
        mpeg_ipu_wait_if_busy(dec);
    }
    if (mpeg_get_bits(dec, 1) != 0) {
        _Error(dec, mpeg_chroma_intra_matrix_message);
    }
    if (mpeg_get_bits(dec, 1) != 0) {
        _Error(dec, mpeg_chroma_non_intra_matrix_message);
    }
}
/* localdecomp:end func_001346E8 */

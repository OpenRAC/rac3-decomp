#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/core/kernel/group_of_pictures_header.h"
#include "structs/boot_elf_records.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 133BB8.c's earlier functions (tools/port_from_us.py) */
void mpeg_byte_align_boot(void *s);
void mpeg_skip_start_code_boot(void *s);
int mpeg_peek_bits_boot(void *s, int n);
int mpeg_get_bits_00133C58(void *s, int n);
void mpeg_skip_header_bits_boot_00133C58(void *s, int n);
int mpeg_read_mb_address_increment(void *s);
void mpeg_error_format(void *s, char *fmt, int x);
extern s32 _Error();

/* localdecomp:start func_001343C0 */
/* Parses a group-of-pictures header: skips the time code, keeps the closed-GOP and broken-link
   flags and sets the frame number the new group counts from. */
void _groupOfPicturesHeader(struct GroupOfPicturesHeaderRecord *dec) {
    dec->unk_FC = 0;
    dec->unk_864 = 1;
    dec->unk_85C = dec->unk_860 + 1;
    mpeg_get_bits(dec, 1);
    mpeg_get_bits(dec, 5);
    mpeg_get_bits(dec, 6);
    mpeg_get_bits(dec, 1);
    mpeg_get_bits(dec, 6);
    mpeg_get_bits(dec, 6);
    dec->unk_1B4 = mpeg_get_bits(dec, 1);
    dec->unk_1B8 = mpeg_get_bits(dec, 1);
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

/* Parses the MPEG-2 sequence extension: marks the stream as MPEG-2, reports unsupported chroma
   format or profile, and adds the high bits to width, height, bit rate and buffer size. */
void sequence_extension(S_1345A8 *dec)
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
    s32 need_bits;           /* 0x828 */
    u32 command_class;           /* 0x82C */
    u8 pad830[0x850 - 0x830];
    u32 load_intra_matrix;     /* 0x850 */
    u32 load_non_intra_matrix; /* 0x854 */
} S_1346E8;

extern void mpeg_ipu_wait_if_busy(S_1346E8 *);
extern char mpeg_chroma_intra_matrix_message[];
extern char mpeg_chroma_non_intra_matrix_message[];

/* Sends a command to the IPU and records its type, noting whether it leaves look-ahead bits to
   be fetched again. */
static __inline__ void cmd_1346E8(S_1346E8 *dec, u32 cmd) {
    *(volatile u32 *)0x10002000 = cmd;
    dec->command_class = cmd & 0xF0000000;
    if (dec->command_class == 0x20000000 || dec->command_class == 0x30000000 || dec->command_class == 0x40000000) {
        dec->need_bits = 0;
    } else {
        dec->need_bits = 1;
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

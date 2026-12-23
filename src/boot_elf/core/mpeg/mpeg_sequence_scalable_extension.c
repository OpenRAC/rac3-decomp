#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/core/mpeg/mpeg_sequence_scalable_extension.h"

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
} S_134460;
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
} S_1345A8;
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
} S_1346E8;
extern u32 mpeg_get_bits();
extern void mpeg_ipu_wait_if_busy(S_1346E8 *);
extern s32 _Error();
extern char mpeg_chroma_intra_matrix_message[];
extern char mpeg_chroma_non_intra_matrix_message[];

/* localdecomp:start func_001347D0 */
extern u8 mpeg_sequence_scalable_message[];
/* Reports that the sequence scalable extension is not implemented. */
void mpeg_sequence_scalable_extension(s32 dec) {
    _Error(dec, mpeg_sequence_scalable_message);
}
/* localdecomp:end func_001347D0 */

/* localdecomp:start func_001347E0 */
extern u8 mpeg_unknown_extension_message[];
/* Reports an unknown extension. */
void mpeg_unknown_extension(s32 dec) {
    _Error(dec, mpeg_unknown_extension_message);
}
/* localdecomp:end func_001347E0 */

/* localdecomp:start func_001347F0 */
typedef struct {
    u8 pad0[0xE8];
    s32 first_structure;
    u8 padEC[0x174 - 0xEC];
    s32 f174;
    s32 f178;
    s32 f17C;
    s32 f180;
    s32 picture_structure;
    s32 top_field_first;
    s32 frame_pred_frame_dct;
    s32 concealment_vectors;
    s32 repeat_first_field;
    s32 progressive_frame;
} MpegPictureCodingFields;

/* Parses the MPEG-2 picture coding extension: the four f_codes, picture structure and frame
   flags, passing DC precision and the quantizer scale, VLC format and scan choices to the IPU
   control register. */
void func_001347F0(MpegPictureCodingFields *dec)
{
    s32 bits;
    s32 composite;
    u8 v_axis, field_sequence, sub_carrier, burst_amplitude, sub_carrier_phase;

    dec->f174 = mpeg_get_bits(dec, 4);
    dec->f178 = mpeg_get_bits(dec, 4);
    dec->f17C = mpeg_get_bits(dec, 4);
    dec->f180 = mpeg_get_bits(dec, 4);
    bits = mpeg_get_bits(dec, 2);
    *(volatile u32 *)0x10002010 = (*(u32 *)0x10002010 & 0xFFFCFFFF) | (bits << 16);
    bits = mpeg_get_bits(dec, 2);
    dec->picture_structure = bits;
    if (dec->first_structure == 0) {
        dec->first_structure = bits;
    }
    dec->top_field_first = mpeg_get_bits(dec, 1);
    dec->frame_pred_frame_dct = mpeg_get_bits(dec, 1);
    dec->concealment_vectors = mpeg_get_bits(dec, 1);
    bits = mpeg_get_bits(dec, 1);
    *(volatile u32 *)0x10002010 = (*(u32 *)0x10002010 & 0xFFBFFFFF) | (bits << 22);
    bits = mpeg_get_bits(dec, 1);
    *(volatile u32 *)0x10002010 = (*(u32 *)0x10002010 & 0xFFDFFFFF) | (bits << 21);
    bits = mpeg_get_bits(dec, 1);
    *(volatile u32 *)0x10002010 = (*(u32 *)0x10002010 & 0xFFEFFFFF) | (bits << 20);
    dec->repeat_first_field = mpeg_get_bits(dec, 1);
    mpeg_get_bits(dec, 1);
    dec->progressive_frame = mpeg_get_bits(dec, 1);
    composite = mpeg_get_bits(dec, 1);
    if (composite) {
        v_axis = mpeg_get_bits(dec, 1);
        field_sequence = mpeg_get_bits(dec, 3);
        sub_carrier = mpeg_get_bits(dec, 1);
        burst_amplitude = mpeg_get_bits(dec, 7);
        sub_carrier_phase = mpeg_get_bits(dec, 8);
    }
}
/* localdecomp:end func_001347F0 */

/* localdecomp:start func_001349D8 */
extern u8 mpeg_spatial_scalable_message[];
/* Reports that the picture spatial scalable extension is not supported. */
void mpeg_picture_spatial_scalable_extension(s32 dec) {
    _Error(dec, mpeg_spatial_scalable_message);
}
/* localdecomp:end func_001349D8 */

/* localdecomp:start func_001349E8 */
extern u8 mpeg_temporal_scalable_message[];
/* Reports that the picture temporal scalable extension is not supported. */
void mpeg_picture_temporal_scalable_extension(s32 dec) {
    _Error(dec, mpeg_temporal_scalable_message);
}
/* localdecomp:end func_001349E8 */

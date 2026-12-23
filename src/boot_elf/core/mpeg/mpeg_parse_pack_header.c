#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/core/mpeg/mpeg_parse_pack_header.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 133BB8.c's earlier functions (tools/port_from_us.py) */
extern s32 DIntr(void);
extern void EIntr_00133BB8(void);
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
typedef struct { u8 pad[0xC4]; s32 xC4; u8 pad2[0x24]; s32 xEC; s32 xF0; s32 xF4; s32 xF8; } MpegPictureRequest;
typedef struct { u8 pad[0x40]; MpegPictureRequest *x40; } MpegPictureRequestHandle;
extern s32 mpeg_decode_until_output(MpegPictureRequestHandle *);
typedef struct {
    s32 x0;
    s32 x4;
    s32 x8;
    u8 pC[0x98 - 0xC];
    s32 x98;
    u8 p9C[0xC0 - 0x9C];
    s32 xC0;
    u8 pC4[0x128 - 0xC4];
    s32 x128;
    u8 p12C[0x858 - 0x12C];
    s32 x858;
    u8 p85C[0x878 - 0x85C];
    s32 x878;
} MpegPlayback;
typedef struct {
    u8 p0[8];
    s32 x8;
    u8 pC[0x40 - 0xC];
    MpegPlayback *x40;
} MpegPlaybackHandle;
extern void mpeg_clear_each(MpegPlayback *);
typedef struct { u8 pad[0x184]; s32 x184; } MpegPictureMode;
typedef struct { u8 pad[0x40]; MpegPictureMode *x40; } MpegProcessHandle;
extern s32 mpeg_decode_frame_picture(MpegProcessHandle *, s32, s32);
extern s32 mpeg_decode_field_pictures(MpegProcessHandle *, s32, s32);
typedef struct { u8 pad[0x28]; s32 x28; } MpegReference;
typedef struct { u8 pad[0x1C8]; MpegReference *a0; MpegReference *b0; u8 p1[8]; MpegReference *a1; MpegReference *b1; u8 p2[8]; MpegReference *a2; MpegReference *b2; } MpegReferences;
typedef struct { u8 pad[0x40]; MpegReferences *x40; } MpegReferenceHandle;
typedef struct {
    u8 pad[0x28];
    s32 x28;
} MpegPicture;
typedef struct {
    u8 pad[0x130];
    s32 x130;
    u8 pad134[0x50];
    s32 x184;
    u8 pad188[0x48];
    MpegPicture *x1D0;
    u8 pad1D4[0xC];
    MpegPicture *x1E0;
    u8 pad1E4[0xC];
    MpegPicture *x1F0;
} MpegPictureDecoder;
extern char mpeg_odd_field_pictures_message[];
extern char mpeg_unknown_picture_structure_message[];
extern s32 _Error();
extern s32 mpeg_decode_picture_slices(MpegPictureDecoder *);
typedef struct { u32 x0; u32 x4; u32 x8; } MpegArena;
extern s32 _Error();
extern char mpeg_work_area_size_message[];
typedef struct { u8 pad[0x40]; u8 *x40; } MpegSuspendHandle;
extern void sce_ipu_stop_dma(u8 *);
typedef struct { u8 pad[0x40]; u8 *x40; } MpegResumeHandle;
extern void sce_ipu_restart_dma(u8 *);
typedef struct {
    u8 pad0[0xEC];
    u32 fEC;
    u8 padF0[4];
    int fF4;
    int fF8;
    u8 padFC[0x184 - 0xFC];
    int f184;
} MpegDestination;
typedef struct {
    u32 f0;
    u8 pad4[0xC - 4];
    int fC;
    int f10;
} MpegCopySource;
int DIntr(void);
int EIntr(void);
typedef struct {
    u8 pad0[4];
    int f4;
    int f8;
    int fC;
    int f10;
    u8 pad14[4];
    long f18;
    long f20;
    int f28;
    int f2C;
    int f30;
    int f34;
    int f38;
    int f3C;
    int f40;
    int f44;
    int f48;
    int f4C;
    int f50;
    int f54;
    int f58;
    int f5C;
    int f60;
} MpegField;
typedef struct {
    long a;
    long b;
    long c;
} MpegFieldTime;
typedef struct {
    u8 pad0[0x10];
    MpegFieldTime ts[2];
} MpegFieldOutput;
typedef struct {
    u8 pad0[8];
    int f8;
    u8 padC[0x8C - 0xC];
    int f8C;
    long f90;
    int f98;
    int f9C;
    long fA0;
    u8 padA8[0xC0 - 0xA8];
    int fC0;
    int fC4;
    int fC8;
    int fCC;
    int fD0;
    int fD4;
    int fD8;
    u8 padDC[0xE0 - 0xDC];
    int fE0;
    int fE4;
    u8 padE8[0xF0 - 0xE8];
    int fF0;
    int fF4;
    int fF8;
    u8 padFC[0x100 - 0xFC];
    long f100;
    int f108;
    u8 pad10C[0x128 - 0x10C];
    int f128;
    u8 pad12C[0x184 - 0x12C];
    int f184;
    u8 pad188[0x834 - 0x188];
    int f834;
    u8 pad838[0x868 - 0x838];
    MpegFieldOutput *f868;
} MpegFieldState;
extern char mpeg_small_picture_buffer_message[];
int ksnprintf(char *buf, int n, const char *fmt, ...);
void mpeg_convert_picture_boot();
void _cpr8();
typedef struct {
    u8 pad0[4];
    int f4;
    int f8;
    u8 padC[0xC0 - 0xC];
    int fC0;
    u8 padC4[0x128 - 0xC4];
    int f128;
    u8 pad12C[0x130 - 0x12C];
    int f130;
    u8 pad134[0x184 - 0x134];
    int f184;
    u8 pad188[0x1CC - 0x188];
    int f1CC;
    u8 pad1D0[0x1DC - 0x1D0];
    MpegField *f1DC;
    u8 pad1E0[0x1EC - 0x1E0];
    MpegField *f1EC;
} MpegFlushState;
typedef struct {
    u8 pad0[8];
    int f8;
    u8 padC[0x40 - 0xC];
    MpegFlushState *f40;
} MpegFlushHandle;
extern char mpeg_missing_second_field_message[];
extern void mpeg_output_frame_picture(MpegFlushState *s, int a, int b);
void mpeg_output_field_pair(MpegFieldState *s, MpegField *a1, MpegField *a2, int n);
typedef struct {
    u8 pad0[0x108];
    s32 f108;
    u8 pad10C[0x160 - 0x10C];
    s32 f160;
    u8 pad164[0x184 - 0x164];
    s32 f184;
    u8 pad188[0x1C8 - 0x188];
    s32 f1C8;
    u8 pad1CC[0x1D4 - 0x1CC];
    s32 f1D4;
    u8 pad1D8[0x1D8 - 0x1D8];
    s32 f1D8;
    u8 pad1DC[0x1E4 - 0x1DC];
    s32 f1E4;
    u8 pad1E8[0x1E8 - 0x1E8];
    s32 f1E8;
    u8 pad1EC[0x1F4 - 0x1EC];
    s32 f1F4;
} MpegDisplayOrder;

/* localdecomp:start func_00137450 */
/* libmpeg: skip a PS system header (then its stream entries); 2.9-ee-991111 */
typedef struct {
    u64 buf;
    u64 pos;
    u32 x10;
    u8 *ptr;
    s32 bits;
    u8 *start;
    u8 *end;
} MpegSystemBits;

/* Drops `bit_count` bits from the 64-bit buffer, refills it a byte at a time from the ring
   buffer and advances the bit position. */
static __inline__ void skip_137450(MpegSystemBits *bs, s32 bit_count) {
    bs->buf <<= bit_count;
    bs->bits -= bit_count;
    while (bs->bits <= 56) {
        bs->buf |= (u64)*bs->ptr++ << (56 - bs->bits);
        if (bs->ptr >= bs->end) bs->ptr = bs->start;
        bs->bits += 8;
    }
    bs->pos += bit_count;
}

/* Returns the next `bit_count` bits without consuming them. */
static __inline__ u32 show_137450(MpegSystemBits *bs, s32 bit_count) {
    return bs->buf >> (64 - bit_count);
}

/* Skips an MPEG system header: the fixed 96 bits, then each 24-bit stream entry, which starts
   with a 1 bit. Returns 1. */
s32 mpeg_skip_system_header_boot(MpegSystemBits *bs) {
    skip_137450(bs, 56);
    skip_137450(bs, 40);
    while (show_137450(bs, 1) == 1) {
        skip_137450(bs, 24);
    }
    return 1;
}
/* localdecomp:end func_00137450 */

/* localdecomp:start func_00137620 */
typedef struct {
    u64 buf;
    u64 pos;
    u32 x10;
    u8 *ptr;
    s32 bits;
    u8 *start;
    u8 *end;
} MpegPackBits;

typedef struct {
    u32 ext;
    u32 scr;
    u32 scr_hi;
    u32 sys;
} MpegPackHeader;

extern s32 mpeg_skip_system_header_boot_00137620(MpegPackBits *, MpegPackHeader *);

/* Drops `bit_count` bits from the 64-bit buffer, refills it a byte at a time from the ring
   buffer and advances the bit position. */
static __inline__ void skip_137620(MpegPackBits *bs, s32 bit_count) {
    bs->buf <<= bit_count;
    bs->bits -= bit_count;
    while (bs->bits <= 56) {
        bs->buf |= (u64)*bs->ptr++ << (56 - bs->bits);
        if (bs->ptr >= bs->end) bs->ptr = bs->start;
        bs->bits += 8;
    }
    bs->pos += bit_count;
}

/* Reads and consumes the next `bit_count` bits. */
static __inline__ u32 getbits_137620(MpegPackBits *bs, s32 bit_count) {
    u32 value = bs->buf >> (64 - bit_count);
    skip_137620(bs, bit_count);
    return value;
}

/* Parses an MPEG-2 pack header into `ph` (the system clock reference and its extension), skips
   the stuffing bytes and any system header that follows. Returns 1. */
s32 mpeg_parse_pack_header(MpegPackBits *bs, MpegPackHeader *ph) {
    u32 scr_top3, scr_mid15, scr_low15, stuffing_bytes, i;

    skip_137620(bs, 34);
    scr_top3 = getbits_137620(bs, 3);
    skip_137620(bs, 1);
    scr_mid15 = getbits_137620(bs, 15);
    skip_137620(bs, 1);
    scr_low15 = getbits_137620(bs, 15);
    skip_137620(bs, 1);
    ph->ext = getbits_137620(bs, 9);
    skip_137620(bs, 30);
    stuffing_bytes = getbits_137620(bs, 3);
    ph->scr = (scr_top3 << 30) | (scr_mid15 << 15) | scr_low15;
    ph->scr_hi = scr_top3 >> 2;
    for (i = 0; i < stuffing_bytes; i++) {
        skip_137620(bs, 8);
    }
    if ((s32)(bs->buf >> 32) == 0x1BB) {
        ph->sys = 1;
        mpeg_skip_system_header_boot_00137620(bs, ph);
    } else {
        ph->sys = 0;
    }
    return 1;
}
/* localdecomp:end func_00137620 */

/* localdecomp:start func_00137CC8 */
/* MPEG-2 program stream: parse one PES packet header from the bit reader bs into out
   (Sony libmpeg, built with ee-gcc 2.9-ee-991111). */
typedef struct {
    unsigned long buf;   /* 0x00 */
    unsigned long pos;   /* 0x08: bit position */
    u8 *base;            /* 0x10 */
    u8 *ptr;             /* 0x14 */
    s32 cnt;             /* 0x18 */
    u8 *top;             /* 0x1C */
    u8 *end;             /* 0x20 */
    s32 size;            /* 0x24 */
} MpegPsBitStream;

typedef struct {
    unsigned long id;    /* 0x00 */
    u32 len;             /* 0x08 */
    u32 scrambling;      /* 0x0C */
    unsigned long pts;   /* 0x10 */
    unsigned long dts;   /* 0x18 */
    u32 datapos;         /* 0x20 */
    s32 datalen;         /* 0x24 */
    u32 pktpos;          /* 0x28 */
} MpegPesPacket;

typedef struct { u8 b[16]; } MpegPesTrickBits;
extern const MpegPesTrickBits mpeg_pes_trick_mode_bits;
extern char mpeg_pack_header_field_message[];

/* Refill the 64-bit bit buffer a byte at a time from the ring buffer. */
static __inline__ void fill_137CC8(MpegPsBitStream *bs) {
    while (bs->cnt < 57) {
        bs->buf |= (unsigned long)*bs->ptr++ << (56 - bs->cnt);
        if (bs->ptr >= bs->end) bs->ptr = bs->top;
        bs->cnt += 8;
    }
}

/* Reads and consumes the next `bit_count` bits, refilling the buffer and advancing the bit
   position. */
static __inline__ u32 getbits_137CC8(MpegPsBitStream *bs, s32 bit_count) {
    u32 value;
    value = bs->buf >> (64 - bit_count);
    bs->buf <<= bit_count;
    bs->cnt -= bit_count;
    fill_137CC8(bs);
    bs->pos += bit_count;
    return value;
}

/* Consumes `bit_count` bits, refilling the buffer and advancing the bit position. */
static __inline__ void skipbits_137CC8(MpegPsBitStream *bs, s32 bit_count) {
    bs->buf <<= bit_count;
    bs->cnt -= bit_count;
    fill_137CC8(bs);
    bs->pos += bit_count;
}

/* Jumps `byte_count` bytes ahead: moves the bit position, repoints into the ring buffer
   (wrapping at its end) and refills. */
static __inline__ void seek_137CC8(MpegPsBitStream *bs, s32 byte_count) {
    bs->buf = 0;
    bs->cnt = 0;
    bs->pos += byte_count * 8;
    bs->ptr = bs->base + (s32)(bs->pos >> 3);
    if (bs->ptr >= bs->end) bs->ptr -= bs->size;
    skipbits_137CC8(bs, 0);
}

/* Parses one PES packet header into `header` (stream id, length, PTS, DTS, payload position and
   length) and leaves the reader after the whole packet. Private streams get their 4 substream
   bytes appended to the id. Returns 0, after reporting an error, if the header carries a pack
   header field, else 1. */
s32 mpeg_parse_pes_header(void *mp, MpegPsBitStream *bs, MpegPesPacket *header) {
    MpegPesTrickBits optional_field_bits = mpeg_pes_trick_mode_bits;
    u32 value;
    u32 pts_dts_flags, escr_flag, trick_flags, extension_flag, header_data_len;
    s32 header_data_start;
    s32 payload_len;

    header->pktpos = bs->pos;
    skipbits_137CC8(bs, 24);
    header->id = (unsigned long)getbits_137CC8(bs, 8) << 32;
    value = getbits_137CC8(bs, 16);
    header->len = value;
    header->dts = -1;
    header->pts = -1;
    if (header->id != 0xBC00000000 && header->id != 0xBE00000000 && header->id != 0xBF00000000
        && header->id != 0xF000000000 && header->id != 0xF100000000 && header->id != 0xFF00000000
        && header->id != 0xF200000000 && header->id != 0xF800000000) {
        skipbits_137CC8(bs, 2);
        value = getbits_137CC8(bs, 2);
        header->scrambling = value;
        skipbits_137CC8(bs, 4);
        pts_dts_flags = getbits_137CC8(bs, 2);
        escr_flag = getbits_137CC8(bs, 1);
        trick_flags = getbits_137CC8(bs, 4);
        extension_flag = getbits_137CC8(bs, 1);
        header_data_len = getbits_137CC8(bs, 8);
        header_data_start = bs->pos;
        if (pts_dts_flags & 2) {
            u32 ts_top3, ts_mid15, ts_low15, ts_low32;
            skipbits_137CC8(bs, 4);
            ts_top3 = getbits_137CC8(bs, 3);
            skipbits_137CC8(bs, 1);
            ts_mid15 = getbits_137CC8(bs, 15);
            skipbits_137CC8(bs, 1);
            ts_low15 = getbits_137CC8(bs, 15);
            skipbits_137CC8(bs, 1);
            ts_low32 = (ts_top3 << 30) | (ts_mid15 << 15) | ts_low15;
            header->pts = (((unsigned long)(ts_top3 >> 2)) << 32) | ts_low32;
        }
        if (pts_dts_flags == 3) {
            u32 ts_top3, ts_mid15, ts_low15, ts_low32;
            skipbits_137CC8(bs, 4);
            ts_top3 = getbits_137CC8(bs, 3);
            skipbits_137CC8(bs, 1);
            ts_mid15 = getbits_137CC8(bs, 15);
            skipbits_137CC8(bs, 1);
            ts_low15 = getbits_137CC8(bs, 15);
            skipbits_137CC8(bs, 1);
            ts_low32 = (ts_top3 << 30) | (ts_mid15 << 15) | ts_low15;
            header->dts = (((unsigned long)(ts_top3 >> 2)) << 32) | ts_low32;
        }
        if (escr_flag == 1) {
            skipbits_137CC8(bs, 48);
        }
        if (trick_flags) {
            s32 n = optional_field_bits.b[trick_flags];
            skipbits_137CC8(bs, n);
        }
        if (extension_flag == 1) {
            u32 private_data_flag, pack_field_flag, sequence_counter_flag, pstd_flag, extension2_flag;
            private_data_flag = getbits_137CC8(bs, 1);
            pack_field_flag = getbits_137CC8(bs, 1);
            sequence_counter_flag = getbits_137CC8(bs, 1);
            pstd_flag = getbits_137CC8(bs, 1);
            skipbits_137CC8(bs, 3);
            extension2_flag = getbits_137CC8(bs, 1);
            if (private_data_flag == 1) {
                skipbits_137CC8(bs, 48);
                skipbits_137CC8(bs, 48);
                skipbits_137CC8(bs, 32);
            }
            if (pack_field_flag == 1) {
                _Error(mp, mpeg_pack_header_field_message);
                return 0;
            }
            if (sequence_counter_flag == 1) {
                skipbits_137CC8(bs, 16);
            }
            if (pstd_flag == 1) {
                skipbits_137CC8(bs, 16);
            }
            if (extension2_flag == 1) {
                u32 n, i;
                skipbits_137CC8(bs, 1);
                n = getbits_137CC8(bs, 7);
                for (i = 0; i < n; i++) {
                    skipbits_137CC8(bs, 8);
                }
            }
        }
        {
            s32 unread_bytes = header_data_len - (s32)((bs->pos - header_data_start) >> 3);
            if (unread_bytes) {
                seek_137CC8(bs, unread_bytes);
            }
        }
        payload_len = header->len - header_data_len - 3;
        header->datalen = payload_len;
        header->datapos = bs->pos;
        if (header->id == 0xBD00000000) {
            header->id |= getbits_137CC8(bs, 32);
            payload_len -= 4;
        }
        if (payload_len) {
            seek_137CC8(bs, payload_len);
        }
    } else if (header->id == 0xBC00000000 || header->id == 0xBF00000000 || header->id == 0xF000000000
               || header->id == 0xF100000000 || header->id == 0xFF00000000 || header->id == 0xF200000000
               || header->id == 0xF800000000) {
        s32 n = header->len;
        if (header->id == 0xBF00000000) {
            header->id |= getbits_137CC8(bs, 32);
            n -= 4;
        }
        if (n) {
            seek_137CC8(bs, n);
        }
    } else if (header->id == 0xBE00000000) {
        s32 n = header->len;
        if (n) {
            seek_137CC8(bs, n);
        }
    }
    return 1;
}
/* localdecomp:end func_00137CC8 */

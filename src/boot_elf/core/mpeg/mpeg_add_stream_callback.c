#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/core/mpeg/mpeg_add_stream_callback.h"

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
typedef struct {
    u64 buf;
    u64 pos;
    u32 x10;
    u8 *ptr;
    s32 bits;
    u8 *start;
    u8 *end;
} MpegSystemBits;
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
extern s32 mpeg_skip_system_header_boot(MpegPackBits *, MpegPackHeader *);
typedef struct {
    unsigned long buf;   
    unsigned long pos;   
    u8 *base;            
    u8 *ptr;             
    s32 cnt;             
    u8 *top;             
    u8 *end;             
    s32 size;            
} MpegPsBitStream;
typedef struct {
    unsigned long id;    
    u32 len;             
    u32 scr;             
    unsigned long pts;   
    unsigned long dts;   
    u32 datapos;         
    s32 datalen;         
    u32 pktpos;          
} MpegPesPacket;
typedef struct { u8 b[16]; } MpegPesTrickBits;
extern const MpegPesTrickBits mpeg_pes_trick_mode_bits;
extern char mpeg_pack_header_field_message[];

#include "cpu.h"

/* localdecomp:start func_00139A70 */
/* libmpeg sceMpegDemuxPssRing, the newer version (ee-gcc 2.9-ee-991111): the sysbit reader helpers
 * are inlined and every callback runs with the $gp its owner registered (sceMpegAddStrCallback,
 * `mpeg_add_stream_callback`, stores it). Shape of the older version as the RAC1 NTSC decomp, Lombyte (GPL-3.0),
 * has it: src/sdk/mpeg/api/sce_mpeg_demux_pss_ring.c; the bit reader as `mpeg_parse_pes_header`'s helpers. */
typedef struct {
    u64 id;
    u64 mask;
    s32 (*func)(void *mp, void *cbstr, s32 data);
    s32 data;
    void *gp;
    u32 pad;
} MpegStreamCallback;

typedef struct {
    u8 pad0[0x60];
    MpegStreamCallback *tbl;
    s32 n;
} MpegDemuxSystem;

typedef struct {
    u8 pad0[0x40];
    MpegDemuxSystem *sys;
} MpegDemuxHandle;

typedef struct {
    u64 buf;   /* 0x00 */
    u64 pos;   /* 0x08: bit position */
    u8 *base;  /* 0x10 */
    u8 *ptr;   /* 0x14 */
    s32 cnt;   /* 0x18 */
    u8 *top;   /* 0x1C */
    u8 *end;   /* 0x20 */
    s32 size;  /* 0x24 */
} MpegRingBitStream;

typedef struct {
    u64 id;       /* 0x00 */
    u32 len;      /* 0x08 */
    u32 scr;      /* 0x0C */
    u64 pts;      /* 0x10 */
    u64 dts;      /* 0x18 */
    s32 datapos;  /* 0x20 */
    s32 datalen;  /* 0x24 */
    s32 pktpos;   /* 0x28 */
    s32 pad2C;
} MpegDemuxPesPacket;

typedef struct {
    s32 pack[6];
    MpegDemuxPesPacket pes;
} MpegPssHeader;

typedef struct {
    s32 type;
    u8 *header;
    u8 *data;
    s32 len;
    u64 pts;
    u64 dts;
} MpegStreamPacket;

extern s32 mpeg_parse_pack_header(MpegRingBitStream *bs, MpegPssHeader *hdr);
extern s32 mpeg_parse_pes_header(MpegDemuxSystem *sys, MpegRingBitStream *bs, MpegDemuxPesPacket *out);

/* Refill the 64-bit bit buffer a byte at a time from the ring buffer (`mpeg_parse_pes_header`'s fill). */
static __inline__ void fill_139A70(MpegRingBitStream *bs) {
    while (bs->cnt < 57) {
        bs->buf |= (u64)*bs->ptr++ << (56 - bs->cnt);
        if (bs->ptr >= bs->end) bs->ptr = bs->top;
        bs->cnt += 8;
    }
}

/* Points the bit reader at `start` inside the ring buffer, fills it and sets the bit position to
   0. */
static __inline__ void init_139A70(MpegRingBitStream *bs, u8 *start, u8 *bufstart, s32 bufsize) {
    bs->size = bufsize;
    bs->base = start;
    bs->ptr = start;
    bs->pos = 0;
    bs->top = bufstart;
    bs->end = bufstart + bufsize;
    bs->buf = 0;
    bs->cnt = 0;
    fill_139A70(bs);
    bs->pos = 0;
}

/* Returns the next `bit_count` bits without consuming them. */
static __inline__ u32 show_139A70(MpegRingBitStream *bs, s32 bit_count) {
    return bs->buf >> (64 - bit_count);
}

/* Returns the ring buffer address of the byte at bit position `bit_pos`, wrapped at the end of
   the buffer. */
static __inline__ u8 *pointer_139A70(MpegRingBitStream *bs, s32 bit_pos) {
    u8 *ptr = bs->base + (bit_pos >> 3);
    if (ptr >= bs->end) ptr -= bs->size;
    return ptr;
}

/* Demultiplexes a program stream held in a ring buffer: parses packs and PES packets and hands
   each packet to the callback registered for its stream, or to the callback for any private
   stream. Returns how many bytes were consumed, counting up to the last packet whose callback
   returned nonzero. */
s32 func_00139A70(MpegDemuxHandle *mpeg, u8 *start, s32 available_bytes, u8 *bufstart, s32 bufsize) {
    MpegRingBitStream bs;
    MpegPssHeader hdr;
    MpegRingBitStream *bitstream;
    MpegPssHeader *pss_header;
    MpegStreamPacket packet;
    s32 (*fallback_func)(void *, void *, s32) = 0;
    s32 fallback_data = 0;
    MpegStreamCallback *callbacks;
    s32 consumed_bytes;
    void *fallback_gp;
    s32 i;
    s32 keep_going;
    MpegDemuxSystem *sys;

    /* Retail stores consumed_bytes and cbgp in the first block, between the reader setup's stores
     * (sched1 pairs each constant set with a store, in source order); consumed_bytes before the
     * setup, as its refill loop would otherwise put the store after the loop. */
    keep_going = 1;
    consumed_bytes = 0;
    pss_header = &hdr;
    fallback_gp = 0;
    sys = mpeg->sys;
    callbacks = sys->tbl;
    init_139A70(&bs, start, bufstart, bufsize);
    bitstream = &bs;
    i = 0;
    /* sys->n > 0 rather than i < sys->n: combine then leaves i = 0 with its REG_EQUAL note, local-alloc
     * doubles i's live length, and global-alloc gives pss_header $s2 before i, as retail. */
    if (sys->n > 0) {
        do {
            if (callbacks[i].id == 0xBDFF000000ULL) {
                fallback_func = callbacks[i].func;
                fallback_data = callbacks[i].data;
                fallback_gp = callbacks[i].gp;
            }
            if (fallback_func != 0) {
                break;
            }
            i++;
        } while (i < sys->n);
    }
    for (;;) {
        if (show_139A70(bitstream, 32) == 0x1BA) {
            mpeg_parse_pack_header(bitstream, pss_header);
        }
        while (show_139A70(bitstream, 24) == 1 && show_139A70(bitstream, 32) != 0x1BA &&
               show_139A70(bitstream, 32) != 0x1B9 && (s32)bitstream->pos < available_bytes * 8 && keep_going) {
            mpeg_parse_pes_header(sys, bitstream, &pss_header->pes);
            if ((s32)bitstream->pos > available_bytes * 8) {
                continue;
            }
            for (i = 0; i < sys->n; i++) {
                if (callbacks[i].id == (pss_header->pes.id & callbacks[i].mask)) {
                    /* headerpos local to each block: one function-wide pseudo would be a global
                     * allocno preferring $v1, and the header pointer would follow it ($a0 in retail). */
                    void *gp;
                    s32 headerpos = pss_header->pes.pktpos;
                    packet.type = 6;
                    packet.header = pointer_139A70(bitstream, headerpos);
                    packet.data = pointer_139A70(bitstream, pss_header->pes.datapos);
                    packet.len = pss_header->pes.datalen;
                    packet.pts = pss_header->pes.pts;
                    packet.dts = pss_header->pes.dts;
                    gp = CpuSwapGp(callbacks[i].gp);
                    keep_going = callbacks[i].func(mpeg, &packet, callbacks[i].data);
                    CpuSwapGp(gp);
                    break;
                }
            }
            if (i == sys->n && fallback_func != 0) {
                void *gp;
                s32 headerpos = pss_header->pes.pktpos;
                packet.type = 6;
                packet.header = pointer_139A70(bitstream, headerpos);
                packet.data = pointer_139A70(bitstream, pss_header->pes.datapos);
                packet.len = pss_header->pes.datalen;
                packet.pts = pss_header->pes.pts;
                packet.dts = pss_header->pes.dts;
                gp = CpuSwapGp(fallback_gp);
                keep_going = fallback_func(mpeg, &packet, fallback_data);
                CpuSwapGp(gp);
            }
            if (keep_going) {
                consumed_bytes = bitstream->pos >> 3;
            }
        }
        if ((s32)bitstream->pos > available_bytes * 8 || show_139A70(bitstream, 32) != 0x1BA) {
            break;
        }
    }
    return consumed_bytes;
}
/* localdecomp:end func_00139A70 */

/* API and inline key conversion compared with the RAC1 NTSC decomp, Lombyte (GPL-3.0):
 * src/sdk/dma/sce_mpeg_add_str_callback.c and src/sdk/library/type2id.c. */
typedef struct { u64 key; u64 mask; s32 handler; s32 argument; void *gp; u32 pad; } CallbackRecord;
typedef struct { u8 pad[0x60]; CallbackRecord *records; s32 count; } CallbackState;
typedef struct { u8 pad[0x40]; CallbackState *state; } CallbackOwner;
typedef struct { u64 key; u64 mask; } CallbackDescriptor;
extern CallbackDescriptor mpeg_stream_type_descriptors[];
/* Builds the stream id that a callback of the given stream type and channel matches, or 0 for an
   unknown type. */
static __inline__ u64 callback_key(s32 type, s32 channel) {
    u64 key = 0;
    s32 shift = 0;
    if ((u32)type < 10) {
        switch (mpeg_stream_type_descriptors[type].mask) {
        case 0xFFFFFFFFFFULL: shift = 0; break;
        case 0xFFFF000000ULL: shift = 24; break;
        case 0xFF00000000ULL: shift = 32; break;
        default: return 0;
        }
        key = mpeg_stream_type_descriptors[type].key | ((u64)channel << shift);
    }
    return key;
}
/* localdecomp:start func_00139E50 */
/* Registers a stream callback for a stream type and channel, replacing any with the same id, and
   saves $gp to call it with. Returns the previous handler, or 0. */
s32 mpeg_add_stream_callback(CallbackOwner *owner, s32 type, s32 data, s32 handler, s32 argument) {
    CallbackState *state = owner->state;
    CallbackRecord *records = state->records;
    s32 previous = 0;
    u64 key = callback_key(type, data);
    s32 i;
    for (i = 0; i < state->count; i++) {
        if (key == records[i].key) { previous = records[i].handler; break; }
    }
    if (i < 64) {
        records[i].key = key;
        records[i].handler = handler;
        records[i].argument = argument;
        records[i].mask = mpeg_stream_type_descriptors[type].mask;
        records[i].gp = CpuGetGp();
        /* The count also grows when an existing entry is replaced. */
        state->count++;
    }
    return previous;
}
/* localdecomp:end func_00139E50 */

/* localdecomp:start func_00139F80 */
extern u8 mpeg_error_print_format[];
extern void kprintf(void *, s32);
/* Prints an MPEG error message; used when no error callback is registered. */
void mpeg_print_error_boot(s32 message) {
    kprintf(mpeg_error_print_format, message);
}
/* localdecomp:end func_00139F80 */

#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/core/mpeg/mpeg_add_stream_callback.h"
#include "structs/globals_movie.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 133BB8.c's earlier functions (tools/port_from_us.py) */
extern s32 DIntr(void);
void mpeg_byte_align_boot(void *s);
void mpeg_skip_start_code_boot(void *s);
int mpeg_peek_bits_boot(void *s, int n);
int mpeg_get_bits_00133C58(void *s, int n);
void mpeg_skip_header_bits_boot(void *s, int n);
int mpeg_read_mb_address_increment(void *s);
void mpeg_error_format(void *s, char *fmt, int x);
int mpeg_get_bits_001345A8(void *s, int n);
typedef struct {
    u8 pad0[0x828];
    s32 unk_828;           
    u32 unk_82C;           
    u8 pad830[0x850 - 0x830];
    u32 unk_850;           
    u32 unk_854;           
} MpegAddStreamCallbackMpegQuantizers;
typedef struct {
    /* 0x000 */ u8 pad[0x878];
    /* 0x878 */ s32 unk_878;
} MpegAddStreamCallbackMpegExtensionState;
typedef struct {
    /* 0x00 */ u8 pad[0xC4];
    /* 0xC4 */ s32 unk_C4;
    /* 0xC8 */ u8 pad2[0x24];
    /* 0xEC */ s32 unk_EC;
    /* 0xF0 */ s32 unk_F0;
    /* 0xF4 */ s32 unk_F4;
    /* 0xF8 */ s32 unk_F8;
} MpegAddStreamCallbackMpegPictureRequestLocal;
typedef struct {
    /* 0x00 */ u8 pad[0x40];
    /* 0x40 */ MpegAddStreamCallbackMpegPictureRequestLocal *unk_40;
} MpegAddStreamCallbackMpegPictureRequestHandle;
typedef struct {
    s32 unk_00;
    s32 unk_04;
    s32 unk_08;
    u8 unk_0C[0x98 - 0xC];
    s32 unk_98;
    u8 unk_9C[0xC0 - 0x9C];
    s32 unk_C0;
    u8 unk_C4[0x128 - 0xC4];
    s32 unk_128;
    u8 unk_12C[0x858 - 0x12C];
    s32 unk_858;
    u8 unk_85C[0x878 - 0x85C];
    s32 unk_878;
} MpegAddStreamCallbackMpegPlayback;
typedef struct {
    /* 0x000 */ u8 pad[0x184];
    /* 0x184 */ s32 unk_184;
} MpegAddStreamCallbackMpegPictureMode;
typedef struct {
    /* 0x00 */ u8 pad[0x40];
    /* 0x40 */ MpegAddStreamCallbackMpegPictureMode *unk_40;
} MpegAddStreamCallbackMpegProcessHandle;
typedef struct {
    u8 pad[0x28];
    s32 unk_28;
} MpegPicture;
typedef struct {
    u8 pad[0x130];
    s32 unk_130;
    u8 pad134[0x50];
    s32 unk_184;
    u8 pad188[0x48];
    MpegPicture *unk_1D0;
    u8 pad1D4[0xC];
    MpegPicture *unk_1E0;
    u8 pad1E4[0xC];
    MpegPicture *unk_1F0;
} MpegAddStreamCallbackMpegPictureDecoder;
int DIntr(void);
int EIntr(void);
typedef struct {
    u8 pad0[4];
    int unk_04;
    int unk_08;
    int unk_0C;
    int unk_10;
    u8 pad14[4];
    long unk_18;
    long unk_20;
    int unk_28;
    int unk_2C;
    int unk_30;
    int unk_34;
    int unk_38;
    int unk_3C;
    int unk_40;
    int unk_44;
    int unk_48;
    int unk_4C;
    int unk_50;
    int unk_54;
    int unk_58;
    int unk_5C;
    int unk_60;
} MpegField;
typedef struct {
    long a;
    long b;
    long c;
} MpegAddStreamCallbackMpegFieldTime;
typedef struct {
    u8 pad0[0x10];
    MpegAddStreamCallbackMpegFieldTime ts[2];
} MpegAddStreamCallbackMpegFieldOutput;
typedef struct {
    u8 pad0[8];
    int unk_08;
    u8 padC[0x8C - 0xC];
    int unk_8C;
    long unk_90;
    int unk_98;
    int unk_9C;
    long unk_A0;
    u8 padA8[0xC0 - 0xA8];
    int unk_C0;
    int unk_C4;
    int unk_C8;
    int unk_CC;
    int unk_D0;
    int unk_D4;
    int unk_D8;
    u8 padDC[0xE0 - 0xDC];
    int unk_E0;
    int unk_E4;
    u8 padE8[0xF0 - 0xE8];
    int unk_F0;
    int unk_F4;
    int unk_F8;
    u8 padFC[0x100 - 0xFC];
    long unk_100;
    int unk_108;
    u8 pad10C[0x128 - 0x10C];
    int unk_128;
    u8 pad12C[0x184 - 0x12C];
    int unk_184;
    u8 pad188[0x834 - 0x188];
    int unk_834;
    u8 pad838[0x868 - 0x838];
    MpegAddStreamCallbackMpegFieldOutput *unk_868;
} MpegAddStreamCallbackMpegFieldState;
int ksnprintf(char *buf, int n, const char *fmt, ...);
void mpeg_convert_picture_boot();
void _cpr8();
typedef struct {
    u8 pad0[4];
    int unk_04;
    int unk_08;
    u8 padC[0xC0 - 0xC];
    int unk_C0;
    u8 padC4[0x128 - 0xC4];
    int unk_128;
    u8 pad12C[0x130 - 0x12C];
    int unk_130;
    u8 pad134[0x184 - 0x134];
    int unk_184;
    u8 pad188[0x1CC - 0x188];
    int unk_1CC;
    u8 pad1D0[0x1DC - 0x1D0];
    MpegField *unk_1DC;
    u8 pad1E0[0x1EC - 0x1E0];
    MpegField *unk_1EC;
} MpegFlushState;
void mpeg_output_field_pair(MpegAddStreamCallbackMpegFieldState *s, MpegField *a1, MpegField *a2, int n);
typedef struct {
    u64 buf;
    u64 pos;
    u32 unk_10;
    u8 *ptr;
    s32 bits;
    u8 *start;
    u8 *end;
} MpegAddStreamCallbackMpegPackBits;
typedef struct {
    u32 ext;
    u32 scr;
    u32 scr_hi;
    u32 sys;
} MpegAddStreamCallbackMpegPackHeader;

#include "cpu.h"
#include "structs/mpeg_types.h"

/* localdecomp:start func_00139A70 */

typedef struct {
    u8 pad0[0x60];
    MpegStreamHandler *tbl;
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
    MpegStreamHandler *callbacks;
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
                fallback_gp = callbacks[i].fallback_gp;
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
                    gp = CpuSwapGp(callbacks[i].fallback_gp);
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

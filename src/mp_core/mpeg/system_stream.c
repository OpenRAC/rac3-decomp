#include "common.h"
#include "cpu.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start mpeg_skip_system_header */
/* libmpeg: skip a PS system header (then its stream entries); 2.9-ee-991111 */
typedef struct {
    u64 buf;
    u64 pos;
    u32 base;
    u8 *ptr;
    s32 bits;
    u8 *start;
    u8 *end;
} MpegSystemBits;

/* skip_137450: Consume count bits from bs and refill lookahead across the ring boundary. */
static __inline__ void skip_137450(MpegSystemBits *bs, s32 count) {
    bs->buf <<= count;
    bs->bits -= count;
    while (bs->bits <= 56) {
        bs->buf |= (u64)*bs->ptr++ << (56 - bs->bits);
        if (bs->ptr >= bs->end) bs->ptr = bs->start;
        bs->bits += 8;
    }
    bs->pos += count;
}

/* show_137450: Return the next count bits without advancing bs. */
static __inline__ u32 show_137450(MpegSystemBits *bs, s32 count) {
    return bs->buf >> (64 - count);
}

/* mpeg_skip_system_header: Skip the fixed 96 bits and each 24-bit stream entry in bs. Return 1. */
s32 mpeg_skip_system_header(MpegSystemBits *bs) {
    skip_137450(bs, 56);
    skip_137450(bs, 40);
    while (show_137450(bs, 1) == 1) {
        skip_137450(bs, 24);
    }
    return 1;
}
/* localdecomp:end mpeg_skip_system_header */

/* localdecomp:start mpeg_read_pack_header */
typedef struct {
    u64 buf;
    u64 pos;
    u32 base;
    u8 *ptr;
    s32 bits;
    u8 *start;
    u8 *end;
} MpegPackBits;

typedef struct {
    u32 clockExtension;
    u32 scr;
    u32 scr_hi;
    u32 hasSystemHeader;
} MpegPackHeader;

extern s32 mpeg_skip_system_header_00144CA0(MpegPackBits *, MpegPackHeader *);

/* skip_137620: Consume count bits from bs and refill lookahead across the ring boundary. */
static __inline__ void skip_137620(MpegPackBits *bs, s32 count) {
    bs->buf <<= count;
    bs->bits -= count;
    while (bs->bits <= 56) {
        bs->buf |= (u64)*bs->ptr++ << (56 - bs->bits);
        if (bs->ptr >= bs->end) bs->ptr = bs->start;
        bs->bits += 8;
    }
    bs->pos += count;
}

/* getbits_137620: Consume and return count bits from bs. */
static __inline__ u32 getbits_137620(MpegPackBits *bs, s32 count) {
    u32 value = bs->buf >> (64 - count);
    skip_137620(bs, count);
    return value;
}

/* mpeg_read_pack_header: Collect the system clock from bs in header. Skip stuffing and any
 * following system header. Return 1. */
s32 mpeg_read_pack_header(MpegPackBits *bs, MpegPackHeader *header) {
    u32 clockHigh, clockMiddle, clockLow, stuffing, i;

    skip_137620(bs, 34);
    clockHigh = getbits_137620(bs, 3);
    skip_137620(bs, 1);
    clockMiddle = getbits_137620(bs, 15);
    skip_137620(bs, 1);
    clockLow = getbits_137620(bs, 15);
    skip_137620(bs, 1);
    header->clockExtension = getbits_137620(bs, 9);
    skip_137620(bs, 30);
    stuffing = getbits_137620(bs, 3);
    header->scr = (clockHigh << 30) | (clockMiddle << 15) | clockLow;
    header->scr_hi = clockHigh >> 2;
    for (i = 0; i < stuffing; i++) {
        skip_137620(bs, 8);
    }
    if ((s32)(bs->buf >> 32) == 0x1BB) {
        header->hasSystemHeader = 1;
        mpeg_skip_system_header_00144CA0(bs, header);
    } else {
        header->hasSystemHeader = 0;
    }
    return 1;
}
/* localdecomp:end mpeg_read_pack_header */

/* localdecomp:start mpeg_read_pes_header */
extern s32 mpeg_report_error();
/* MPEG-2 program stream: parse one PES packet header from the bit reader bs into out
   (Sony libmpeg, built with ee-gcc 2.9-ee-991111). */
typedef struct {
    unsigned long buf;   /* 0x00 */
    unsigned long pos;   /* 0x08: bit position */
    u8 *base;            /* 0x10 */
    u8 *ptr;             /* 0x14 */
    s32 validBits;             /* 0x18 */
    u8 *top;             /* 0x1C */
    u8 *end;             /* 0x20 */
    s32 size;            /* 0x24 */
} MpegPacketBits;

typedef struct {
    unsigned long id;    /* 0x00 */
    u32 len;             /* 0x08 */
    u32 scrambling;             /* 0x0C */
    unsigned long pts;   /* 0x10 */
    unsigned long dts;   /* 0x18 */
    u32 datapos;         /* 0x20 */
    s32 datalen;         /* 0x24 */
    u32 pktpos;          /* 0x28 */
} MpegPacket;

typedef struct { u8 bitCounts[16]; } MpegOptionalSizes;
extern const MpegOptionalSizes mpeg_optional_header_bits;
extern char mpeg_pack_extension_error[];

/* fill_137CC8: Read bytes from the ring into the 64-bit buffer in bs until fewer than eight
 * bits are free. */
static __inline__ void fill_137CC8(MpegPacketBits *bs) {
    while (bs->validBits < 57) {
        bs->buf |= (unsigned long)*bs->ptr++ << (56 - bs->validBits);
        if (bs->ptr >= bs->end) bs->ptr = bs->top;
        bs->validBits += 8;
    }
}

/* getbits_137CC8: Consume and return count bits from bs. */
static __inline__ u32 getbits_137CC8(MpegPacketBits *bs, s32 count) {
    u32 value;
    value = bs->buf >> (64 - count);
    bs->buf <<= count;
    bs->validBits -= count;
    fill_137CC8(bs);
    bs->pos += count;
    return value;
}

/* skipbits_137CC8: Discard count bits from bs and replenish lookahead. */
static __inline__ void skipbits_137CC8(MpegPacketBits *bs, s32 count) {
    bs->buf <<= count;
    bs->validBits -= count;
    fill_137CC8(bs);
    bs->pos += count;
}

/* seek_137CC8: Advance bs by bytes and rebuild lookahead at the new ring position. */
static __inline__ void seek_137CC8(MpegPacketBits *bs, s32 bytes) {
    bs->buf = 0;
    bs->validBits = 0;
    bs->pos += bytes * 8;
    bs->ptr = bs->base + (s32)(bs->pos >> 3);
    if (bs->ptr >= bs->end) bs->ptr -= bs->size;
    skipbits_137CC8(bs, 0);
}

/* mpeg_read_pes_header: Read a packet from bs into out and skip its payload. Return zero after
 * reporting an unsupported pack header to ctx or 1 otherwise. */
s32 mpeg_read_pes_header(void *ctx, MpegPacketBits *bs, MpegPacket *out) {
    MpegOptionalSizes sizes = mpeg_optional_header_bits;
    u32 value;
    u32 ptsdts, escr, flags, ext, headerLength;
    s32 start;
    s32 len;

    out->pktpos = bs->pos;
    skipbits_137CC8(bs, 24);
    out->id = (unsigned long)getbits_137CC8(bs, 8) << 32;
    value = getbits_137CC8(bs, 16);
    out->len = value;
    out->dts = -1;
    out->pts = -1;
    if (out->id != 0xBC00000000 && out->id != 0xBE00000000 && out->id != 0xBF00000000
        && out->id != 0xF000000000 && out->id != 0xF100000000 && out->id != 0xFF00000000
        && out->id != 0xF200000000 && out->id != 0xF800000000) {
        skipbits_137CC8(bs, 2);
        value = getbits_137CC8(bs, 2);
        out->scrambling = value;
        skipbits_137CC8(bs, 4);
        ptsdts = getbits_137CC8(bs, 2);
        escr = getbits_137CC8(bs, 1);
        flags = getbits_137CC8(bs, 4);
        ext = getbits_137CC8(bs, 1);
        headerLength = getbits_137CC8(bs, 8);
        start = bs->pos;
        if (ptsdts & 2) {
            u32 high, middle, low, lowWord;
            skipbits_137CC8(bs, 4);
            high = getbits_137CC8(bs, 3);
            skipbits_137CC8(bs, 1);
            middle = getbits_137CC8(bs, 15);
            skipbits_137CC8(bs, 1);
            low = getbits_137CC8(bs, 15);
            skipbits_137CC8(bs, 1);
            lowWord = (high << 30) | (middle << 15) | low;
            out->pts = (((unsigned long)(high >> 2)) << 32) | lowWord;
        }
        if (ptsdts == 3) {
            u32 high, middle, low, lowWord;
            skipbits_137CC8(bs, 4);
            high = getbits_137CC8(bs, 3);
            skipbits_137CC8(bs, 1);
            middle = getbits_137CC8(bs, 15);
            skipbits_137CC8(bs, 1);
            low = getbits_137CC8(bs, 15);
            skipbits_137CC8(bs, 1);
            lowWord = (high << 30) | (middle << 15) | low;
            out->dts = (((unsigned long)(high >> 2)) << 32) | lowWord;
        }
        if (escr == 1) {
            skipbits_137CC8(bs, 48);
        }
        if (flags) {
            s32 skip = sizes.bitCounts[flags];
            skipbits_137CC8(bs, skip);
        }
        if (ext == 1) {
            u32 priv, pack, seq, pstd, ext2;
            priv = getbits_137CC8(bs, 1);
            pack = getbits_137CC8(bs, 1);
            seq = getbits_137CC8(bs, 1);
            pstd = getbits_137CC8(bs, 1);
            skipbits_137CC8(bs, 3);
            ext2 = getbits_137CC8(bs, 1);
            if (priv == 1) {
                skipbits_137CC8(bs, 48);
                skipbits_137CC8(bs, 48);
                skipbits_137CC8(bs, 32);
            }
            if (pack == 1) {
                mpeg_report_error(ctx, mpeg_pack_extension_error);
                return 0;
            }
            if (seq == 1) {
                skipbits_137CC8(bs, 16);
            }
            if (pstd == 1) {
                skipbits_137CC8(bs, 16);
            }
            if (ext2 == 1) {
                u32 skip, i;
                skipbits_137CC8(bs, 1);
                skip = getbits_137CC8(bs, 7);
                for (i = 0; i < skip; i++) {
                    skipbits_137CC8(bs, 8);
                }
            }
        }
        {
            s32 stuffing = headerLength - (s32)((bs->pos - start) >> 3);
            if (stuffing) {
                seek_137CC8(bs, stuffing);
            }
        }
        len = out->len - headerLength - 3;
        out->datalen = len;
        out->datapos = bs->pos;
        /* Private stream IDs include the first four payload bytes. */
        if (out->id == 0xBD00000000) {
            out->id |= getbits_137CC8(bs, 32);
            len -= 4;
        }
        if (len) {
            seek_137CC8(bs, len);
        }
    } else if (out->id == 0xBC00000000 || out->id == 0xBF00000000 || out->id == 0xF000000000
               || out->id == 0xF100000000 || out->id == 0xFF00000000 || out->id == 0xF200000000
               || out->id == 0xF800000000) {
        s32 skip = out->len;
        if (out->id == 0xBF00000000) {
            out->id |= getbits_137CC8(bs, 32);
            skip -= 4;
        }
        if (skip) {
            seek_137CC8(bs, skip);
        }
    } else if (out->id == 0xBE00000000) {
        s32 skip = out->len;
        if (skip) {
            seek_137CC8(bs, skip);
        }
    }
    return 1;
}
/* localdecomp:end mpeg_read_pes_header */

/* localdecomp:start mpeg_demux_pss_ring */
#include "cpu.h"
/* libmpeg sceMpegDemuxPssRing, the newer version (ee-gcc 2.9-ee-991111): the sysbit reader helpers
 * are inlined and every callback runs with the $gp its owner registered (sceMpegAddStrCallback,
 * func_00139E50, stores it). Shape of the older version as the RAC1 NTSC decomp, Lombyte (GPL-3.0),
 * has it: src/sdk/mpeg/api/sce_mpeg_demux_pss_ring.c; the bit reader as func_00145348's helpers. */
typedef struct {
    u64 id;
    u64 mask;
    s32 (*func)(void *mp, void *cbstr, s32 data);
    s32 data;
    void *gp;
    u32 pad;
} MpegStreamHandler;

typedef struct {
    u8 pad0[0x60];
    MpegStreamHandler *tbl;
    s32 handlerCount;
} MpegDemuxState;

typedef struct {
    u8 pad0[0x40];
    MpegDemuxState *sys;
} MpegHandle;

typedef struct {
    u64 buf;   /* 0x00 */
    u64 pos;   /* 0x08: bit position */
    u8 *base;  /* 0x10 */
    u8 *ptr;   /* 0x14 */
    s32 validBits;   /* 0x18 */
    u8 *top;   /* 0x1C */
    u8 *end;   /* 0x20 */
    s32 size;  /* 0x24 */
} MpegDemuxBits;

typedef struct {
    u64 id;       /* 0x00 */
    u32 len;      /* 0x08 */
    u32 scrambling;      /* 0x0C */
    u64 pts;      /* 0x10 */
    u64 dts;      /* 0x18 */
    s32 datapos;  /* 0x20 */
    s32 datalen;  /* 0x24 */
    s32 pktpos;   /* 0x28 */
    s32 pad2C;
} MpegDemuxPacket;

typedef struct {
    s32 pack[6];
    MpegDemuxPacket pes;
} MpegPack;

typedef struct {
    s32 type;
    u8 *header;
    u8 *data;
    s32 len;
    u64 pts;
    u64 dts;
} MpegStreamEvent;

extern s32 mpeg_read_pack_header(MpegPackBits *, MpegPackHeader *);
extern s32 mpeg_read_pes_header(void *, MpegPacketBits *, MpegPacket *);

/* fill_139A70: Refill the 64-bit buffer in bs one byte at a time from the ring, as in
 * func_00145348. */
static __inline__ void fill_139A70(MpegDemuxBits *bs) {
    while (bs->validBits < 57) {
        bs->buf |= (u64)*bs->ptr++ << (56 - bs->validBits);
        if (bs->ptr >= bs->end) bs->ptr = bs->top;
        bs->validBits += 8;
    }
}

/* init_139A70: Prime bs at start in the ring of bufsize bytes beginning at bufstart. */
static __inline__ void init_139A70(MpegDemuxBits *bs, u8 *start, u8 *bufstart, s32 bufsize) {
    bs->size = bufsize;
    bs->base = start;
    bs->ptr = start;
    bs->pos = 0;
    bs->top = bufstart;
    bs->end = bufstart + bufsize;
    bs->buf = 0;
    bs->validBits = 0;
    fill_139A70(bs);
    bs->pos = 0;
}

/* show_139A70: Return count lookahead bits without advancing bs. */
static __inline__ u32 show_139A70(MpegDemuxBits *bs, s32 count) {
    return bs->buf >> (64 - count);
}

/* pointer_139A70: Return the wrapped address for bitPosition in bs. */
static __inline__ u8 *pointer_139A70(MpegDemuxBits *bs, s32 bitPosition) {
    u8 *address = bs->base + (bitPosition >> 3);
    if (address >= bs->end) address -= bs->size;
    return address;
}

/* mpeg_demux_pss_ring: Dispatch complete packets from start to registered streams on mp. Limit
 * reads to available_bytes in the ring at bufstart of length bufsize. Return bytes accepted by
 * callbacks. */
s32 mpeg_demux_pss_ring(MpegHandle *mp, u8 *start, s32 available_bytes, u8 *bufstart, s32 bufsize) {
    MpegDemuxBits bs;
    MpegPack hdr;
    MpegDemuxBits *bitstream;
    MpegPack *pss_header;
    MpegStreamEvent cb;
    s32 (*fallback)(void *, void *, s32) = 0;
    s32 fallbackData = 0;
    MpegStreamHandler *tbl;
    s32 consumed_bytes;
    void *fallbackGp;
    s32 i;
    s32 keepReading;
    MpegDemuxState *sys;

    /* Retail stores consumed_bytes and fallbackGp among the initial reader stores.
     * sched1 pairs constant loads and stores in source order. Initialize consumed_bytes
     * before reader setup so the store stays ahead of the refill loop. */
    keepReading = 1;
    consumed_bytes = 0;
    pss_header = &hdr;
    fallbackGp = 0;
    sys = mp->sys;
    tbl = sys->tbl;
    init_139A70(&bs, start, bufstart, bufsize);
    bitstream = &bs;
    i = 0;
    /* Testing handlerCount against zero lets combine keep the REG_EQUAL note on i = 0.
     * Then local-alloc doubles i's live length and global-alloc gives pss_header $s2
     * before i, as in retail. */
    if (sys->handlerCount > 0) {
        do {
            /* Save the wildcard handler for packets with no explicit match. */
            if (tbl[i].id == 0xBDFF000000ULL) {
                fallback = tbl[i].func;
                fallbackData = tbl[i].data;
                fallbackGp = tbl[i].gp;
            }
            if (fallback != 0) {
                break;
            }
            i++;
        } while (i < sys->handlerCount);
    }
    for (;;) {
        if (show_139A70(bitstream, 32) == 0x1BA) {
            mpeg_read_pack_header(bitstream, pss_header);
        }
        while (show_139A70(bitstream, 24) == 1 && show_139A70(bitstream, 32) != 0x1BA &&
               show_139A70(bitstream, 32) != 0x1B9 && (s32)bitstream->pos < available_bytes * 8 && keepReading) {
            mpeg_read_pes_header(sys, bitstream, &pss_header->pes);
            if ((s32)bitstream->pos > available_bytes * 8) {
                continue;
            }
            for (i = 0; i < sys->handlerCount; i++) {
                if (tbl[i].id == (pss_header->pes.id & tbl[i].mask)) {
                    /* headerpos local to each block: one function-wide pseudo would be a global
                     * allocno preferring $v1, and the header pointer would follow it ($a0 in retail). */
                    void *gp;
                    s32 headerpos = pss_header->pes.pktpos;
                    cb.type = 6;
                    cb.header = pointer_139A70(bitstream, headerpos);
                    cb.data = pointer_139A70(bitstream, pss_header->pes.datapos);
                    cb.len = pss_header->pes.datalen;
                    cb.pts = pss_header->pes.pts;
                    cb.dts = pss_header->pes.dts;
                    gp = CpuSwapGp(tbl[i].gp);
                    keepReading = tbl[i].func(mp, &cb, tbl[i].data);
                    CpuSwapGp(gp);
                    break;
                }
            }
            if (i == sys->handlerCount && fallback != 0) {
                void *gp;
                s32 headerpos = pss_header->pes.pktpos;
                cb.type = 6;
                cb.header = pointer_139A70(bitstream, headerpos);
                cb.data = pointer_139A70(bitstream, pss_header->pes.datapos);
                cb.len = pss_header->pes.datalen;
                cb.pts = pss_header->pes.pts;
                cb.dts = pss_header->pes.dts;
                gp = CpuSwapGp(fallbackGp);
                keepReading = fallback(mp, &cb, fallbackData);
                CpuSwapGp(gp);
            }
            if (keepReading) {
                consumed_bytes = bitstream->pos >> 3;
            }
        }
        if ((s32)bitstream->pos > available_bytes * 8 || show_139A70(bitstream, 32) != 0x1BA) {
            break;
        }
    }
    return consumed_bytes;
}
/* localdecomp:end mpeg_demux_pss_ring */

typedef struct { u64 key; u64 mask; s32 handler; s32 argument; void *gp; u32 pad; } CallbackRecord;
typedef struct { u8 pad[0x60]; CallbackRecord *records; s32 count; } CallbackState;
typedef struct { u8 pad[0x40]; CallbackState *state; } CallbackOwner;
typedef struct { u64 key; u64 mask; } CallbackDescriptor;
extern CallbackDescriptor mpeg_stream_descriptors[];
/* callback_key: Return a stream key combining type and data according to its mask, or zero for
 * an unknown format. */
static __inline__ u64 callback_key(s32 type, s32 data) {
    u64 key = 0;
    s32 shift = 0;
    if ((u32)type < 10) {
        switch (mpeg_stream_descriptors[type].mask) {
        case 0xFFFFFFFFFFULL: shift = 0; break;
        case 0xFFFF000000ULL: shift = 24; break;
        case 0xFF00000000ULL: shift = 32; break;
        default: return 0;
        }
        key = mpeg_stream_descriptors[type].key | ((u64)data << shift);
    }
    return key;
}

/* localdecomp:start mpeg_set_stream_handler */
/* mpeg_set_stream_handler: Register handler and argument under type and data on owner. Return
 * the previous handler or zero. */
s32 mpeg_set_stream_handler(CallbackOwner *owner, s32 type, s32 data, s32 handler, s32 argument) {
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
        records[i].mask = mpeg_stream_descriptors[type].mask;
        records[i].gp = CpuGetGp();
        /* The count increases even on replacement. */
        state->count++;
    }
    return previous;
}
/* localdecomp:end mpeg_set_stream_handler */

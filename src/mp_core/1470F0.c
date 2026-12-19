#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_001470F0 */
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
} StrCb_139A70;

typedef struct {
    u8 pad0[0x60];
    StrCb_139A70 *tbl;
    s32 n;
} MpegSys_139A70;

typedef struct {
    u8 pad0[0x40];
    MpegSys_139A70 *sys;
} Mpeg_139A70;

typedef struct {
    u64 buf;   /* 0x00 */
    u64 pos;   /* 0x08: bit position */
    u8 *base;  /* 0x10 */
    u8 *ptr;   /* 0x14 */
    s32 cnt;   /* 0x18 */
    u8 *top;   /* 0x1C */
    u8 *end;   /* 0x20 */
    s32 size;  /* 0x24 */
} BS_139A70;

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
} PES_139A70;

typedef struct {
    s32 pack[6];
    PES_139A70 pes;
} PSS_139A70;

typedef struct {
    s32 type;
    u8 *header;
    u8 *data;
    s32 len;
    u64 pts;
    u64 dts;
} CbStr_139A70;

extern s32 func_00144CA0(BS_139A70 *bs, PSS_139A70 *hdr);
extern s32 func_00145348(MpegSys_139A70 *sys, BS_139A70 *bs, PES_139A70 *out);

/* Refill the 64-bit bit buffer a byte at a time from the ring buffer (func_00145348's fill). */
static __inline__ void fill_139A70(BS_139A70 *bs) {
    while (bs->cnt < 57) {
        bs->buf |= (u64)*bs->ptr++ << (56 - bs->cnt);
        if (bs->ptr >= bs->end) bs->ptr = bs->top;
        bs->cnt += 8;
    }
}

static __inline__ void init_139A70(BS_139A70 *bs, u8 *start, u8 *bufstart, s32 bufsize) {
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

static __inline__ u32 show_139A70(BS_139A70 *bs, s32 n) {
    return bs->buf >> (64 - n);
}

static __inline__ u8 *pointer_139A70(BS_139A70 *bs, s32 pos) {
    u8 *p = bs->base + (pos >> 3);
    if (p >= bs->end) p -= bs->size;
    return p;
}

s32 func_001470F0(Mpeg_139A70 *mp, u8 *start, s32 available_bytes, u8 *bufstart, s32 bufsize) {
    BS_139A70 bs;
    PSS_139A70 hdr;
    BS_139A70 *bitstream;
    PSS_139A70 *pss_header;
    CbStr_139A70 cb;
    s32 (*cbfunc)(void *, void *, s32) = 0;
    s32 cbdata = 0;
    StrCb_139A70 *tbl;
    s32 consumed_bytes;
    void *cbgp;
    s32 i;
    s32 cont;
    MpegSys_139A70 *sys;

    /* Retail stores consumed_bytes and cbgp in the first block, between the reader setup's stores
     * (sched1 pairs each constant set with a store, in source order); consumed_bytes before the
     * setup, as its refill loop would otherwise put the store after the loop. */
    cont = 1;
    consumed_bytes = 0;
    pss_header = &hdr;
    cbgp = 0;
    sys = mp->sys;
    tbl = sys->tbl;
    init_139A70(&bs, start, bufstart, bufsize);
    bitstream = &bs;
    i = 0;
    /* sys->n > 0 rather than i < sys->n: combine then leaves i = 0 with its REG_EQUAL note, local-alloc
     * doubles i's live length, and global-alloc gives pss_header $s2 before i, as retail. */
    if (sys->n > 0) {
        do {
            if (tbl[i].id == 0xBDFF000000ULL) {
                cbfunc = tbl[i].func;
                cbdata = tbl[i].data;
                cbgp = tbl[i].gp;
            }
            if (cbfunc != 0) {
                break;
            }
            i++;
        } while (i < sys->n);
    }
    for (;;) {
        if (show_139A70(bitstream, 32) == 0x1BA) {
            func_00144CA0(bitstream, pss_header);
        }
        while (show_139A70(bitstream, 24) == 1 && show_139A70(bitstream, 32) != 0x1BA &&
               show_139A70(bitstream, 32) != 0x1B9 && (s32)bitstream->pos < available_bytes * 8 && cont) {
            func_00145348(sys, bitstream, &pss_header->pes);
            if ((s32)bitstream->pos > available_bytes * 8) {
                continue;
            }
            for (i = 0; i < sys->n; i++) {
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
                    cont = tbl[i].func(mp, &cb, tbl[i].data);
                    CpuSwapGp(gp);
                    break;
                }
            }
            if (i == sys->n && cbfunc != 0) {
                void *gp;
                s32 headerpos = pss_header->pes.pktpos;
                cb.type = 6;
                cb.header = pointer_139A70(bitstream, headerpos);
                cb.data = pointer_139A70(bitstream, pss_header->pes.datapos);
                cb.len = pss_header->pes.datalen;
                cb.pts = pss_header->pes.pts;
                cb.dts = pss_header->pes.dts;
                gp = CpuSwapGp(cbgp);
                cont = cbfunc(mp, &cb, cbdata);
                CpuSwapGp(gp);
            }
            if (cont) {
                consumed_bytes = bitstream->pos >> 3;
            }
        }
        if ((s32)bitstream->pos > available_bytes * 8 || show_139A70(bitstream, 32) != 0x1BA) {
            break;
        }
    }
    return consumed_bytes;
}
/* localdecomp:end func_001470F0 */

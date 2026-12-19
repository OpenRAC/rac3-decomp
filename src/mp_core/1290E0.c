#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_001290E0 */
typedef struct {
    u32 psize : 8;
    u32 dsize : 24;
    void *dest;
    s32 cid;
    u32 opt;
} Hdr_121C38;

typedef struct {
    u32 src;
    u32 dest;
    s32 size;
    s32 attr;
} Dma_121C38;

extern void *D_001C3860;
extern void func_001293E0(void *, s32);
extern s32 func_00126630(Dma_121C38 *, s32);
extern s32 func_00126620(Dma_121C38 *, s32);

s32 func_001290E0(s32 cid, s32 mode, Hdr_121C38 *pkt, s32 pktsize, s32 src, s32 dest, s32 size)
{
    Dma_121C38 dmat[2];
    s32 n;

    if ((u32)(pktsize - 16) > 0x60) {
        return 0;
    }
    n = 0;
    if (size > 0) {
        n = 1;
        dmat[0].src = (u32)src;
        dmat[0].dest = (u32)dest;
        dmat[0].size = size;
        dmat[0].attr = 0;
        pkt->dest = (void *)dest;
        pkt->dsize = size;
        if (mode & 4) {
            func_001293E0((void *)src, size);
        }
    } else {
        pkt->dsize = 0;
        pkt->dest = 0;
    }
    dmat[n].src = (u32)pkt;
    dmat[n].dest = (u32)D_001C3860;
    dmat[n].size = pktsize;
    pkt->cid = cid;
    pkt->psize = pktsize;
    dmat[n].attr = 0x44;
    n++;
    func_001293E0(pkt, pktsize);
    if (mode & 1) {
        return func_00126630(dmat, n);
    }
    return func_00126620(dmat, n);
}
/* localdecomp:end func_001290E0 */

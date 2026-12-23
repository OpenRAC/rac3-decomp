#include "common.h"

/* localdecomp:start func_L39_005F40B8 */
extern s32 D_00240248[10] __attribute__((section(".sdata")));
extern void func_00129490(s32);
extern s32 func_00129C38(void *, s32, s32);
extern s32 func_0012A018(void *);
extern s32 func_00129E18(void *, s32, s32, s32, s32, void *, s32, s32, s32);

/* Binds the front end's RPC client to IOP server 0x11, retrying until the server answers, then
   calls its function 2. */
void func_L39_005F40B8(void) {
    s32 result[4];
    s32 i;

    func_00129490(0);
    while (1) {
        if (func_00129C38(D_00240248, 0x11, 1) < 0) {
            while (1) {
            }
        }
        while (func_0012A018(D_00240248) != 0) {
        }
        if (D_00240248[9] != 0) {
            break;
        }
        i = 0xFFFF;
        while (--i != -1) {
        }
    }
    func_00129E18(D_00240248, 2, 0, 0, 0, result, 0x10, 0, 0);
}
/* localdecomp:end func_L39_005F40B8 */

/* localdecomp:start func_L39_005F4188 */
typedef struct {
    int start;       
    int end;         
    int pad[10];     
    int cursor;      
    int count;       
} LevelQueue5a29d35d;
extern LevelQueue5a29d35d D_00240240 __attribute__((section(".sdata")));
extern char D_L39_002B9220[];
extern int func_00126620(int *dma, int flag);

/* from rac2-decomp's func_002EED58, renamed */
/* Queues a DMA transfer of p1 quadwords from EE memory into the IOP transfer arena, reserving p2
   quadwords there. Returns the entry's index, -1 if the arena is full, or -2 if 64 entries are
   used. */
int func_L39_005F4188(int source, int transfer_qwords, int reserved_qwords, int tag)
{
    int dma[4];
    int count, index;
    if (D_00240240.end - (D_00240240.cursor - D_00240240.start) < reserved_qwords * 16)
        return -1;
    if (D_00240240.count == 64)
        return -2;
    dma[0] = source;
    dma[1] = D_00240240.cursor;
    dma[2] = transfer_qwords * 16;
    dma[3] = 0;
    func_00126620(dma, 1);
    count = D_00240240.count;
    index = count;
    count = count + 1;
    D_00240240.count = count;
    *(int *)(D_L39_002B9220 + index * 16) = D_00240240.cursor;
    *(int *)(D_L39_002B9220 + index * 16 + 4) = reserved_qwords;
    *(int *)(D_L39_002B9220 + index * 16 + 8) = tag;
    D_00240240.cursor = D_00240240.cursor + reserved_qwords * 16;
    return index;
}
/* localdecomp:end func_L39_005F4188 */

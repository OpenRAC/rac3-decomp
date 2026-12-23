#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
/* --- end of declarations from other files --- */

/* declarations carried from the file this was cut from */
extern void func_003CE250(void);


typedef struct Config_003C8CE0 {
    unsigned char padding[0xC];
    short count;
    unsigned char padding2[2];
    unsigned char *buffer;
} Config_003C8CE0;
extern int D_001DA050;
extern Config_003C8CE0 *D_001DA5F0_003CE250;
extern int D_001DA600;
extern int D_001D4BB4;
extern int D_001D4BB0;
extern int D_001D9BFC;
/* localdecomp:start func_003CE250 */
/* Begins sky drawing: reserves a quadword at the DMA write position (remembered in D_001DA600)
   and clears the first 8 bytes of each of the sky's 16-byte entries. */
void func_003CE250(void) {
    s32 i;
    s32 dma_ptr = D_001DA050;
    Config_003C8CE0 *sky = D_001DA5F0_003CE250;
    D_001DA600 = dma_ptr;
    dma_ptr += 0x10;
    D_001DA050 = dma_ptr;
    D_001D4BB0 = D_001D4BB4;
    D_001D9BFC = 0;
    for (i = 0; i < sky->count; i++) {
        *(unsigned long *)(sky->buffer + i * 16) = 0;
    }
}
/* localdecomp:end func_003CE250 */

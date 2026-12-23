#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
extern void func_003CE608(void);
/* --- end of declarations from other files --- */

/* declarations of 3CE2E8.c's earlier functions (tools/port_from_us.py) */
typedef struct { u8 pad[0x20]; s16 *arr[1]; } S_3C8B28;
extern S_3C8B28 *D_001DA5F0_003CE450;
extern s32 D_001DA610[2];
extern void func_0038D728(void *, void *);
extern s32 func_003CE450(s32, s32);
void func_003CE798_003CE568(s32);
extern s32 D_001D9D00;
extern void *D_001DA5F0_003CE568;
extern s32 D_001DA650;

/* localdecomp:start func_003CE608 */
typedef struct Config_003C8CE0 {
    unsigned char padding[0xC];
    short count;
    unsigned char padding2[2];
    unsigned char *buffer;
} Config_003C8CE0;

extern int D_001DA050;
extern Config_003C8CE0 *D_001DA5F0_003CE608;
extern int D_001DA600;
extern int D_001D4BB4;
extern int D_001D4BB0;
extern int D_001D9BFC;
__asm__(".extern D_001D9BFC, 4");

/* Starts that pass: reserves a slot in the DMA chain, switches D_001D4BB0 to D_001D4BB4 and
   clears the first 8 bytes of each 16-byte record in the buffer of D_001DA5F0. */
void func_003CE608(void) {
    register int value __asm__("$2");
    register int index __asm__("$5");
    register Config_003C8CE0 *config __asm__("$6");
    register int address __asm__("$3");
    register int count __asm__("$4");

    value = D_001DA050;
    index = 0;
    config = D_001DA5F0_003CE608;
    D_001DA600 = value;
    address = D_001D4BB4;
    value += 0x10;
    count = config->count;
    D_001DA050 = value;
    D_001D4BB0 = address;
    D_001D9BFC = 0;
    if (count > 0) {
        do {
            value = (int)config->buffer;
            address = index * 0x10;
            index++;
            address += value;
            __asm__ volatile("" : "+r"(address));
            *(unsigned long *)address = 0;
            value = config->count;
        } while (index < value);
    }
}
/* localdecomp:end func_003CE608 */

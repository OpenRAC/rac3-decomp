#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*D_002405E8[16])(void *, s32, s32, void *);
extern void (*D_00246F00[])(s32);
extern void (*D_00247100[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_00292F80 */
typedef struct Config_003C8CE0 {
    unsigned char padding[0xC];
    short count;
    unsigned char padding2[2];
    unsigned char *buffer;
} Config_003C8CE0;
extern int D_002446A8;
extern Config_003C8CE0 *D_00244560_00292F80;
extern int D_00244570;
extern int D_002402F4;
extern int D_002402F0;
extern int D_002441BC;
void func_00292F80(void) {
    s32 i;
    s32 v = D_002446A8;
    Config_003C8CE0 *c = D_00244560_00292F80;
    D_00244570 = v;
    v += 0x10;
    D_002446A8 = v;
    D_002402F0 = D_002402F4;
    D_002441BC = 0;
    for (i = 0; i < c->count; i++) {
        *(unsigned long *)(c->buffer + i * 16) = 0;
    }
}
/* localdecomp:end func_00292F80 */

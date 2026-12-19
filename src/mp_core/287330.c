#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*D_002405E8[16])(void *, s32, s32, void *);
extern void (*D_00246F00[])(s32);
extern void (*D_00247100[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_00287330 */
extern void func_00287010(s32, s32, void *, s32);
extern int D_00244840;
extern int D_00244844;
extern unsigned char D_00257D90[];
extern short D_00257BB0[];
extern char *D_00257340_00287330[];
extern int D_0025A430[];
extern void func_0029A6E0(int, int);

void func_00287330(char *object, s32 a, void *b, s32 id)
{
    if (object == 0) {
        func_0029A6E0(id, 1);
        D_00257D90[id] = *(unsigned char *)&D_00244844;
        D_00244844 = D_00244844 + 1;
    } else {
        D_00257BB0[D_00244840] = id;
        D_00257D90[id] = *(unsigned char *)&D_00244840;
        D_00257340_00287330[D_00244840] = object;
        D_0025A430[D_00244840] = (unsigned char)object[0x2D] << 10;
        if ((unsigned char)object[0x2D] == 255)
            D_0025A430[D_00244840] = 0x100000;
        func_00287010((s32)object, a, b, id);
        func_0029A6E0(id, 0);
        ++D_00244840;
    }
}
/* localdecomp:end func_00287330 */

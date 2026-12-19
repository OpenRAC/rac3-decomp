#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*D_002405E8[16])(void *, s32, s32, void *);
extern void (*D_00246F00[])(s32);
extern void (*D_00247100[])(s32);
extern void func_0029A6E0(int, int);
/* --- end of declarations from other files --- */

/* localdecomp:start func_0029A6E0 */
typedef struct { u8 p[0x24]; } T36_3C79F0;
typedef struct { s32 k; s32 f4; T36_3C79F0 *f8; } E12_3C79F0;
extern E12_3C79F0 D_0027AF80[];
extern T36_3C79F0 D_0027AF8C[];
extern s32 D_00244840;
extern s32 D_00244844;
extern s32 D_00259D90[];
extern u8 D_00259F90[];
extern s32 D_00257700[];
extern u8 D_00257AC0[];
void func_0029A6E0(s32 key, s32 flag) {
    s32 i = 0;
    while (D_0027AF80[i].k != -1 && D_0027AF80[i].k != key) i++;
    if (flag) {
        D_00259D90[D_00244844] = D_0027AF80[i].f4;
        D_00259F90[D_00244844] = D_0027AF80[i].f8 - D_0027AF8C;
    } else {
        D_00257700[D_00244840] = D_0027AF80[i].f4;
        D_00257AC0[D_00244840] = D_0027AF80[i].f8 - D_0027AF8C;
    }
}
/* localdecomp:end func_0029A6E0 */

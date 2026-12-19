#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*D_002405E8[16])(void *, s32, s32, void *);
extern void (*D_00246F00[])(s32);
extern void (*D_00247100[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_00280B18 */
extern void func_00280D98(s32);
__asm__(".extern D_00241CE4, 4");
__asm__(".extern D_00241CE8, 4");
__asm__(".extern D_00241CEC, 4");
__asm__(".extern D_00241CE0, 4");
__asm__(".extern D_00241470, 4");
typedef struct { s16 x; s16 y; } P_3896E8;
typedef struct {
    u8 n0; u8 n1; u8 p2[0x2E];
    u8 k30[0x10];
    u8 k40[0x10];
    P_3896E8 pt[0x10];
    s32 o90[0x10];
    s32 oD0[0x10];
} T_3896E8;
extern T_3896E8 *D_00241458_00280B18[2];
extern s32 D_00244188_00280B18;
extern s32 D_00241CE4;
extern u8 *D_00241CE8;
extern u8 *D_00241CEC;
extern s32 D_00241CE0;
extern s32 D_00241470;
extern s32 D_00279DE0_00280B18[][16];
extern s32 D_00279D60_00280B18[][16];
extern s32 func_0027EA10(s32 a, s32 b);
extern s32 func_0027E8D8(s32, s32, s32, s32);
void func_00280B18(void) {
    s32 i, j;
    s32 o = D_00241CE4;
    s32 v = D_00244188_00280B18;
    if (o == v && D_00241CE8 && D_00241CEC && D_00241CE0 == 0) return;
    D_00241CE4 = v;
    D_00241CE0 = 0;
    for (i = 0; i < 2; i++) {
        for (j = 0; j < D_00241458_00280B18[i]->n0; j++) {
            D_00279DE0_00280B18[i][j] = func_0027EA10((s32)D_00241458_00280B18[i] + D_00241458_00280B18[i]->o90[j],
                (D_00241458_00280B18[i]->k30[j] == 0x14) ? 0x14 : 0x13);
        }
        for (j = 0; j < D_00241458_00280B18[i]->n1; j++) {
            D_00279D60_00280B18[i][j] = func_0027E8D8((s32)D_00241458_00280B18[i] + D_00241458_00280B18[i]->oD0[j],
                D_00241458_00280B18[i]->pt[j].x, D_00241458_00280B18[i]->pt[j].y,
                (D_00241458_00280B18[i]->k40[j] == 0x14) ? 0x14 : 0x13);
        }
    }
    func_00280D98(D_00241470);
}
/* localdecomp:end func_00280B18 */

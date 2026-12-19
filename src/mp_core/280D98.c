#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*D_002405E8[16])(void *, s32, s32, void *);
extern void func_00280D98(s32);
extern void (*D_00246F00[])(s32);
extern void (*D_00247100[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_00280D98 */
extern u8 *D_00241CE8;
extern u8 *D_00241CEC;
extern s32 D_00241470;
extern s32 D_00241448;
extern s32 D_0024144C_00280D98;
extern s32 D_00241450;
extern u8 D_00279D60[];
extern u8 D_00279DE0[];
__asm__(".extern D_00241CE8, 4");
__asm__(".extern D_00241CEC, 4");
__asm__(".extern D_00241470, 4");
extern s32 D_00241458_00280D98[2];
extern s32 D_00241460_00280D98[2];
extern s32 D_00241468_00280D98[2];
void func_00280D98(s32 index) {
    D_00241470 = index;
    D_00241448 = D_00241458_00280D98[index];
    D_0024144C_00280D98 = D_00241460_00280D98[index];
    D_00241450 = D_00241468_00280D98[index];
    D_00241CE8 = D_00279D60 + index * 64;
    D_00241CEC = D_00279DE0 + index * 64;
}
/* localdecomp:end func_00280D98 */
TEXT_PADDING(2);

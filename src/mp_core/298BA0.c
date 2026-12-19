#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*D_002405E8[16])(void *, s32, s32, void *);
extern void (*D_00246F00[])(s32);
extern void (*D_00247100[])(s32);
extern void func_00298C78(void);
extern void func_00298BA0(s32, s32, s32, s32, s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_00298BA0 */
extern u8 D_001FE020[];
extern s32 D_00244688;
extern s32 D_0024468C;
extern s32 D_00244690;
extern s32 D_00244694;
extern s32 D_00244698;
extern s32 D_0024469C;
extern s16 D_002256A8[];
extern s32 func_00194BC8();
extern void func_001264E0();
extern void func_00294380();
extern void func_0028CE58();
extern void func_0027EC18();
extern void func_0028C1C0(void);
void func_00298BA0(s32 a, s32 b, s32 c, s32 d, s32 e) {
    D_001FE020[0x43] |= 8;
    func_00194BC8(2, 0, 0, 0, 0);
    func_001264E0(0);
    func_00294380();
    func_0028CE58();
    D_00244688 = a;
    D_0024469C = D_002256A8[0];
    D_0024468C = b;
    D_00244690 = c;
    D_00244694 = d;
    D_00244698 = e;
    func_0027EC18(4);
    func_0028C1C0();
}
/* localdecomp:end func_00298BA0 */

/* localdecomp:start func_00298C78 */
extern s32 D_00240468;
extern void *D_0024469C_00298C78;
extern u8 D_001FE020[];
extern void (*D_00241DA4)(s32);
extern s32 D_00247360[];
extern s32 D_00241D60;
extern s32 D_00241DA8;
extern void func_0027EC18(s32);
extern void func_0028CB78(void *, s32, s32);
extern void func_0028CF30(void);
extern void func_00298F08(void);
void func_00298C78(void) {
    if (D_00240468 == 0) { D_00240468 = 1; }
    func_0027EC18(4);
    func_0028CB78(D_0024469C_00298C78, 1, 0x400);
    func_0028CF30();
    D_001FE020[0x43] |= 0x10;
    func_00298F08();
    if (D_00241DA4 != 0 && D_00247360[0] == 0 && D_00241D60 != 2 && D_00241D60 != 1) {
        D_00241DA4(D_00241DA8);
        D_00241DA4 = 0;
        D_00241DA8 = 0;
    }
}
/* localdecomp:end func_00298C78 */

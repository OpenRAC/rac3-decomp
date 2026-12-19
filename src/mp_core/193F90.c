#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_00193F90(s32, s32, void *);
/* --- end of declarations from other files --- */

/* localdecomp:start func_00193F90 */
extern s32 D_00240BF8;
extern s32 *D_00240BA0[2];
typedef struct { s32 a, b; } S_1D4900;
extern S_1D4900 D_00240040;
extern void func_0011E718();
extern s32 *D_00240B80;
__asm__(".extern D_00240BC4, 4");
__asm__(".extern D_00240BF8, 4");
__asm__(".extern D_00240BC0, 4");
__asm__(".extern D_00240BA0, 8");
__asm__(".extern D_001D4DC8, 8");
__asm__(".extern D_001D4DD0, 8");
__asm__(".extern D_00240B80, 4");
extern s32 D_00240BC4;
extern s32 D_00240BC0;
extern s32 D_00240080[2];
extern u8 D_001EBF80[];
extern u8 D_001EBF8C[];
extern char D_001C2A20[];
extern char D_00240C78[];
extern s32 func_0012A018();
extern s32 func_00129E18();
extern s32 func_00193590(void);
extern void func_001264E0(s32);
extern void func_0011D380(void *, void *, s32);
extern s32 func_00193788(void);
extern void func_00194550(void);
s32 func_00193F90(s32 cmd, s32 len, void *data) {
    s32 i;
    s32 r;

    if (cmd != 0x68) {
        for (i = 0; i < len; i++) D_001EBF80[i] = ((u8 *)data)[i];
    } else {
        if ((u32)(((s32 *)data)[2] + 0xC) > 0x200) {
            func_0011E718(D_001C2A20);
            for (;;) ;
        }
        for (i = 0; i < 0xC; i++) D_001EBF80[i] = ((u8 *)data)[i];
        func_0011D380(D_001EBF8C, ((void **)data)[3], ((s32 *)data)[2]);
    }
    while (D_00240B80 != 0) {
        func_00193590();
        func_001264E0(0);
    }
    func_00193820(D_00240080, 1);
    while (func_0012A018(&D_00240040) != 0) {
        if (D_00240BF8 == 0) func_0011E718(D_00240C78);
        func_00193590();
        func_001264E0(0);
    }
    if (len != 0) {
        func_00129E18(&D_00240040, cmd, 1, D_001EBF80, len, D_00240080, 0xC, 0, 0);
    } else {
        func_00129E18(&D_00240040, cmd, 1, 0, 0, D_00240080, 0xC, 0, 0);
    }
    do {} while (func_00193788() == 0);
    r = D_00240080[1];
    if (*D_00240BA0[D_00240BC0] != 0 && D_00240BC4 == 0) func_00194550();
    return r;
}
/* localdecomp:end func_00193F90 */

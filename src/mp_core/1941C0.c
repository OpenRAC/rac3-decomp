#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_001941C0(s32, s32, void *, s32, long);
/* --- end of declarations from other files --- */

/* localdecomp:start func_001941C0 */
extern void func_001264E0(s32);
typedef struct { s32 a; s32 pad; long b; } E_13C578;
extern s32 D_00240BF8;
extern s32 *D_00240BA0[2];
extern s32 D_00240BA8[2];
extern E_13C578 *D_00240BB0[2];
typedef struct { s32 a, b; } S_1D4900;
extern S_1D4900 D_00240040;
extern void func_0011E718();
extern s32 *D_00240B80;
extern s32 D_00240BC0;
extern s32 D_00240BC4;
extern s32 func_0012A018(void *);
extern char D_00240C78[];
extern s32 func_00129E18();
extern s32 func_00193590(void);
extern s32 func_0012A018();
extern s32 D_00240080[2];
extern void func_0011D380(void *, void *, s32);
__asm__(".extern D_00240BC4, 4");
__asm__(".extern D_00240BF8, 4");
__asm__(".extern D_00240BC0, 4");
__asm__(".extern D_00240BA0, 8");
__asm__(".extern D_00240BA8, 8");
__asm__(".extern D_00240BB0, 8");
__asm__(".extern D_00240B80, 4");
extern char D_00241050[];
extern char D_00241078[];
extern char D_001C2A68[];
extern s32 func_00194518(void);
s32 func_001941C0(s32 cmd, s32 len, void *data, s32 a3, long a4) {
    s32 n, i, cnt, flag, idx;
    u8 *p;

    flag = 0;
    if (D_00240BC4 == 0 && D_00240B80 == 0 && len == 0 && a3 == 0) {
        func_00193820(D_00240080, 1);
        while (func_0012A018(&D_00240040) != 0) {
            if (D_00240BF8 == 0) func_0011E718(D_00240C78);
            func_00193590();
            func_001264E0(0);
        }
        return func_00129E18(&D_00240040, cmd, 1, 0, 0, D_00240080, 0xC, 0, 0);
    }
    n = len + 4;
    cnt = 0;
    if (n % 4) n += 4 - n % 4;
    if (n > 0x200) {
        func_0011E718(D_00241050);
        for (;;) ;
    }
    while (*D_00240BA0[D_00240BC0] == 0x100 || D_00240BA8[D_00240BC0] < n) {
        if (D_00240BC4 != 0) {
            D_00240BC4 = 0;
            flag = 1;
        }
        func_00193590();
        if (cnt == 1 && D_00240BF8 == 0) {
            func_0011E718(D_001C2A68, D_00240BC0, *D_00240BA0[D_00240BC0]);
        }
        cnt++;
    }
    if (cnt != 0 && D_00240BF8 == 0) func_0011E718(D_00241078, cnt);
    if (flag) D_00240BC4 = 1;
    idx = D_00240BC0;
    p = (u8 *)D_00240BA0[idx] - (D_00240BA8[idx] - 0x1000);
    *(s16 *)p = cmd;
    p += 2;
    *(s16 *)p = len;
    p += 2;
    if (cmd != 0x68) {
        for (i = 0; i < len; i++) p[i] = ((u8 *)data)[i];
    } else {
        for (i = 0; i < 0xC; i++) p[i] = ((u8 *)data)[i];
        func_0011D380(p + 0xC, ((void **)data)[3], ((s32 *)data)[2]);
    }
    D_00240BA8[D_00240BC0] -= n;
    D_00240BB0[D_00240BC0][*D_00240BA0[D_00240BC0]].a = a3;
    D_00240BB0[D_00240BC0][*D_00240BA0[D_00240BC0]].b = a4;
    return func_00194518();
}
/* localdecomp:end func_001941C0 */

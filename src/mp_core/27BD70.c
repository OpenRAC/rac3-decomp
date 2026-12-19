#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*D_002405E8[16])(void *, s32, s32, void *);
/* --- end of declarations from other files --- */

LINKER_REMNANT("asm/mp_core/remnants", func_0027BD70);
/* localdecomp:start func_0027BD90 */
typedef struct Cam_0027BD90 {
    u8 pad0[0x424];
    f32 f424;
    f32 f428;
    f32 f42C;
    f32 f430;
    f32 f434;
    u8 b438;
    u8 b439;
    s16 h43A;
    f32 f43C;
    f32 f440;
    u8 pad444[0x460 - 0x444];
} Cam_0027BD90;
extern Cam_0027BD90 D_00244DC0[];

void func_0027BD90(s32 idx, s32 n, s32 mode, f32 a, f32 b, f32 c, f32 d)
{
    Cam_0027BD90 *p = &D_00244DC0[idx];

    switch (mode) {
    case 0:
        p->f424 = a;
        p->b439 = 1;
        p->b438 = 0;
        break;
    case 1:
    case 2:
        if (n == 0) {
            p->f424 = a;
            p->b438 = 0;
        } else {
            p->b438 = mode;
            p->f440 = p->f428;
            p->h43A = n;
            p->f43C = 1.0f / (f32)n;
        }
        p->b439 = 1;
        break;
    case 3:
        p->b438 = mode;
        p->f424 = a;
        p->b439 = 1;
        p->f42C = b;
        p->f430 = c;
        p->f434 = d;
        break;
    }
}
/* localdecomp:end func_0027BD90 */
LINKER_REMNANT("asm/mp_core/remnants", func_0027BE58);
/* localdecomp:start func_0027BE90 */
typedef struct { s32 a, b, c, d, e; } S_0027BE90;
extern S_0027BE90 D_0027B000[];
typedef struct { u8 p0[0xC]; s32 fC; } T_0027BE90;
typedef struct { u8 p0[0x1C]; T_0027BE90 *f1C; } R_0027BE90;
typedef struct { u8 p0[0x24C]; s32 f24C; u8 p250[0x460 - 0x250]; } E_0027BE90;
extern u8 *D_244090;
extern E_0027BE90 D_244DC0[];
extern u8 D_244F10[];
extern s32 func_0027BBB8(void *, s32, void *);
s32 func_0027BE90(s32 idx, u8 *o, u8 *t) {
    u8 *s = o + 0x74;
    s32 (*f)(u8 *, u8 *);
    s32 r;
    if (o[0x7C] == 0) return 0;
    f = (s32 (*)(u8 *, u8 *))D_0027B000[*(s16 *)(o + 0x8C)].b;
    if (f != 0) {
        r = f(o, t);
        if (r == -1) return 0;
        if (r == 1) return 1;
    }
    switch (*(s32 *)s) {
    case 1:
    case 2:
        if (s[9] == 0) break;
    case 0:
        if (t == 0) return 1;
        if (*(s16 *)(t + 0x7E) != 0) return 1;
        if (s[8] > t[0x7C]) return 1;
        break;
    case 4: {
        T_0027BE90 *e = ((R_0027BE90 *)(D_244090 + *(s16 *)(o + 0x84) * 32))->f1C;
        if (t != 0 && *(s16 *)(t + 0x7E) == 0 && !(s[8] > t[0x7C])) break;
        { u8 *p = D_244F10 + idx * 0x460; if (func_0027BBB8(p + 0x40, e->fC, 0) != 0) return 1; }
        break;
    }
    case 7: {
        s32 h = *(s16 *)(o + 0x86);
        if (h != ((E_0027BE90 *)(idx * 0x460 + (s32)D_244DC0))->f24C) break;
        if (*(s16 *)(t + 0x7E) == 0 && !(s[8] > t[0x7C])) break;
        return h != 3;
    }
    }
    return 0;
}
/* localdecomp:end func_0027BE90 */
LINKER_REMNANT("asm/mp_core/remnants", func_0027C038);

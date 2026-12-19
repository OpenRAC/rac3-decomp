#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*D_002405E8[16])(void *, s32, s32, void *);
/* --- end of declarations from other files --- */

/* localdecomp:start func_0027C658 */
extern s32 func_0027C4C8(s32, s32, s32);
extern void func_00280220(void *, void *, s32);
typedef struct { u8 b[16]; } __attribute__((aligned(16))) Q_0027C658;
extern Q_0027C658 D_244D40[];
typedef struct { u8 pad[0x140]; f32 x, y, z; } S_0027C658;
typedef struct { f32 x, y, z, w; u8 d[1][0x80]; } G_0027C658;
extern S_0027C658 D_244C00;
extern G_0027C658 *D_244304, *D_244308, *D_24430C;
extern u8 *D_244320[2];
extern s32 D_244318;
extern s32 D_244310;
extern s32 D_241118;
extern u8 D_247400[];
extern s32 D_247380[];
extern void func_00280130(void *, s32, s32);
extern void func_00280158(void *, s32);
extern void func_00280248(void *, void *, s32, s32);
extern f32 func_00280380(void *, void *);
extern f32 func_002804C8(f32, f32);
extern void func_0027C5A0(s32, s32, s32, s32, s32, s32, f32);

s32 func_0027C658(void) {
    f32 v[4];
    f32 d[4];
    s32 x = D_244C00.x * 0.25f;
    s32 y = D_244C00.y * 0.25f;
    s32 z = D_244C00.z * 0.25f;
    u8 *r = (u8 *)func_0027C4C8(x, y, z);
    if (r != 0) {
        D_244318 = 0;
        func_00280220(D_247380, r, 0x80);
        D_244320[D_241118] = r;
    } else {
        D_244318 = 1;
        if (D_244310 == 0) {
            s32 a = ((s32 (*)(s32, s32, s32, s32, s32, s32, f32))func_0027C5A0)(x - 1, y, z, x + 1, y, z, D_244C00.x * 0.25f - x);
            s32 b = ((s32 (*)(s32, s32, s32, s32, s32, s32, f32))func_0027C5A0)(x, y - 1, z, x, y + 1, z, D_244C00.y * 0.25f - y);
            s32 c = ((s32 (*)(s32, s32, s32, s32, s32, s32, f32))func_0027C5A0)(x, y, z - 1, x, y, z + 1, D_244C00.z * 0.25f - z);
            if (a != 0 || b != 0 || c != 0) {
                func_00280158(D_247400, 0x80);
                if (a != 0) func_00280248(D_247400, D_247400, a, 0x80);
                if (b != 0) func_00280248(D_247400, D_247400, b, 0x80);
                if (c != 0) func_00280248(D_247400, D_247400, c, 0x80);
                r = D_247400;
                D_244320[D_241118] = r;
                func_00280220(D_247380, r, 0x80);
            }
        }
        if (r == 0) {
            switch (D_244310) {
            case 2:
                if (D_244304 != 0) {
                    G_0027C658 *p = D_244304;
                    s32 a = D_244C00.x - p->x > 0.0f;
                    s32 b = D_244C00.y - p->y > 0.0f;
                    s32 c = D_244C00.z - p->z > 0.0f;
                    func_00280220(D_247380, p->d[c + b * 2 + a * 4], 0x80);
                    break;
                }
                goto case0;
            case 3:
                if (D_244308 != 0) {
                    s32 idx = 0;
                    v[0] = D_244308->x;
                    v[1] = D_244308->y;
                    v[2] = D_244308->z;
                    v[3] = 0.0f;
                    d[0] = D_244C00.x - v[0];
                    d[1] = D_244C00.y - v[1];
                    d[2] = D_244C00.z - v[2];
                    d[3] = 0.0f;
                    if (d[0] > 0.0f && d[1] > 0.0f) {
                        idx = (s32)(func_002804C8(d[0], d[1]) * 32.0f / 3.1415927f) << 6;
                        d[0] = func_00280380(&D_244C00.x, v);
                    } else if (d[0] <= 0.0f && d[1] > 0.0f) {
                        idx = 0x400;
                        if (d[0] == 0.0f) d[0] = d[1];
                        else {
                            idx = ((s32)(func_002804C8(d[1], 0.0f - d[0]) * 32.0f / 3.1415927f) << 6) + 0x400;
                            d[0] = func_00280380(D_244D40, v);
                        }
                    } else if (d[0] < 0.0f && d[1] < 0.0f) {
                        idx = (s32)(func_002804C8(0.0f - d[0], 0.0f - d[1]) * 32.0f / 3.1415927f) << 6;
                        d[0] = 0.0f - func_00280380(D_244D40, v);
                    } else if (d[0] >= 0.0f && d[1] < 0.0f) {
                        idx = 0x400;
                        if (d[0] == 0.0f) d[0] = d[1];
                        else {
                            idx = ((s32)(func_002804C8(0.0f - d[1], d[0]) * 32.0f / 3.1415927f) << 6) + 0x400;
                            d[0] = 0.0f - func_00280380(D_244D40, v);
                        }
                    }
                    if (d[2] > 0.0f && d[0] > 0.0f) {
                        idx += (s32)(func_002804C8(d[2], d[0]) * 32.0f / 3.1415927f);
                    } else if (d[2] <= 0.0f && d[0] > 0.0f) {
                        idx += 0x10;
                        if (d[2] != 0.0f) idx += (s32)(func_002804C8(d[0], 0.0f - d[2]) * 32.0f / 3.1415927f);
                    } else if (d[2] < 0.0f && d[0] <= 0.0f) {
                        idx += 0x20;
                        if (d[0] != 0.0f) idx += (s32)(func_002804C8(0.0f - d[2], 0.0f - d[0]) * 32.0f / 3.1415927f);
                    } else if (d[2] >= 0.0f && d[0] < 0.0f) {
                        idx += 0x30;
                        if (d[2] != 0.0f) idx += (s32)(func_002804C8(0.0f - d[0], d[2]) * 32.0f / 3.1415927f);
                    }
                    func_00280220(D_247380, D_244308->d[idx], 0x80);
                    break;
                }
            case0:
            case 0:
                if (D_244320[D_241118] != 0) {
                    func_00280220(D_247380, D_244320[D_241118], 0x80);
                    break;
                }
            case 1:
                func_00280130(D_247380, -1, 0x80);
                break;
            case 4:
                if (D_24430C != 0) {
                    s32 idx = 0;
                    v[0] = D_24430C->x;
                    v[1] = D_24430C->y;
                    v[2] = D_24430C->z;
                    v[3] = 0.0f;
                    d[0] = D_244C00.x - v[0];
                    d[1] = D_244C00.y - v[1];
                    d[2] = D_244C00.z - v[2];
                    d[3] = 0.0f;
                    if (d[0] > 0.0f && d[1] > 0.0f) {
                        idx = (s32)(func_002804C8(d[0], d[1]) * 32.0f / 3.1415927f) << 6;
                        d[0] = func_00280380(&D_244C00.x, v);
                    } else if (d[0] <= 0.0f && d[1] > 0.0f) {
                        idx = 0x400;
                        if (d[0] == 0.0f) d[0] = d[1];
                        else {
                            idx = ((s32)(func_002804C8(d[1], 0.0f - d[0]) * 32.0f / 3.1415927f) << 6) + 0x400;
                            d[0] = func_00280380(D_244D40, v);
                        }
                    } else if (d[0] < 0.0f && d[1] < 0.0f) {
                        idx = (s32)(func_002804C8(0.0f - d[0], 0.0f - d[1]) * 32.0f / 3.1415927f) << 6;
                        d[0] = 0.0f - func_00280380(D_244D40, v);
                    } else if (d[0] >= 0.0f && d[1] < 0.0f) {
                        idx = 0x400;
                        if (d[0] == 0.0f) d[0] = d[1];
                        else {
                            idx = ((s32)(func_002804C8(0.0f - d[1], d[0]) * 32.0f / 3.1415927f) << 6) + 0x400;
                            d[0] = 0.0f - func_00280380(D_244D40, v);
                        }
                    }
                    if (d[2] > 0.0f && d[0] > 0.0f) {
                        idx += (s32)(func_002804C8(d[2], d[0]) * 32.0f / 3.1415927f);
                    } else if (d[2] <= 0.0f && d[0] > 0.0f) {
                        idx += 0x10;
                        if (d[2] != 0.0f) idx += (s32)(func_002804C8(d[0], 0.0f - d[2]) * 32.0f / 3.1415927f);
                    } else if (d[2] < 0.0f && d[0] <= 0.0f) {
                        idx += 0x20;
                        if (d[0] != 0.0f) idx += (s32)(func_002804C8(0.0f - d[2], 0.0f - d[0]) * 32.0f / 3.1415927f);
                    } else if (d[2] >= 0.0f && d[0] < 0.0f) {
                        idx += 0x30;
                        if (d[2] != 0.0f) idx += (s32)(func_002804C8(0.0f - d[0], d[2]) * 32.0f / 3.1415927f);
                    }
                    func_00280220(D_247380, D_24430C->d[idx], 0x80);
                } else if (D_244320[D_241118] != 0) {
                    func_00280220(D_247380, D_244320[D_241118], 0x80);
                } else {
                    func_00280130(D_247380, -1, 0x80);
                }
                break;
            }
        }
    }
    {
        u8 *q = (u8 *)D_247380;
        q[0x7F] |= 0x80;
    }
}
/* localdecomp:end func_0027C658 */

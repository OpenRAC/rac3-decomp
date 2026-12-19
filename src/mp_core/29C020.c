#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*D_002405E8[16])(void *, s32, s32, void *);
extern void (*D_00246F00[])(s32);
extern void (*D_00247100[])(s32);
extern s32 func_0029C028(void *, f32 *, f32 *, f32, f32, f32);
/* --- end of declarations from other files --- */

LINKER_REMNANT("asm/mp_core/remnants", func_0029C020);
/* localdecomp:start func_0029C028 */
#include "vu0.h"
/* Port of frontbin's func_003C6368. */
typedef int Q_0029C028 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_0029C028;
typedef struct { u8 p0[0x10]; V_0029C028 pos; } O_0029C028;
typedef struct { u8 p0[0x46]; u8 b46; } P_0029C028;
typedef struct { u8 p0[0x10]; f32 f10; f32 f14; u8 p18[0xC]; P_0029C028 *f24; } E_0029C028;
extern E_0029C028 *D_0024B5C0[];
extern s32 func_0029ECD0(void *, s32, void *, s32, f32);
extern s32 func_0029ADA0(u8 *);
extern f32 func_00280A20(f32, f32);
extern f32 func_002804C8(f32, f32);
extern f32 func_00280320(f32 *);
extern f32 func_00280498(f32);
extern f32 func_002804B0(f32);
extern void func_002803B0(void *, void *, f32);
s32 func_0029C028(void *o, f32 *out, f32 *v, f32 a, f32 lim, f32 unused) {
    O_0029C028 *obj = (O_0029C028 *)o;
    f32 t[4] __attribute__((aligned(16)));
    f32 u[4] __attribute__((aligned(16)));
    f32 arr[16];
    f32 ang, d;
    s32 n, i, cnt;
    *(Q_0029C028 *)out = *(Q_0029C028 *)v;
    *(Q_0029C028 *)t = *(Q_0029C028 *)v;
    t[2] = 0.0f;
    func_002803B0(t, t, a);
    vec_add_ba(u, &obj->pos, t);
    ang = func_002804C8(t[0], t[1]);
    n = func_0029ECD0(u, 0, obj, 0, a);
    if (n != 0) {
        cnt = 0;
        for (i = 0; i < n && i < 16; i++) {
            if (func_0029ADA0((u8 *)D_0024B5C0[i]) != 0 || (D_0024B5C0[i]->f24 != 0 && D_0024B5C0[i]->f24->b46 == 0x16)) {
                d = func_002804C8(D_0024B5C0[i]->f10 - obj->pos.x, D_0024B5C0[i]->f14 - obj->pos.y);
                if (func_00280A20(ang, d) < lim) {
                    arr[cnt++] = d;
                }
            }
        }
        if (cnt != 0) {
            s32 j, k;
            for (j = 0; j < cnt - 1; j++) {
                s32 jj = j + 1;
                for (k = 0; k < cnt - jj; k++) {
                    if (arr[k + 1] < arr[k]) {
                        f32 tmp = arr[k];
                        arr[k] = arr[k + 1];
                        arr[k + 1] = tmp;
                    }
                }
            }
            d = arr[cnt >> 1];
            ang = func_00280320(out);
            out[0] = func_00280498(d) * ang;
            out[1] = func_002804B0(d) * ang;
        }
        return 1;
    }
    return 0;
}
/* localdecomp:end func_0029C028 */
LINKER_REMNANT("asm/mp_core/remnants", func_0029C288);

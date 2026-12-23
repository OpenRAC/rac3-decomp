#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
/* --- end of declarations from other files --- */

LINKER_REMNANT("asm/boot_elf/remnants", func_003C6718);

typedef int Q_3C0E10 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_3C0E10;
typedef struct { u8 p0[0x10]; V_3C0E10 pos; } O_3C0E10;
typedef struct { u8 p0[0x46]; u8 b46; } P_3C0E10;
typedef struct { u8 p0[0x10]; f32 f10; f32 f14; u8 p18[0xC]; P_3C0E10 *f24; } E_3C0E10;
extern E_3C0E10 *D_0022B6C0[];
extern s32 func_003D50B8(void *, s32, void *, s32, f32);
extern s32 func_003C4F08();
extern f32 func_0038DF80(f32, f32);
extern f32 func_0038D540(f32, f32);
extern f32 func_0038D2B8(f32 *);
extern f32 func_0038D478(f32);
extern f32 func_0038D490(f32);
extern void func_0038D348(void *, void *, f32);
s32 func_003C6720(void *, f32 *, f32 *, f32, f32, f32);
/* localdecomp:start func_003C6720 */
/* Bends a knockback direction toward nearby crates and similar targets: looks around a point a
   units along v and, among targets within lim radians of v, turns out to the median heading.
   Returns 1 if the search found anything. */
s32 func_003C6720(void *moby_ptr, f32 *out, f32 *dir, f32 range, f32 max_angle, f32 unused) {
    O_3C0E10 *moby = (O_3C0E10 *)moby_ptr;
    f32 t[4] __attribute__((aligned(16)));
    f32 u[4] __attribute__((aligned(16)));
    f32 headings[16];
    f32 ang, d;
    s32 found, i, cnt;
    *(Q_3C0E10 *)out = *(Q_3C0E10 *)dir;
    *(Q_3C0E10 *)t = *(Q_3C0E10 *)dir;
    t[2] = 0.0f;
    func_0038D348(t, t, range);
    __asm__(
        "lqc2 $vf2, %1\n"
        "lqc2 $vf1, %2\n"
        "vadd.xyz $vf1, $vf1, $vf2\n"
        "sqc2 $vf1, %0\n"
        : "=m"(*(V_3C0E10 *)u) : "m"(*(V_3C0E10 *)t), "m"(moby->pos) : "vf1", "vf2");
    ang = func_0038D540(t[0], t[1]);
    found = func_003D50B8(u, 0, moby, 0, range);
    if (found != 0) {
        cnt = 0;
        for (i = 0; i < found && i < 16; i++) {
            if (func_003C4F08(D_0022B6C0[i]) != 0 || (D_0022B6C0[i]->f24 != 0 && D_0022B6C0[i]->f24->b46 == 0x16)) {
                d = func_0038D540(D_0022B6C0[i]->f10 - moby->pos.x, D_0022B6C0[i]->f14 - moby->pos.y);
                if (func_0038DF80(ang, d) < max_angle) {
                    headings[cnt++] = d;
                }
            }
        }
        if (cnt != 0) {
            s32 j, k;
            for (j = 0; j < cnt - 1; j++) {
                s32 jj = j + 1;
                for (k = 0; k < cnt - jj; k++) {
                    if (headings[k + 1] < headings[k]) {
                        f32 tmp = headings[k];
                        headings[k] = headings[k + 1];
                        headings[k + 1] = tmp;
                    }
                }
            }
            d = headings[cnt >> 1];
            ang = func_0038D2B8(out);
            out[0] = func_0038D478(d) * ang;
            out[1] = func_0038D490(d) * ang;
        }
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003C6720 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003C6980);

#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
/* --- end of declarations from other files --- */

LINKER_REMNANT("asm/remnants", func_003C6360);

typedef int Q_3C0E10 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_3C0E10;
typedef struct { u8 p0[0x10]; V_3C0E10 pos; } O_3C0E10;
typedef struct { u8 p0[0x46]; u8 b46; } P_3C0E10;
typedef struct { u8 p0[0x10]; f32 f10; f32 f14; u8 p18[0xC]; P_3C0E10 *f24; } E_3C0E10;
extern E_3C0E10 *D_0022B6C0[];
extern s32 func_003D4D00(void *, s32, void *, s32, f32);
extern s32 func_003C4B50();
extern f32 func_0038DBA0(f32, f32);
extern f32 func_0038D160(f32, f32);
extern f32 func_0038CED8(f32 *);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern void func_0038CF68(void *, void *, f32);
s32 func_003C6368(void *, f32 *, f32 *, f32, f32, f32);
/* localdecomp:start func_003C6368 */
/* Bends a knock-back direction towards a nearby target: looks for mobys around a point distance
   ahead, keeps those of certain kinds within max_angle of the heading, and turns direction_out
   to the median of their bearings. Returns 1 if the search found any moby. */
s32 func_003C6368(void *o, f32 *direction_out, f32 *direction, f32 distance, f32 max_angle, f32 unused) {
    O_3C0E10 *obj = (O_3C0E10 *)o;
    f32 ahead[4] __attribute__((aligned(16)));
    f32 probe[4] __attribute__((aligned(16)));
    f32 headings[16];
    f32 heading, bearing;
    s32 hits, i, cnt;
    *(Q_3C0E10 *)direction_out = *(Q_3C0E10 *)direction;
    *(Q_3C0E10 *)ahead = *(Q_3C0E10 *)direction;
    ahead[2] = 0.0f;
    func_0038CF68(ahead, ahead, distance);
    __asm__(
        "lqc2 $vf2, %1\n"
        "lqc2 $vf1, %2\n"
        "vadd.xyz $vf1, $vf1, $vf2\n"
        "sqc2 $vf1, %0\n"
        : "=m"(*(V_3C0E10 *)probe) : "m"(*(V_3C0E10 *)ahead), "m"(obj->pos) : "vf1", "vf2");
    heading = func_0038D160(ahead[0], ahead[1]);
    hits = func_003D4D00(probe, 0, obj, 0, distance);
    if (hits != 0) {
        cnt = 0;
        for (i = 0; i < hits && i < 16; i++) {
            if (func_003C4B50(D_0022B6C0[i]) != 0 || (D_0022B6C0[i]->f24 != 0 && D_0022B6C0[i]->f24->b46 == 0x16)) {
                bearing = func_0038D160(D_0022B6C0[i]->f10 - obj->pos.x, D_0022B6C0[i]->f14 - obj->pos.y);
                if (func_0038DBA0(heading, bearing) < max_angle) {
                    headings[cnt++] = bearing;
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
            bearing = headings[cnt >> 1];
            heading = func_0038CED8(direction_out);
            direction_out[0] = func_0038D098(bearing) * heading;
            direction_out[1] = func_0038D0B0(bearing) * heading;
        }
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003C6368 */

LINKER_REMNANT("asm/remnants", func_003C65C8);

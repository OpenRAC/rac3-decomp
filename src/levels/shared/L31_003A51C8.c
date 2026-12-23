#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L31_003A51C8 */
typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) V_003A51C8;
extern s32 func_003D3CB0(void *, void *, s32, void *, s32);
extern f32 D_L31_001E91A0[];

/* Casts a line downwards from dz above a point and returns the height of the collision it hits,
   or 0 if there is none. */
f32 func_L31_003A51C8(V_003A51C8 *point, s32 flags, void *ignore_moby, f32 rise) {
    V_003A51C8 bottom;
    V_003A51C8 top;

    top = *point;
    bottom = top;
    top.z += rise;
    bottom.z = 0.01f;
    if (func_003D3CB0(&top, &bottom, flags, ignore_moby, 0) != 0) {
        return D_L31_001E91A0[2];
    }
    return 0.0f;
}
/* localdecomp:end func_L31_003A51C8 */

/* localdecomp:start func_L31_003A5238 */
#include "vu0.h"

extern u8 *func_L01_00447490_003A5238(void *, s32, s32);
extern s32 func_0038CAD0(void *);
extern void func_L01_0044ABD0_003A5238(void *, void *);
extern void func_003C4A40(void *, void *);
extern s32 func_003A52A0(s32, s32, void *);
extern void func_0038CF68(void *, void *, f32);
extern void func_L31_003A55A0_003A5238(u8 *a0, s32 a1);
extern void func_L31_003473F0_003A5238(void *, f32, f32);
extern u8 *D_001A71A0[];
extern f32 D_L31_001DE984_003A5238;
__asm__(".extern D_L31_001DE984_003A5238, 4");
extern f32 D_L31_001DE990_003A5238;
__asm__(".extern D_L31_001DE990_003A5238, 4");
extern f32 D_L31_001DE9DC_003A5238;
__asm__(".extern D_L31_001DE9DC_003A5238, 4");

/* Handles hits on the enemy: subtracts damage (class 0x15C6 kills outright), starts the hit
   flash and sounds, knocks it back and switches to the hit or death state. Also runs
   func_L31_003473F0 on its position while it is alive. */
void func_L31_003A5238(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0x68);
    u8 *hit = func_L01_00447490_003A5238(moby, 0x10000, 0);
    vu0_v4 push;

    func_0038CAD0(vars + 0x174);
    func_L01_0044ABD0_003A5238(moby, vars + 0x40);
    if (hit != 0) {
        if (*(f32 *)(hit + 0x2C) > 0.0f && moby[0x20] != 5 && moby[0x20] != 0x42 && *(s32 *)(vars + 0x174) == 0) {
            u8 *source = *(u8 **)(hit + 0x20);
            if (source != 0 && *(s16 *)(source + 0xAA) == 0x15C6) {
                *(f32 *)vars = 0.0f;
            } else {
                *(f32 *)vars -= *(f32 *)(hit + 0x2C);
            }
            *(s32 *)(vars + 0x174) = 0xC;
            vars[0x47] = 0xFF;
            func_003C4A40(moby, vars + 0x40);
            func_003A52A0(5, 0, moby);
            func_003A52A0(6, 0, moby);
            if (*(f32 *)vars <= 0.0f) {
                func_0038CF68(&push, hit + 0x10, D_L31_001DE990_003A5238);
                vec_add_ab(vars + 0x160, vars + 0x160, &push);
                func_L31_003A55A0_003A5238(moby, 5);
            } else {
                if (*(u8 **)(hit + 0x20) == D_001A71A0[0]) {
                    func_0038CF68(&push, hit + 0x10, D_L31_001DE984_003A5238);
                    vec_add_ab(vars + 0x160, vars + 0x160, &push);
                }
                func_L31_003A55A0_003A5238(moby, 10);
            }
        }
        moby[0xA8] = 0xFF;
    }
    if (moby[0x20] != 0x42 && moby[0x20] != 5) {
        func_L31_003473F0_003A5238(moby + 0x10, D_L31_001DE9DC_003A5238, D_L31_001DE9DC_003A5238);
    }
}
/* localdecomp:end func_L31_003A5238 */

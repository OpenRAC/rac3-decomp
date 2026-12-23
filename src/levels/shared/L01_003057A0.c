#include "common.h"

typedef int u128_t __attribute__((mode(TI)));
typedef union {
    u128_t q;
    f32 f[4];
} Vec4;
typedef int s128 __attribute__((mode(TI)));

/* localdecomp:start func_L01_003057A0 */

extern u8 *D_L01_001DC5C4;
extern void func_L01_004C8668(s32);
extern s32 func_L01_004C85C8(u8 *, u8 *, f32, f32, f32);

/* Adds a point with position, velocity and lifetime to the Lava Gun's ring of 35 stream points
   and gives it a gravity-curve slot. */
void func_L01_003057A0(u8 *gun, s128 *position, s128 *velocity, s32 life) {
    s32 *pvars = *(s32 **)(gun + 104);
    s32 point;
    if (D_L01_001DC5C4 != 0) {
        u8 *entry = D_L01_001DC5C4 + (pvars[15] << 6);
        *(s128 *)entry = *position;
        *(s128 *)(entry + 16) = *velocity;
        if (*(s32 *)(entry + 56) >= 0) {
            func_L01_004C8668(*(s32 *)(entry + 56));
        }
        *(s32 *)(entry + 56) = func_L01_004C85C8(gun, entry, 1.0f, 1.0f, 1.0f);
        *(s32 *)(entry + 48) = life;
        *(s32 *)(entry + 52) = 0;
    }
    point = pvars[15];
    pvars[18] = point;
    pvars[15] = point + 1;
    if (point + 1 >= 35) {
        pvars[15] = 0;
        pvars[16] = 1;
    } else if (pvars[16] != 1) {
        pvars[17]++;
    }
}
/* localdecomp:end func_L01_003057A0 */

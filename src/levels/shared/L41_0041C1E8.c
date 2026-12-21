#include "common.h"

/* localdecomp:start func_L41_0041C1E8 */
#include "vu0.h"
typedef struct { u8 p0[0x18]; u8 *x18; u8 p1c[4]; vu0_q v20; } G_0041C1E8;
extern G_0041C1E8 D_L41_0025BAC0_0041C1E8;
extern u8 *func_L01_00447490(void *, s32, s32);
extern s32 func_003D3CB0(void *, void *, s32, void *, s32);

/* destructible_hit_get: returns the hit a destructible has queued (damage_queue_get, any mask) when its damage is at least 3 and the attacker is a class 0x108F projectile that passes a line test 0.25 above and below it, replacing the hit position by the contact point; hits of less than 3 damage are dropped.
 * @return the hit block, or 0 */
u8 *func_L41_0041C1E8(u8 *moby) {
    u8 *hit = func_L01_00447490(moby, -1, 0);
    if (hit != 0) {
        if (hit[0x29] >= 3) {
            if (*(s16 *)(*(u8 **)(hit + 0x20) + 0xAA) == 0x108F) {
                vu0_v4 a;
                vu0_v4 b;
                vu0_q q1, q2, qr;
                qzero(&a);
                a.z = 0.25f;
                qzero(&b);
                b.z = -0.25f;
                __asm__("lqc2 %0, %1" : "=j"(q2) : "m"(a));
                __asm__("lqc2 %0, %1" : "=j"(q1) : "m"(*(vu0_v4 *)(*(u8 **)(hit + 0x20) + 0x10)));
                __asm__("vadd.xyz %0, %1, %2" : "=j"(qr) : "j"(q2), "j"(q1));
                __asm__("sqc2 %1, %0" : "=m"(a) : "j"(qr));
                vec_add_ab(&b, &b, *(u8 **)(hit + 0x20) + 0x10);
                if (func_003D3CB0(&a, &b, 1, *(void **)(hit + 0x20), 0) != 0 && D_L41_0025BAC0_0041C1E8.x18 == moby) {
                    *(vu0_q *)hit = D_L41_0025BAC0_0041C1E8.v20;
                } else {
                    qzero(hit);
                }
            }
        } else {
            moby[0xA8] = 0xFF;
            hit = 0;
        }
    }
    return hit;
}
/* localdecomp:end func_L41_0041C1E8 */

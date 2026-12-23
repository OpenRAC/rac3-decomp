#include "common.h"
#include "names/us/levels/shared.h"

/* localdecomp:start func_L39_0052AE98 */
typedef int Quad_52AE98 __attribute__((mode(TI)));
extern u8 *func_003BCFB0(s32, s32);
extern void moby_set_colour(u8 *, s32, s32, s32);
extern void func_003BDA38(u8 *, s32, u8 *);
extern void func_003BE4F0(u8 *, s32, s32, s32);
extern void func_003C26C8(u8 *);

/* Spawns a moby of class 0x18E1 following a0: stores a0 and f in its vars, sets grey colour, copies
 * a0's position and matrix, starts animation 0 and returns it, or null if the spawn fails. */
u8 *swingshot_claw_spawn(u8 *a0, f32 f) {
    u8 *m = func_003BCFB0(0x18E1, 0x80);
    u8 *p;
    if (m != 0) {
        p = *(u8 **)(m + 0x68);
        *(f32 *)(p + 4) = f;
        *(u8 **)p = a0;
        m[0x30] = 0xFF;
        *(s16 *)(m + 0x32) = 0xFF;
        m[0x31] = 1;
        moby_set_colour(m, 0x80, 0x80, 0x80);
        func_003BDA38(a0, 0, m + 0x10);
        *(Quad_52AE98 *)(m + 0xC0) = *(Quad_52AE98 *)(a0 + 0xC0);
        *(Quad_52AE98 *)(m + 0xD0) = *(Quad_52AE98 *)(a0 + 0xD0);
        *(Quad_52AE98 *)(m + 0xE0) = *(Quad_52AE98 *)(a0 + 0xE0);
        if (m[0x43] != 0) {
            func_003BE4F0(m, 0, 0, 10);
        }
        func_003C26C8(m);
        m[0x20] = 0;
        *(u16 *)(m + 0x34) |= 5;
    }
    return m;
}
/* localdecomp:end func_L39_0052AE98 */

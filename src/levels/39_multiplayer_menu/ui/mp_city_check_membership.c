#include "common.h"

/* declared by functions of L39_006BA5C0.c, which this file was cut from */
void func_L39_006CC158(void *, s32);

/* declared by functions of L39_006BBB38.c, which this file was cut from */
extern u8 *D_L39_0024D760;

/* localdecomp:start func_L39_006BBC08 */
__asm__(".extern D_L39_0024D760, 16");
__asm__(".extern D_L39_00247914, 16");
extern u8 *D_L39_0024D760;
extern s32 *D_L39_00247914;
extern u8 *D_001E2050_sda;
extern u8 *D_001DC204_sda;
extern u8 D_L39_00249468[];
extern s32 func_0038CAD0(void *);
extern s32 func_00381FF0(s32);
extern s32 func_L39_006CEA18(void *, s32);
extern s32 func_L39_006D2F18(void *, void *, void *);
typedef struct {
    u8 pad0[0x2F0];
    s32 channelType;
    u8 pad2F4[0x308 - 0x2F4];
    s32 opponentId;
    u8 pad30C[4];
    s32 membershipTimer;
} CityScreen;

extern s32 func_L39_006872E8(void *, s32, void *, s32, s32, f32);

/* mp_city_check_membership: (page) Recheck clan or challenge eligibility when the timer
 * expires. Return 0 when redirecting out of the channel, 1 to stay. */
s32 func_L39_006BBC08(void *page) {
    CityScreen *screen = page;
    s32 challenge[2];
    s32 ok;
    u8 *clan;

    func_0038CAD0(&screen->membershipTimer);
    if (screen->membershipTimer > 0) {
        return 1;
    }
    screen->membershipTimer = 0x2EE;
    ok = 1;
    clan = *(u8 **)(D_L39_0024D760 + 0x38);
    switch (screen->channelType) {
    case 1:
        break;
    case 3:
        func_L39_006CEA18(clan, 0);
        if (*(s32 *)clan < 0) {
            s32 *manager = D_L39_00247914;

            ok = 0;
            func_L39_006872E8(manager, func_00381FF0(0x1732), D_L39_00249468, 4, 0, 0.6f);
        } else if (!func_L39_006D2F18(*(void **)(D_001E2050_sda + 0x38), &challenge[0], &challenge[1])
                   || challenge[0] != screen->opponentId) {
            s32 *manager = D_L39_00247914;

            ok = 0;
            func_L39_006872E8(manager, func_00381FF0(0x1733), D_L39_00249468, 4, 0, 0.6f);
        }
        break;
    case 2:
        func_L39_006CEA18(clan, 0);
        if (*(s32 *)clan < 0) {
            s32 *manager = D_L39_00247914;

            ok = 0;
            func_L39_006872E8(manager, func_00381FF0(0x1732), D_L39_00249468, 4, 0, 0.6f);
        }
        break;
    default:
        ok = 0;
        break;
    }
    if (!ok) {
        u8 *stack = D_001DC204_sda;

        if ((u32)screen->channelType >= 2) {
            if (*(s32 *)clan < 0) {
                *(s32 *)(stack + 0x284) = 0x19;
            } else if (clan[0x34] != 0) {
                *(s32 *)(stack + 0x284) = 9;
            } else {
                *(s32 *)(stack + 0x284) = 6;
            }
        } else {
            *(s32 *)(stack + 0x284) = 0x19;
        }
        return 0;
    }
    return 1;
}
/* localdecomp:end func_L39_006BBC08 */

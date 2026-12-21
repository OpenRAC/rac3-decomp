#include "common.h"

/* declared by functions of L40_00434048.c, which this file was cut from */
extern s32 func_L39_005B4398(s32);
extern s32 D_001A5CD0[];

/* localdecomp:start func_L40_004349A0 */
extern s32 D_001A5CD0[];
extern s32 func_L39_005B4398(s32);
extern s32 func_L40_00434248(s32 a0);
extern void func_L40_00434270(u8 *a0);

/* timed_spawn_think: a think that fires a random event, one console at a time: the shared time is cut into 10000 ms slices, one per client (up to 8); in its own slice, during the first 5000 ms, when none is running (pVar +0x10),
 * at least 45000 ms have passed since the last (+4) and a 1 in 250 draw hits, it runs func_L40_00434270 (unless func_L40_00434248 says no). Only in state 1.
 * @param moby the moby
 * @param skip non-zero to do nothing
 * @return 0 */
s32 func_L40_004349A0(u8 *moby, s32 skip) {
    u8 *vars = *(u8 **)(moby + 0x68);
    s32 n;
    s32 client_count;
    s32 net_time;
    s32 r;
    s32 q;
    s32 rem;

    if (skip == 0) {
        n = moby[0x20];
        if (n != 0) {
            if (n != 1) {
                return 0;
            }
            client_count = D_001A5CD0[0x12C / 4];
            if (client_count > 8) {
                client_count = 8;
            }
            if (client_count < 1) {
                client_count = 1;
            }
            net_time = D_001A5CD0[0x128 / 4];
            r = net_time % (client_count * 10000);
            q = r / 10000;
            rem = r - q * 10000;
            if (q > 7) {
                q = 7;
            }
            if (q < 0) {
                q = 0;
            }
            if (q == D_001A5CD0[2]) {
                if (rem >= 5000) {
                    return 0;
                }
                if (*(s32 *)(vars + 0x10) != 0) {
                    return 0;
                }
                if (*(s32 *)(vars + 4) + 45000 >= net_time) {
                    return 0;
                }
                if (func_L39_005B4398(250) != 1) {
                    return 0;
                }
                if (func_L40_00434248((s32)moby) != 0) {
                    return 0;
                }
                func_L40_00434270(moby);
            }
        }
    }
    return 0;
}
/* localdecomp:end func_L40_004349A0 */

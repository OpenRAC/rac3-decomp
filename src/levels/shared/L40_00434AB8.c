#include "common.h"

/* localdecomp:start func_L40_00434AB8 */
typedef struct {
    s32 w0;
    s32 w4;
    s32 w8;
} E_00434AB8;

typedef struct {
    u8 pad0[0x10];
    s32 w10;
    s32 w14;
    u8 pad18[0x18];
    s32 w30[8];
    u8 b50[8];
    E_00434AB8 e[8];
} V_00434AB8;

typedef struct {
    u8 pad0[8];
    s32 f8;
    u8 padC[0x11C];
    s32 f128;
} G_00434AB8;

extern G_00434AB8 D_001A5CD0;
extern u8 *D_L40_00249330[8] __attribute__((section(".sdata")));
extern void func_0011D534(void *, s32, s32);
extern void func_L40_004343F0(u8 *);
extern s32 func_L40_004341E8(E_00434AB8 *);
extern void func_L40_00434398(u8 *, s32, s32);

/* check_update: Per-frame work of the consistency check. When a round is open (pVar +0x10) it waits for every connected player's answer; if they all agree the round ends, if they differ it sends a report (check_send_report), and after 30000 ms without all answers it reports too.
 * It also tries to resolve each pending entry and answers it (check_send_answer). Consistency check between consoles (the consoles ask each other for the value at a random place in the game data and compare the answers; it reads like a tamper check).
 * @param m the check moby.
 */
void func_L40_00434AB8(u8 *moby) {
    V_00434AB8 *rec = *(V_00434AB8 **)(moby + 0x68);
    s32 my_slot = D_001A5CD0.f8;
    s32 i;
    u8 present[8];

    if (rec->w10 != 0) {
        s32 key = 0;
        s32 all = 1;
        s32 same = 1;
        s32 done = 0;
        if (rec->e[my_slot].w4 == 0) {
            key = rec->e[my_slot].w0;
            func_0011D534(present, 0, 8);
            for (i = 0; i < 8; i++) {
                u8 *p = D_L40_00249330[i];
                if (p != 0) {
                    s32 *q = *(s32 **)(p + 0x2558);
                    if (q != 0) {
                        present[*q] = 1;
                    }
                }
            }
        } else {
            all = 0;
        }
        if (all) {
            for (i = 0; i < 8; i++) {
                if (present[i]) {
                    if (rec->b50[i] == 0) {
                        all = 0;
                        break;
                    }
                    if (rec->w30[i] != key) {
                        same = 0;
                    }
                }
            }
            if (all) {
                done = 1;
                if (!same) {
                    func_L40_004343F0(moby);
                }
            } else if (rec->w14 > 0 && rec->w14 + 30000 < D_001A5CD0.f128) {
                func_L40_004343F0(moby);
                done = 1;
            }
        }
        if (done) {
            rec->w10 = 0;
            rec->w14 = 0;
            func_0011D534(&rec->e[my_slot], 0, 12);
        }
    }
    for (i = 0; i < 8; i++) {
        if (rec->e[i].w4 != 0) {
            if (func_L40_004341E8(&rec->e[i])) {
                func_L40_00434398(moby, i & 0xFF, rec->e[i].w0);
            }
        }
    }
}
/* localdecomp:end func_L40_00434AB8 */

/* localdecomp:start func_L40_00434CD0 */
extern s32 D_001A5E40[];
extern s32 D_001A6A80[];
extern void func_003C2880(u8 *);
extern u8 *func_L39_0066C828(u8 *, s32, s32);
extern void func_L01_004450F0(void *, s32, s32);

/* check_moby_update: Moby update of the check object: in state 0 it removes itself unless online play is on (D_001A5E40 is 0 and D_001A6A80[0] is not), otherwise it becomes a guber and goes to state 1.
 * @param m the moby.
 */
void func_L40_00434CD0(u8 *moby) {
    u8 *pvar = *(u8 **)(moby + 0x68);
    if (moby[0x20] == 0) {
        if (D_001A5E40[0] != 0 || D_001A6A80[0] == 0) {
            func_003C2880(moby);
        } else {
            func_L39_0066C828(moby, -1, 1);
            moby[0x30] = 0x10;
            *(s16 *)(pvar + 0x1E) = 0xA0;
            *(s16 *)(pvar + 0x1C) = -3;
            func_L01_004450F0(moby, 1, -1);
        }
    }
}
/* localdecomp:end func_L40_00434CD0 */

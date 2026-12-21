#include "common.h"

/* declared by functions of L40_00424920.c, which this file was cut from */
extern u8 *func_L39_0066DD30(s32, s32, s32);

/* localdecomp:start func_L40_00424E68 */
extern void func_L39_00662B68(void *, s32, s32);

/* moby_guber_event_write_value: Writes a float and 8 bytes into the moby's kind-2 event (creating it with priority 250 when none is queued) and sets its send priority from the float: 0 when the float is at least 5 percent of the health (pVar +0x34), else 250.
 * @param obj the moby.
 * @param a1 the 8 bytes.
 * @param val the float.
 */
void func_L40_00424E68(u8 *moby, void *bytes, f32 value) {
    u8 *pvar = *(u8 **)(moby + 0x68);
    u8 *p = func_L39_0066DD30((s32)moby, 2, 1);
    if (p != 0) {
        f32 t;
        p[0x54] = 0;
        t = value;
        func_L39_00662AA0((s32)p, &t, 4);
        func_L39_00662AA0((s32)p, bytes, 8);
    } else {
        f32 t2;
        p = (u8 *)func_L39_0066DCC8((s32)moby, 2, 0, 250);
        t2 = value;
        func_L39_00662AA0((s32)p, &t2, 4);
        func_L39_00662AA0((s32)p, bytes, 8);
    }
    if ((f32)*(s16 *)(pvar + 0x34) * 0.05f <= value) {
        func_L39_00662B68(p, 0, 250);
    } else {
        func_L39_00662B68(p, 250, 250);
    }
}
/* localdecomp:end func_L40_00424E68 */

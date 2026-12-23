#include "common.h"

/* declared by functions of L40_00430928.c, which this file was cut from */
extern u8 *func_L39_0066DD30(s32, s32, s32);

/* localdecomp:start func_L40_004313A0 */
extern u8 *func_L39_0066DD30(s32 a0, s32 a1, s32 a2);
extern s32 func_L39_0066DCC8(s32 a0, s32 a1, s32 a2, s32 a3);
extern void func_L39_00662AA0(u8 *a0, s32 a1, s32 a2);
extern void func_L39_00662B68(u8 *a0, s32 a1, s32 a2);

/* damage_event_add: adds damage to a moby's damage event: rewrites the pending kind-1 event's float and 8 per-player bytes, or makes a new one (delay 250); the event goes out at once when the damage is at least a tenth of the moby's health maximum (s16 at pVar +0x34), else after 250 ticks.
 * (The caller passes the accumulated values.)
 * @param moby the moby
 * @param by_player 8 bytes
 * @param damage the damage so far */
void func_L40_004313A0(u8 *moby, s32 by_player, f32 damage) {
    u8 *vars = *(u8 **)(moby + 0x68);
    u8 *event;

    event = func_L39_0066DD30((s32)moby, 1, 1);
    if (event != 0) {
        f32 t0;

        event[0x54] = 0;
        t0 = damage;
        func_L39_00662AA0(event, (s32)&t0, 4);
        func_L39_00662AA0(event, by_player, 8);
    } else {
        f32 t1;

        event = func_L39_0066DCC8((s32)moby, 1, 0, 250);
        t1 = damage;
        func_L39_00662AA0(event, (s32)&t1, 4);
        func_L39_00662AA0(event, by_player, 8);
    }
    if (*(s16 *)(vars + 0x34) * 0.1f <= damage) {
        func_L39_00662B68(event, 0, 250);
    } else {
        func_L39_00662B68(event, 250, 250);
    }
}
/* localdecomp:end func_L40_004313A0 */

#include "common.h"

/* types of func_L41_0041C170, from upstream's L41_0041B308.c */
typedef struct {
    u8 pad0[4];
    s32 w4;
    u8 pad8[0x120];
    s32 w128;
    u8 pad12C[0x44];
    s32 w170;
    u8 pad174[0x660];
    u8 b7D4;
} S_0041B870;
typedef struct { s32 f0; f32 f4; s32 f8; s32 fC; } V_0041C328;
typedef struct { u8 p0[0x68]; V_0041C328 *vars; u8 p6C[0x100 - 0x6C]; } M_0041C328;

/* declarations func_L41_0041C170's C had before it in L41_0041B308.c */
extern void func_L41_0041C170(void *, s32);
/* localdecomp:start func_L41_0041C170 */
/* PAL port of the NTSC-U match src/us/levels/func_L41_0041B870.c */


extern S_0041B870 D_001A5CD0;
extern M_0041C328 *D_L41_0024865C;
__asm__(".extern D_L41_0024865C, 16");
extern s32 D_L41_002405D4;
__asm__(".extern D_L41_002405D4, 16");
extern void func_0014AD08(s32, s32, s32, s32, s32, void *);

/* unit_send_timer_message: Stores a time (the network frame plus a delay) in the unit's pVar and, unless the console is a client of another (w170 is 0), sends it to every console as a DME application message with the unit's moby index.
 * @param a0_ the unit moby.
 * @param a1 the delay in frames.
 */
void func_L41_0041C170(void * moby_, s32 a1) {
    u8 * moby = moby_;

    s32 msg[2];
    s32 *pvar;

    pvar = *(s32 **)(moby + 0x68);
    *pvar = D_001A5CD0.w128 + a1;
    msg[0] = ((M_0041C328 *)moby - D_L41_0024865C) & 0xFF;
    msg[1] = *pvar;
    if (D_001A5CD0.w170 == 0) {
        func_0014AD08(D_001A5CD0.b7D4 | 0x40, D_001A5CD0.w4, -1, D_L41_002405D4, 8, msg);
    }
}
/* localdecomp:end func_L41_0041C170 */

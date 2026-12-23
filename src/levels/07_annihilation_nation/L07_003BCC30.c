#include "common.h"

typedef struct { f32 f0; s16 h4; } P_003BB1F0;

typedef struct S_003BB7A8 {
    u8 pad[0xA4];
    u16 flags;
} S_003BB7A8;


/* localdecomp:start func_L07_003BCC30 */
void func_L07_003BB038(s32);
void func_L07_003BCB10(void *, s32);
void func_L07_003BCBE8(void *);

/* Leaves the attack queue, then follows the path at pvars +0x294 (state 6) or goes back to
   patrolling. */
void func_L07_003BCC30(void *moby) {
    void *vars = *(void **)((u8 *)moby + 0x68);

    func_L07_003BB038((s32)moby);
    if (*(s32 *)((u8 *)vars + 0x294) != -1) {
        func_L07_003BCB10(moby, 6);
    } else {
        func_L07_003BCBE8(moby);
    }
}
/* localdecomp:end func_L07_003BCC30 */

/* localdecomp:start func_L07_003BCC88 */
void func_L07_003BCB10(void *, s32);

/* Starts engaging: state 9 if there is a path at pvars +0x294, else state 10, which moves toward
   the target point. */
void func_L07_003BCC88(void *moby) {
    if ((*(s32 *)((u8 *)((*(void **)((u8 *)moby + 0x68))) + 0x294)) != -1) {
        func_L07_003BCB10(moby, 9);
        return;
    }
    func_L07_003BCB10(moby, 0xA);
}
/* localdecomp:end func_L07_003BCC88 */

/* localdecomp:start func_L07_003BCCD0 */
typedef int Quad_003BCCD0 __attribute__((mode(TI)));

extern void func_L07_003BB1A8(u8 *);
extern void func_L07_003BCB10(void *, s32);
extern void func_L07_003BCBE8(void *);
extern f32 func_00382538(void);

/* Brings the enemy into play if it is flagged for this challenge: restores its spawn transform,
   then waits to be emitted by its spawner moby or appears at once. */
void func_L07_003BCCD0(u8 *moby, s32 challenge) {
    u8 *vars = *(u8 **)(moby + 0x68);

    if ((vars + challenge)[0x270] != 0) {
        func_L07_003BB1A8(moby);
        *(f32 *)(moby + 0x2C) = *(f32 *)(*(u8 **)(moby + 0x24) + 0x24);
        *(Quad_003BCCD0 *)(moby + 0x10) = *(Quad_003BCCD0 *)(vars + 0x240);
        *(Quad_003BCCD0 *)(moby + 0xF0) = *(Quad_003BCCD0 *)(vars + 0x250);
        *(f32 *)(vars + 0x2A8) = func_00382538();
        if (*(s32 *)(vars + 0x298) != -1) {
            func_L07_003BCB10(moby, 2);
        } else {
            *(u16 *)(moby + 0x34) = (*(u16 *)(moby + 0x34) & 0xFFBE) | 0x1000;
            *(s32 *)(moby + 0x98) = *(s32 *)(*(u8 **)(moby + 0x24) + 0x10);
            func_L07_003BCBE8(moby);
        }
    }
}
/* localdecomp:end func_L07_003BCCD0 */

/* localdecomp:start func_L07_003BCD80 */
void func_L01_004450F0(s32, s32, s32);
void func_L07_003BB038(s32);
/* Puts the enemy away, leaves the attack queue and returns it to state 1. */
void func_L07_003BCD80(s32 moby) {
    func_L07_003BB1F0((u8 *)moby);
    func_L07_003BB038(moby);
    func_L01_004450F0(moby, 1, -1);
}
/* localdecomp:end func_L07_003BCD80 */

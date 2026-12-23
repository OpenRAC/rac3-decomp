#include "common.h"

typedef struct { u8 pad[0x34]; s32 frame; } S_Game;
typedef struct { u8 pad[0xB0]; } S_Rec;

/* declared by functions of L10_00407268.c, which this file was cut from */
extern s32 D_L10_001D6C50;

/* localdecomp:start func_L10_00407750 */
extern void func_003C2F58(void *, s32, void *);
extern void func_003C4C18(void *, f32);
extern void func_L01_0040C8A0(void *, void *);
extern s32 D_L10_001D6C50;
__asm__(".extern D_L10_001D6C50, 4");

/* Moves one curve's ends to points 0 (jittered) and 1 of the moby (kept when moby is null),
   resets its colors and re-randomizes its wobble handles. */
void func_L10_00407750(void *moby, void *arc_ptr) {
    u8 *arc = (u8 *)arc_ptr;
    s32 target;

    if (moby != 0) {
        func_003C2F58(moby, 0, arc);
        func_003C4C18(arc, 0.1f);
        func_003C2F58(moby, 1, arc + 0x10);
    }
    target = D_L10_001D6C50;
    *(s32 *)(arc + 0x24) = 0x7F7F7F7F;
    *(s32 *)(arc + 0x20) = 0x7F7F7F7F;
    *(s32 *)(arc + 0x2C) = 0x7F7F2000;
    *(s32 *)(arc + 0x28) = 0x7F7F2000;
    if (target != 0) {
        func_L01_0040C8A0(arc, (void *)target);
    }
}
/* localdecomp:end func_L10_00407750 */

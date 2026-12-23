#include "common.h"

/* localdecomp:start func_L14_0035F7B8 */
typedef struct {
    char pad0[0x10];
    char pos[0x31 - 0x10];
    u8 unk31;
    char pad32[0x68 - 0x32];
    char *vars;
    char pad6C[0x6F - 0x6C];
    u8 state;
    char pad70[0x96 - 0x70];
    u16 timer;
} Moby;

extern char D_L14_001E2140[];
extern void func_0038CAD0(void *);
extern void func_L01_00451DF8(Moby *, void *, s32, s32, f32);
extern f32 func_L01_0040E548(void *, void *);
extern void func_L01_004472C0(Moby *);

/* Housekeeping each frame: ticks two timers and the moby's age counter, drives the joint layer,
   and if the byte at 0x31 is set and the moby is within 32 units of the point at D_L14_001E2140,
   probes the ground and sets the byte at 0x6F to 30. */
void func_L14_0035F7B8(Moby *moby) {
    char *pvars = moby->vars;

    func_0038CAD0(pvars + 724);
    func_0038CAD0(pvars + 728);
    if (moby->timer < 0xFFFF) {
        moby->timer++;
    }
    func_L01_00451DF8(moby, pvars + 576, 1, 1, 2.5f);
    if (moby->unk31 != 0 && func_L01_0040E548(D_L14_001E2140, moby->pos) < 1024.0f) {
        func_L01_004472C0(moby);
        moby->state = 30;
    }
}
/* localdecomp:end func_L14_0035F7B8 */

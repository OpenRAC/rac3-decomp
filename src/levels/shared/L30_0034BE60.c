#include "common.h"

typedef int u128_t __attribute__((mode(TI)));

/* localdecomp:start func_L30_0034BE60 */
#include "vu0.h"

typedef struct {
    vu0_v4 pos;
    u8 pad10[0x1A];
    u16 h2A;
    u8 pad2C[0x14];
} S_0034BE60;

extern char *D_L30_001E9018 __attribute__((section(".data")));
extern f32 func_0038DAB8(f32, f32);
extern void func_L01_004450F0(char *, s32, s32);
extern void func_L01_00446760(void *, char *, s32, f32, char *);
extern s32 func_003D3CB0(void *, void *, s32, char *, void *);
extern s32 func_L01_003FB640(void *, s32, char *, f32);
extern s32 func_0038CAD0(void *);
extern void func_L01_00446780(char *, void *, s32, s32, s32, s32, f32, f32, f32);
extern void func_L30_0034DAC0(void *);
extern void func_003C2880(char *);
void func_L30_0034C040(char *);
void func_L30_0034C0E8(char *);

/* Update of a vid-comic shot: flies along its velocity until it hits the world or its timer runs
   out, damages what it hits unless that is its shooter or a moby of class 0x15F9, then removes
   itself and its light. */
void func_L30_0034BE60(char *moby) {
    char *pvars = *(char **)(moby + 0x68);
    S_0034BE60 probe;
    char *hit_moby;

    switch (*(u8 *)(moby + 0x20)) {
    case 0:
        *(s32 *)(pvars + 0x28) = -1;
        func_L01_004450F0(moby, 1, -1);
        break;
    case 1:
        *(f32 *)(moby + 0xF0) = func_0038DAB8(*(f32 *)(moby + 0xF0), 0.12566371f);
        vec_add_ba(&probe.pos, moby + 0x10, pvars);
        func_L01_00446760(probe.pad10, moby, 1, *(f32 *)(pvars + 0x18), pvars);
        probe.h2A = *(u16 *)(moby + 0xAA);
        if (func_003D3CB0(moby + 0x10, &probe, 0, moby, probe.pad10) == 0
            && func_L01_003FB640(moby + 0x10, 0, moby, 0.3f) == 0
            && func_0038CAD0(pvars + 0x10) == 0) {
            *(vu0_q *)(moby + 0x10) = *(vu0_q *)&probe.pos;
        } else {
            hit_moby = D_L30_001E9018;
            if (hit_moby == 0) {
                func_L01_004450F0(moby, 2, -1);
                return;
            }
            if (hit_moby != *(char **)(pvars + 0x14) && *(s16 *)(hit_moby + 0xAA) != 0x15F9) {
                func_L01_00446780(moby, moby + 0x10, 1, 0, 1, 0, 0.5f, *(f32 *)(pvars + 0x18), 1.0f);
                func_L01_004450F0(moby, 2, -1);
                return;
            }
            *(vu0_q *)(moby + 0x10) = *(vu0_q *)&probe.pos;
        }
        break;
    case 2:
        func_L30_0034DAC0(pvars + 0x28);
        func_003C2880(moby);
        return;
    }
    func_L30_0034C040(moby);
    func_L30_0034C0E8(moby);
}
/* localdecomp:end func_L30_0034BE60 */

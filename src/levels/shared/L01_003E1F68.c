#include "common.h"

/* localdecomp:start func_L01_003E1F68 */
#include "common.h"

extern f32 D_L01_001DF590_003E1F68;
__asm__(".extern D_L01_001DF590_003E1F68, 4");
extern f32 D_L01_001DF594;
__asm__(".extern D_L01_001DF594, 4");
extern f32 D_L01_001DF598;
__asm__(".extern D_L01_001DF598, 4");
extern f32 D_L01_001DF59C;
__asm__(".extern D_L01_001DF59C, 4");
extern f32 D_L01_001DF5A0;
__asm__(".extern D_L01_001DF5A0, 4");

typedef struct M_003E1F68 {
    u8 p0[0x20];
    u8 state;
    u8 p21[2];
    u8 opacity;
    u8 p24[0x31 - 0x24];
    u8 x31;
    u8 p32[2];
    u16 mode_flags;
    u8 p36[0x68 - 0x36];
    struct V_003E1F68 *pvars;
    u8 p6C[0xB8 - 0x6C];
    struct M_003E1F68 *target;
} M_003E1F68;

typedef struct V_003E1F68 {
    s32 x0;
    s32 x4;
    f32 progress;
    s32 extra_count;
    u8 p10[0x10];
    M_003E1F68 *extras[4];
} V_003E1F68;

extern void func_L01_003E2418(M_003E1F68 *, V_003E1F68 *);
extern void func_L01_003E2BD8(M_003E1F68 *, V_003E1F68 *);
extern void func_L01_003E2DB8(u8 *);
extern void func_L01_004048D0(void *, void *);
extern void func_L01_004450F0(M_003E1F68 *, s32, s32);
extern void func_L01_00439300(M_003E1F68 *);

/* Update of the effect that probably materializes a moby. State 1 shows a growing glow, state 2
   adds sparkles and fades the target and its extra mobys in, and state 3 lets the sparkles die
   down before removing the effect. */
void func_L01_003E1F68(M_003E1F68 *moby) {
    V_003E1F68 *vars = moby->pvars;
    s32 i;
    s32 opacity;
    f32 progress;

    switch (moby->state) {
    case 1:
        vars->progress += D_L01_001DF590_003E1F68;
        if (!(vars->progress >= 1.0f)) {
            func_L01_003E2418(moby, vars);
            func_L01_004048D0(func_L01_003E2DB8, moby);
            return;
        }
        vars->progress = 0.0f;
        func_L01_004450F0(moby, 2, -1);
    case 2:
        vars->progress += D_L01_001DF594;
        if (vars->progress >= 1.0f) {
            moby->target->opacity = 0x80;
            for (i = 0; i < vars->extra_count; i++) {
                vars->extras[i]->opacity = 0x80;
            }
            vars->progress = 0.0f;
            func_L01_004450F0(moby, 3, -1);
            goto state3;
        }
        func_L01_003E2BD8(moby, vars);
        progress = vars->progress;
        if (progress <= D_L01_001DF59C) {
            opacity = 0;
        } else if (D_L01_001DF5A0 <= progress) {
            opacity = 0x80;
        } else {
            opacity = (progress - D_L01_001DF59C) / (D_L01_001DF5A0 - D_L01_001DF59C) * 128.0f;
        }
        if (opacity >= 2) {
            moby->target->mode_flags &= ~1;
            moby->target->x31 = 1;
            moby->target->opacity = opacity;
            for (i = 0; i < vars->extra_count; i++) {
                vars->extras[i]->mode_flags &= ~1;
                vars->extras[i]->x31 = 1;
                vars->extras[i]->opacity = opacity;
            }
        }
        func_L01_004048D0(func_L01_003E2DB8, moby);
        return;
    case 3:
    state3:
        vars->progress += D_L01_001DF598;
        if (vars->progress >= 1.0f) {
            func_L01_00439300(moby);
        } else {
            func_L01_003E2BD8(moby, vars);
        }
        return;
    }
}
/* localdecomp:end func_L01_003E1F68 */

#include "common.h"

typedef struct State_0031ABF8 {
    /* 0x00 */ s32 id0;
    /* 0x04 */ s32 id1;
    /* 0x08 */ s32 flags;
    /* 0x0C */ s16 level;
    /* 0x0E */ s16 active;
    /* 0x10 */ f32 angles[3];
    /* 0x1C */ s32 mode;
    /* 0x20 */ f32 firstAngle;
    /* 0x24 */ f32 firstVelocity;
    /* 0x28 */ f32 secondAngle;
    /* 0x2C */ f32 secondVelocity;
    /* 0x30 */ f32 firstSpeed;
    /* 0x34 */ f32 firstStep;
    /* 0x38 */ f32 secondSpeed;
    /* 0x3C */ f32 secondStep;
    /* 0x40 */ u8 entries[0x4A];
    /* 0x8A */ u8 present;
    /* 0x8B */ u8 pad8B[2];
    /* 0x8D */ u8 update;
} State_0031ABF8;

/* localdecomp:start func_L02_0031ABF8 */
extern s32 D_L02_001F1580[];
extern void func_L01_0044ED88(void *, void *, s32, s32, s32, s32, s32, s32);
extern void func_003C2880(void *);
extern void func_0038D308(void *, void *);
extern f32 func_0038D0B0(f32);
extern void func_L01_0044EAE0(void *, f32 *, f32 *, f32, f32, f32);
extern void func_L01_0044EBA0(void *, f32 *, f32 *, f32, f32, f32);
extern void func_0038D5F0(void *, void *, void *);
extern void func_003C48A8(void *, void *);
extern void func_L01_0044F450(void *, void *);

/* Update function of a moving moby with attached parts. On the first frame it builds the
   attachments; after that, while its level chunk is current, it bobs, wobbles and spins (either
   itself or every attachment transform) and places the parts. */
void func_L02_0031ABF8(char *moby)
{
    float spin_step[4];
    char spin_matrix[48];
    State_0031ABF8 *pvars = *(State_0031ABF8 **)(moby + 0x68);
    int i;
    int is_last;

    switch (*(unsigned char *)(moby + 0x20)) {
    case 0:
        /* Both ids are -1: nothing to attach, so it stays in state 0. */
        if (*(long *)pvars == -1)
            break;
        {
            int alpha = 255;
            *(unsigned char *)(moby + 0x30) = alpha;
        }
        func_L01_0044ED88(moby, pvars->entries, 0x50, pvars->id1, pvars->id0, pvars->flags, 7, 0);
        if (!pvars->present) {
            func_003C2880(moby);
            break;
        }
        if (!pvars->mode) {
            pvars->update = 1;
            *(unsigned short *)(moby + 0x34) |= 0x104;
            func_0038D308(moby + 0xC0, moby + 0xF0);
        }
        if (pvars->firstAngle != 0.0f)
            pvars->firstAngle *= 0.017453292f;
        pvars->firstVelocity = func_0038D0B0(pvars->firstAngle) * pvars->firstSpeed;
        pvars->active = 1;
        moby[0x20] = 1;
        break;
    case 1:
        if (!pvars->active)
            break;
        if (D_L02_001F1580[0] != pvars->level)
            break;
        if (pvars->firstStep > 0.0f)
            func_L01_0044EAE0(moby, &pvars->firstAngle, &pvars->firstVelocity, pvars->firstSpeed,
                              pvars->firstStep * 0.017453292f * 0.020000001f, -1.0f);
        if (pvars->secondStep > 0.0f) {
            func_L01_0044EBA0(moby, &pvars->secondAngle, &pvars->secondVelocity,
                              pvars->secondSpeed * 0.017453292f,
                              pvars->secondStep * 0.017453292f * 0.020000001f, 0.0069813174f);
            if (pvars->update)
                func_0038D308(moby + 0xC0, moby + 0xF0);
        }
        if (!pvars->mode) {
            spin_step[0] = pvars->angles[0] * 0.017453292f * 0.020000001f;
            spin_step[1] = pvars->angles[1] * 0.017453292f * 0.020000001f;
            spin_step[2] = pvars->angles[2] * 0.017453292f * 0.020000001f;
            func_0038D308(spin_matrix, spin_step);
            func_0038D5F0(moby + 0xC0, moby + 0xC0, spin_matrix);
            if (pvars->secondStep > 0.0f)
                func_003C48A8(moby + 0xC0, moby + 0xF0);
        } else {
            spin_step[0] = pvars->angles[0] * 0.017453292f * 0.020000001f;
            spin_step[1] = pvars->angles[1] * 0.017453292f * 0.020000001f;
            spin_step[2] = pvars->angles[2] * 0.017453292f * 0.020000001f;
            func_0038D308(spin_matrix, spin_step);
            i = 0;
            do {
                func_0038D5F0(pvars->entries + i * 0x50, pvars->entries + i * 0x50, spin_matrix);
                is_last = *(unsigned char *)(pvars->entries + i * 0x50 + 0x4A);
                i++;
            } while (is_last != 1);
        }
        func_L01_0044F450(moby, pvars->entries);
        break;
    }
}
/* localdecomp:end func_L02_0031ABF8 */
